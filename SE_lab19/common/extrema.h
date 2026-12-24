#pragma once

#include <cstdint>

// The caller supplies a valid array with at least one element.
extern "C" {
    std::int32_t __stdcall getmin(const std::int32_t* numbers, std::uint32_t count);
    std::int32_t __stdcall getmax(const std::int32_t* numbers, std::uint32_t count);
}
