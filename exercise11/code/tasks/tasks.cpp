#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>

#include "hardware/i2c.h"
#include "i2c_bus.h"
#include "pico/stdlib.h"
#include "shtc3.h"

constexpr std::uint32_t SDA_PIN {4};
constexpr std::uint32_t SCL_PIN {5};
constexpr std::uint32_t I2C_BAUDRATE {100'000};
constexpr std::uint32_t LED_PIN {7};

constexpr std::uint32_t STEP_MS {500};
constexpr std::uint32_t SLOW_MS {2000};
constexpr float HUMIDITY_LIMIT {70.0f};
constexpr std::size_t TASK_COUNT {4};

struct Climate
{
    hw::Shtc3& sensor;
    bool valid {false};
    float temperature {0.0f};
    float humidity {0.0f};
    bool too_wet {false};
};

void measure(Climate& climate)
{
    climate.valid = climate.sensor.measure();
    if (climate.valid)
    {
        climate.temperature = climate.sensor.temperature();
        climate.humidity = climate.sensor.humidity();
    }
}

void check(Climate& climate)
{
    climate.too_wet = climate.valid && climate.humidity > HUMIDITY_LIMIT;
}

void report(Climate& climate)
{
    if (!climate.valid)
    {
        std::printf("measure failed\n");
        return;
    }
    std::printf("%.1f C, %.1f %%", climate.temperature, climate.humidity);
    if (climate.too_wet)
    {
        std::printf(", too wet");
    }
    std::printf("\n");
}

void heartbeat(Climate&)
{
    gpio_put(LED_PIN, !gpio_get(LED_PIN));
}

using Task = void (*)(Climate&);

void execute(const std::array<Task, TASK_COUNT>& tasks, Climate& climate)
{
    while (true)
    {
        for (const Task task : tasks)
        {
            task(climate);
        }
        sleep_ms(STEP_MS);
    }
}

int main()
{
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    hw::I2cBus bus {i2c0, SDA_PIN, SCL_PIN, I2C_BAUDRATE};
    hw::Shtc3 sensor {bus};
    Climate climate {sensor};

    const std::array<Task, TASK_COUNT> tasks {measure, check, report, heartbeat};
    execute(tasks, climate);
}
