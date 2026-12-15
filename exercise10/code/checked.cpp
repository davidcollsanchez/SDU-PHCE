#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "pico/stdlib.h"
#include "result.h"

constexpr std::size_t SAMPLE_COUNT {5};
constexpr std::array<std::uint16_t, SAMPLE_COUNT> RAW_SAMPLES {
    0x6666, 0x0000, 0x6800, 0xFFFF, 0x6A00};

constexpr float FULL_SCALE {65536.0f};
constexpr float TEMPERATURE_OFFSET {-45.0f};
constexpr float TEMPERATURE_SPAN {175.0f};

constexpr float MIN_C {-40.0f};
constexpr float MAX_C {125.0f};

constexpr std::uint32_t IDLE_MS {1000};

hw::Result<float, hw::Error> to_celsius(std::uint16_t raw)
{
    const float celsius {
        TEMPERATURE_OFFSET + (TEMPERATURE_SPAN * static_cast<float>(raw) / FULL_SCALE)};

    if (celsius < MIN_C || celsius > MAX_C)
    {
        return hw::Error::OutOfRange;
    }

    return celsius;
}

int main()
{
    stdio_init_all();

    for (const std::uint16_t raw : RAW_SAMPLES)
    {
        const hw::Result<float, hw::Error> result {to_celsius(raw)};

        if (result.ok())
        {
            std::cout << result.value() << " C" << std::endl;
        }
        else
        {
            std::cout << "error, " << hw::to_string(result.error()) << std::endl;
        }
    }

    while (true)
    {
        sleep_ms(IDLE_MS);
    }
}
