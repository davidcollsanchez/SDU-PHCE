#include <cstdint>
#include <iostream>

#include "pico/stdlib.h"

constexpr std::uint32_t REPEAT_MS {5000};
constexpr double COUNT {3.0};

template <typename T>
double average(T a, T b, T c)
{
    return (a + b + c) / COUNT;
}

int main()
{
    stdio_init_all();

    while (true)
    {
        std::cout << "average(2, 4, 7) = " << average(2, 4, 7) << std::endl;
        std::cout << "average(2.5, 4.5, 6.5) = " << average(2.5, 4.5, 6.5) << std::endl;

        std::cout << "average<double>(1, 2.5, 3) = " << average<double>(1, 2.5, 3) << std::endl;

        std::cout << std::endl;
        sleep_ms(REPEAT_MS);
    }
}
