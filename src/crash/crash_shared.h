// GENERIC. The block shvi_core shares with shvi_crash.exe, the crash report helper.
#pragma once
#include <cstddef>
#include <cstdint>

namespace shvi::crash {

inline constexpr std::uint32_t kSharedVersion = 1;
inline constexpr std::size_t kPathChars = 520;

struct Shared {
    std::uint32_t size;
    std::uint32_t version;
    std::uint64_t titleBase;
    std::uint64_t titleSize;
    wchar_t titleName[64];
    wchar_t shviDir[kPathChars];
    // Folders with runner logs, separated by ';'.
    wchar_t logDirs[2 * kPathChars];
    // Set by the crashing thread before it signals the helper.
    std::uint32_t threadId;
    std::uint32_t reserved;
    std::uint64_t exceptionPointers;
};

}  // namespace shvi::crash
