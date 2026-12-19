#include "update_checker.hpp"

#include <app/profile.hpp>
#include <util/std_lib.hpp>

#include <ymir/core/types.hpp>

#include <fmt/format.h>
#include <nlohmann/json.hpp>
#include <semver.hpp>

#include <fstream>
#include <optional>
#include <regex>
#include <string_view>

namespace app {

static const std::regex g_buildPropertyPattern{"<!--\\s*@@\\s*([A-Za-z0-9-]+)\\s*\\[([^\\]]*)\\]\\s*@@\\s*-->",
                                               std::regex_constants::ECMAScript};

struct UpdateInfoJSON {
    std::string version;
    std::chrono::seconds::rep buildTimestamp;
    std::string downloadURL;
    std::string releaseNotesURL;
    std::chrono::seconds::rep lastCheckTimestamp;
};

static void to_json(nlohmann::json &j, const UpdateInfoJSON &info) {
    j = nlohmann::json{{"version", info.version},
                       {"buildTimestamp", info.buildTimestamp},
                       {"downloadURL", info.downloadURL},
                       {"releaseNotesURL", info.releaseNotesURL},
                       {"lastCheckTimestamp", info.lastCheckTimestamp}};
}

static void from_json(const nlohmann::json &j, UpdateInfoJSON &info) {
    j.at("version").get_to(info.version);
    j.at("buildTimestamp").get_to(info.buildTimestamp);
    j.at("downloadURL").get_to(info.downloadURL);
    j.at("releaseNotesURL").get_to(info.releaseNotesURL);
    j.at("lastCheckTimestamp").get_to(info.lastCheckTimestamp);
}

static constexpr std::string_view GetAssetPrefix() {
#if defined(_WIN32)
    #if defined(_M_X64) || defined(__x86_64__)
        #if Ymir_AVX2
    return "ymir-windows-x86_64-AVX2-";
        #else
    return "ymir-windows-x86_64-SSE2-";
        #endif
    #elif defined(_M_ARM64) || defined(__aarch64__)
    return "ymir-windows-ARM64-";
    #endif
#elif defined(__linux__)
    #if defined(_M_X64) || defined(__x86_64__)
        #if Ymir_AVX2
    return "ymir-linux-x86_64-AVX2-";
        #else
    return "ymir-linux-x86_64-SSE2-";
        #endif
    #elif defined(_M_ARM64) || defined(__aarch64__)
    return "ymir-linux-AArch64-NEON-";
    #endif
#elif defined(__APPLE__)
    #if defined(_M_X64) || defined(__x86_64__)
    return "ymir-macos-x64-";
    #elif defined(_M_ARM64) || defined(__aarch64__)
    return "ymir-macos-arm64-";
    #endif
#endif
    return {};
}

static std::string FindDownload(const nlohmann::json &release) {
    constexpr auto prefix = GetAssetPrefix();
    if (prefix.empty()) {
        return {};
    }
    for (const auto &asset : release.at("assets")) {
        if (asset.at("name").get<std::string>().starts_with(prefix) && asset.at("state") == "uploaded") {
            return asset.at("browser_download_url").get<std::string>();
        }
    }
    return {};
}

static std::optional<UpdateInfo> ParseRollingRelease(const nlohmann::json &release) {
    if (!release.at("tag_name").get<std::string>().starts_with("rolling-")) {
        return std::nullopt;
    }

    UpdateInfo info{};
    info.downloadURL = FindDownload(release);
    info.releaseNotesURL = release.at("html_url").get<std::string>();
    if (info.downloadURL.empty()) {
        return std::nullopt;
    }

    const auto &body = release.at("body").get_ref<const std::string &>();
    auto start = body.cbegin();
    auto end = body.cend();

    std::smatch match;
    while (std::regex_search(start, end, match, g_buildPropertyPattern)) {
        auto key = match[1].str();
        auto value = match[2].str();
        std::transform(key.begin(), key.end(), key.begin(), tolower);
        if (key == "version-string") {
            if (value.starts_with("v")) {
                value = value.substr(1);
            }

            if (!semver::parse(value, info.version)) {
                return std::nullopt;
            }
        } else if (key == "build-timestamp") {
            if (auto updateTimestamp = util::parse8601(value)) {
                info.timestamp = *updateTimestamp;
            } else {
                return std::nullopt;
            }
        }
        start = match.suffix().first;
    }
    return info;
}

UpdateChecker::UpdateChecker() {
    curl_global_init(CURL_GLOBAL_ALL);
    m_curl = curl_easy_init();
    m_headerList = curl_slist_append(m_headerList, "Accept: application/vnd.github+json");
    m_headerList = curl_slist_append(m_headerList, "X-GitHub-Api-Version: 2022-11-28");
    curl_easy_setopt(m_curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(m_curl, CURLOPT_CA_CACHE_TIMEOUT, 604800L);
    curl_easy_setopt(m_curl, CURLOPT_USERAGENT, "ymir-libcurl-agent/" Ymir_VERSION);
    curl_easy_setopt(m_curl, CURLOPT_SSL_OPTIONS, CURLSSLOPT_NATIVE_CA);
    curl_easy_setopt(
        m_curl, CURLOPT_WRITEFUNCTION, +[](char *data, size_t size, size_t nmemb, void *clientp) -> size_t {
            auto *state = static_cast<std::string *>(clientp);
            state->insert(state->end(), data, data + nmemb);
            return nmemb;
        });
    curl_easy_setopt(m_curl, CURLOPT_HTTPHEADER, m_headerList);
}

UpdateChecker::~UpdateChecker() {
    curl_easy_cleanup(m_curl);
    curl_slist_free_all(m_headerList);
    curl_global_cleanup();
}

UpdateResult UpdateChecker::Check(ReleaseChannel channel, std::filesystem::path cacheRoot, UpdateCheckMode mode) {
    const char *url;
    std::filesystem::path updateFileName;
    switch (channel) {
    case ReleaseChannel::Stable:
        url = "https://api.github.com/repos/ymir-emu/Ymir/releases/latest";
        updateFileName = "stable.json";
        break;
    case ReleaseChannel::Rolling:
        url = "https://api.github.com/repos/ymir-emu/Ymir/releases";
        updateFileName = "rolling.json";
        break;
    default: return UpdateResult::Failed("Invalid release channel");
    }

    static constexpr auto kCacheTTLDefault = std::chrono::hours{1};
    static constexpr auto kCacheTTLShort = std::chrono::minutes{1};

    const bool online = mode != UpdateCheckMode::Offline;
    const auto cacheTTL = mode == UpdateCheckMode::OnlineNoCache ? kCacheTTLShort : kCacheTTLDefault;

    // Get cached version if available
    auto updateFilePath = cacheRoot / updateFileName;
    if (std::filesystem::is_regular_file(updateFilePath)) {
        try {
            auto j = nlohmann::json::parse(std::ifstream{updateFilePath});
            auto cachedInfo = j.template get<UpdateInfoJSON>();

            // Check if cached value is still fresh.
            // Consider cached values always fresh when offline
            std::chrono::system_clock::time_point tp{std::chrono::seconds{cachedInfo.lastCheckTimestamp}};
            if (!online || std::chrono::system_clock::now() <= tp + cacheTTL) {
                UpdateInfo info{};

                // Require all components to be parsed correctly
                if (semver::parse(cachedInfo.version, info.version)) {
                    info.timestamp = std::chrono::seconds{cachedInfo.buildTimestamp};
                    info.downloadURL = cachedInfo.downloadURL;
                    info.releaseNotesURL = cachedInfo.releaseNotesURL;
                    return UpdateResult::Ok(info);
                }
            }
        } catch (const nlohmann::json::exception &) {
            // Ignore error and force new fetch
        }
    }

    // Cached response is stale, invalid or not found
    // If offline, bail out now
    if (!online) {
        return UpdateResult::Failed("Could not find cached update info");
    }

    // Create update response cache folder
    {
        std::error_code err{};
        std::filesystem::create_directories(cacheRoot, err);
        if (err) {
            return UpdateResult::Failed(
                fmt::format("Could not create update request cache directory: {}", err.message()));
        }
    }

    // Get version and build info
    std::string body{};
    try {
        UpdateInfo info{};
        if (channel == ReleaseChannel::Stable) {
            if (auto err = DoRequest(body, url); err != CURLE_OK) {
                return UpdateResult::Failed(fmt::format("Web request failed: {}", curl_easy_strerror(err)));
            }

            // Parse response
            auto res = nlohmann::json::parse(body);
            if (!res["tag_name"].is_string()) {
                return UpdateResult::Failed(
                    "Could not retrieve latest stable version information: \"tag_name\" not found in response");
            }
            auto value = res["tag_name"].get<std::string>();
            if (value.starts_with("v")) {
                value = value.substr(1);
            }

            if (!semver::parse(value, info.version)) {
                return UpdateResult::Failed(fmt::format("Could not parse {} as semantic version", value));
            }

            // Find matching download
            info.downloadURL = FindDownload(res);
            info.releaseNotesURL = res.at("html_url");
        } else { // channel == ReleaseChannel::Rolling
            // Builds don't all finish at the same time.
            constexpr size_t kPageSize = 10;
            for (size_t page = 1;; ++page) {
                auto pageURL = fmt::format("{}?per_page={}&page={}", url, kPageSize, page);
                if (auto err = DoRequest(body, pageURL.c_str()); err != CURLE_OK) {
                    return UpdateResult::Failed(fmt::format("Web request failed: {}", curl_easy_strerror(err)));
                }
                auto releases = nlohmann::json::parse(body);
                if (!releases.is_array()) {
                    return UpdateResult::Failed("Invalid release list");
                }

                // Overlapping runs can publish releases out of order.
                for (const auto &release : releases) {
                    try {
                        if (auto candidate = ParseRollingRelease(release);
                            candidate && (info.downloadURL.empty() || candidate->timestamp > info.timestamp)) {
                            info = *candidate;
                        }
                    } catch (const nlohmann::json::exception &) {
                        // Skip releases with bad metadata.
                    }
                }
                if (!info.downloadURL.empty()) {
                    break;
                }
                if (releases.size() < kPageSize) {
                    return UpdateResult::Failed("No matching rolling release found");
                }
            }
        }

        // Write update info to cache
        {
            UpdateInfoJSON infoJSON{.version = info.version.to_string(),
                                    .buildTimestamp = info.timestamp.count(),
                                    .downloadURL = info.downloadURL,
                                    .releaseNotesURL = info.releaseNotesURL,
                                    .lastCheckTimestamp = std::chrono::duration_cast<std::chrono::seconds>(
                                                              std::chrono::system_clock::now().time_since_epoch())
                                                              .count()};
            nlohmann::json j = infoJSON;
            std::ofstream out{updateFilePath};
            out << j;
        }
        return UpdateResult::Ok(info);
    } catch (const nlohmann::json::exception &e) {
        return UpdateResult::Failed(fmt::format("Failed to parse response: {}", e.what()));
    }
}

CURLcode UpdateChecker::DoRequest(std::string &out, const char *url) {
    if (!m_curl) {
        return CURLE_FAILED_INIT;
    }
    out.clear();

    curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, &out);
    curl_easy_setopt(m_curl, CURLOPT_URL, url);
    return curl_easy_perform(m_curl);
}

} // namespace app
