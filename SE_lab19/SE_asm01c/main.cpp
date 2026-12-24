#include "../common/extrema.h"

#include <iostream>
#include <iterator>

int main()
{
    const std::int32_t numbers[] = {12, -23456, 7, 12345, -4, 0, 19, 3, -5, 27};
    const auto count = static_cast<std::uint32_t>(std::size(numbers));
    const auto minimum = getmin(numbers, count);
    const auto maximum = getmax(numbers, count);
    const auto sum = static_cast<std::int64_t>(maximum) + minimum;

    std::cout << "getmax + getmin = " << sum << '\n';
}
