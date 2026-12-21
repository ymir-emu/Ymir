#pragma once

/**
@file
@brief Ymir library version definitions.
*/

namespace ymir::version {

/// @brief The library version string in the format "<major>.<minor>.<patch>[-<prerelease>][+<build>]".
///
/// The string follows the Semantic Versioning system, with mandatory major, minor and patch numbers and optional
/// prerelease and build components.
inline constexpr auto string = Ymir_VERSION;

inline constexpr auto major = static_cast<unsigned>(Ymir_VERSION_MAJOR); ///< The library's major version
inline constexpr auto minor = static_cast<unsigned>(Ymir_VERSION_MINOR); ///< The library's minor version
inline constexpr auto patch = static_cast<unsigned>(Ymir_VERSION_PATCH); ///< The library's patch version
inline constexpr auto prerelease = Ymir_VERSION_PRERELEASE;              ///< The library's prerelease version
inline constexpr auto build = Ymir_VERSION_BUILD;                        ///< The library's build version

/// @brief Whether this is a development build.
/// This is only ever `false` for stable releases.
inline constexpr bool is_dev_build = Ymir_DEV_BUILD;

/// @brief Whether this is a rolling build.
/// `false` means it's either a stable build or a local build.
inline constexpr bool is_rolling_build = Ymir_ROLLING_BUILD;

/// @brief Whether this is a stable build.
inline constexpr bool is_stable_build = Ymir_STABLE_BUILD;

/// @brief Whether this is a local build (neither stable nor rolling).
inline constexpr bool is_local_build = Ymir_LOCAL_BUILD;

} // namespace ymir::version
