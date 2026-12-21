#include "update_checker_service.hpp"

#include <app/settings.hpp>
#include <app/shared_context.hpp>

#include <ymir/util/dev_log.hpp>
#include <ymir/util/thread_name.hpp>
#include <ymir/version.hpp>

#include <util/std_lib.hpp>

#include <semver.hpp>

#include <fmt/chrono.h>
#include <fmt/format.h>
#include <fmt/std.h>

#include <mutex>

namespace app::services {

UpdateCheckerService::~UpdateCheckerService() {
    Stop();
}

void UpdateCheckerService::Start(SharedContext &context, Settings &settings, std::function<void()> onUpdateAvailable) {
    m_running = true;
    m_thread = std::thread(
        [&, onUpdateAvailable = std::move(onUpdateAvailable)] { ThreadLoop(context, settings, onUpdateAvailable); });
}

void UpdateCheckerService::Stop() {
    m_running = false;
    m_event.Set();
    if (m_thread.joinable()) {
        m_thread.join();
    }
}

void UpdateCheckerService::CheckForUpdates(bool skipCache) {
    m_mode = skipCache ? UpdateCheckMode::OnlineNoCache : UpdateCheckMode::Online;
    m_event.Set();
}

void UpdateCheckerService::ThreadLoop(SharedContext &context, Settings &settings,
                                      std::function<void()> onUpdateAvailable) {
    util::SetCurrentThreadName("Update checker thread");

    // TODO: would be nice if this could be constexpr
    static const auto currVersion = [] {
        // static_assert(semver::valid(Ymir_VERSION), "Ymir_VERSION is not a valid semver string");
        semver::version version;
        void(semver::parse(Ymir_VERSION, version));
        return version;
    }();

    while (m_running) {
        context.updates.inProgress = false;
        m_event.Wait();
        m_event.Reset();
        if (!m_running) {
            break;
        }
        const auto mode = m_mode;
        const bool showMessages = mode == UpdateCheckMode::OnlineNoCache;
        context.updates.inProgress = true;
        {
            std::unique_lock lock{context.locks.targetUpdate};
            context.targetUpdate = std::nullopt;
        }

        if (showMessages) {
            context.DisplayMessage("Checking for updates...");
        }

        const auto updaterCachePath = context.profile.GetPath(ProfilePath::PersistentState) / "updates";
        auto stableResult = context.updateChecker.Check(ReleaseChannel::Stable, updaterCachePath, mode);
        if (stableResult) {
            std::unique_lock lock{context.locks.updates};
            context.updates.latestStable = stableResult.updateInfo;
            devlog::info<grp::updater>("Stable channel version: {}", stableResult.updateInfo.version.to_string());
        } else {
            context.DisplayMessage(
                fmt::format("Failed to check for stable channel updates: {}", stableResult.errorMessage));
        }

        auto rollingResult = context.updateChecker.Check(ReleaseChannel::Rolling, updaterCachePath, mode);
        if (rollingResult) {
            std::unique_lock lock{context.locks.updates};
            context.updates.latestRolling = rollingResult.updateInfo;
            devlog::info<grp::updater>("Rolling channel version: {}", rollingResult.updateInfo.version.to_string());
        } else {
            context.DisplayMessage(
                fmt::format("Failed to check for rolling channel updates: {}", rollingResult.errorMessage));
        }

        // TODO: allow user to skip/ignore certain updates
        // - this needs to be persisted

        // Check stable update first, nice and easy
        if (stableResult) {
            const bool isUpdateAvailable = [&] {
                if (stableResult.updateInfo.version > currVersion) {
                    return true;
                }

                // On rolling builds, a stable release of the same version as the current version is always newer
                if constexpr (ymir::version::is_rolling_build) {
                    return stableResult.updateInfo.version == currVersion;
                }

                return false;
            }();

            if (isUpdateAvailable) {
                std::unique_lock lock{context.locks.targetUpdate};
                context.targetUpdate = {.info = stableResult.updateInfo, .channel = ReleaseChannel::Stable};
            }
        }

        // Check rolling update if requested
        if (settings.general.includeRollingBuilds && rollingResult) {
            std::unique_lock lock{context.locks.targetUpdate};
            const bool isUpdateAvailable = [&] {
                // If both stable and rolling are the same version, the stable version is more up-to-date.
                // In theory there shouldn't be any rolling builds of a certain version after it is released.
                if (context.targetUpdate && rollingResult.updateInfo.version > context.targetUpdate->info.version) {
                    // If the stable version is newer than the current version, this rolling build will be even newer.
                    // We don't need to check against the current version again due to transitivity of the > operator.
                    return true;
                }

                // Stable release couldn't be retrieved or isn't newer than the current version.
                // Check if rolling is an update.
                if (!context.targetUpdate) {
                    if (semver::detail::compare_parsed(rollingResult.updateInfo.version, currVersion) > 0) {
                        return true;
                    }

                    if constexpr (ymir::version::is_rolling_build) {
                        // Current version is a rolling build
                        if (semver::detail::compare_parsed(rollingResult.updateInfo.version, currVersion) < 0) {
                            return false;
                        }

                        // Rolling versions match; compare build timestamps
#ifdef Ymir_BUILD_TIMESTAMP
                        if (auto buildTimestamp = util::parse8601(Ymir_BUILD_TIMESTAMP)) {
                            return rollingResult.updateInfo.timestamp > *buildTimestamp;
                        }
#endif
                    }
                }

                return false;
            }();

            if (isUpdateAvailable) {
                context.targetUpdate = {.info = rollingResult.updateInfo, .channel = ReleaseChannel::Rolling};
            }
        }

        std::unique_lock lock{context.locks.targetUpdate};
        if (context.targetUpdate) {
            context.DisplayMessage(
                fmt::format("Update to v{} ({} channel) available", context.targetUpdate->info.version.to_string(),
                            (context.targetUpdate->channel == ReleaseChannel::Stable ? "stable" : "rolling")));
            if constexpr (ymir::version::is_local_build) {
                devlog::info<grp::updater>("Updates are disabled on local builds");
            } else {
                onUpdateAvailable();
            }
        } else if (showMessages) {
            context.DisplayMessage("No updates found");
        }
    }
}

} // namespace app::services
