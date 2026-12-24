#include "../common/extrema.h"

extern "C" std::int32_t __stdcall getmin(const std::int32_t* numbers, std::uint32_t count)
{
    auto minimum = numbers[0];
    for (std::uint32_t i = 1; i < count; ++i) {
        if (numbers[i] < minimum) {
            minimum = numbers[i];
        }
    }
    return minimum;
}

extern "C" std::int32_t __stdcall getmax(const std::int32_t* numbers, std::uint32_t count)
{
    auto maximum = numbers[0];
    for (std::uint32_t i = 1; i < count; ++i) {
        if (numbers[i] > maximum) {
            maximum = numbers[i];
        }
    }
    return maximum;
}
