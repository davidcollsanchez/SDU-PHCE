#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

#include "hardware/adc.h"
#include "hardware/i2c.h"
#include "i2c_bus.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"
#include "progress_bar.h"
#include "screen.h"
#include "shtc3.h"
#include "ssd1306.h"
#include "text.h"
#include "widget.h"

constexpr std::uint32_t SDA_PIN {4};
constexpr std::uint32_t SCL_PIN {5};
constexpr std::uint32_t I2C_BAUDRATE {100'000};
constexpr std::uint32_t POT_PIN {26};
constexpr std::uint32_t POT_ADC_INPUT {0};
constexpr std::uint32_t FULL_RAW {4000};
constexpr auto POT_SAMPLES {64};
constexpr std::uint32_t POT_SAMPLE_GAP_US {100};
constexpr std::uint32_t POT_DEAD_BAND {10};
constexpr std::uint32_t UPDATE_MS {100};

constexpr std::uint32_t PROBE_MS {500};

constexpr std::uint32_t MIN_PERIOD_MS {200};
constexpr std::uint32_t PERIOD_STEP_MS {20};

constexpr std::uint32_t LEFT {8};
constexpr std::uint32_t TITLE_Y {0};
constexpr std::uint32_t TEMPERATURE_Y {16};
constexpr std::uint32_t BAR_Y {32};
constexpr std::uint32_t BAR_WIDTH {112};
constexpr std::uint32_t BAR_HEIGHT {16};
constexpr std::uint32_t PERIOD_Y {56};
constexpr std::size_t WIDGET_COUNT {4};

constexpr std::uint32_t HALF_BITS {16};
constexpr std::uint32_t HALF_MASK {0xFFFF};
constexpr std::uint32_t TENTHS {10};

constexpr std::uint32_t pack(std::uint32_t temperature, std::uint32_t humidity)
{
    return (temperature << HALF_BITS) | (humidity & HALF_MASK);
}

constexpr std::uint32_t temperature_of(std::uint32_t measurement)
{
    return measurement >> HALF_BITS;
}

constexpr std::uint32_t humidity_of(std::uint32_t measurement)
{
    return measurement & HALF_MASK;
}

std::uint32_t to_tenths(float value)
{
    return static_cast<std::uint32_t>(std::max(value, 0.0f) * static_cast<float>(TENTHS));
}

std::string tenths_text(std::uint32_t tenths)
{
    return std::to_string(tenths / TENTHS) + "." + std::to_string(tenths % TENTHS);
}

hw::I2cBus& shared_bus()
{
    static hw::I2cBus bus {i2c0, SDA_PIN, SCL_PIN, I2C_BAUDRATE};
    return bus;
}

void measure_on_core1()
{
    hw::Shtc3 sensor {shared_bus()};
    std::uint32_t period_ms {MIN_PERIOD_MS};

    while (true)
    {
        while (multicore_fifo_rvalid())
        {
            period_ms = multicore_fifo_pop_blocking();
        }

        if (sensor.measure() && multicore_fifo_wready())
        {
            multicore_fifo_push_blocking(
                pack(to_tenths(sensor.temperature()), to_tenths(sensor.humidity())));
        }

        sleep_ms(period_ms);
    }
}

std::uint32_t read_pot_percent()
{
    adc_select_input(POT_ADC_INPUT);

    std::uint32_t sum {0};
    for (auto sample {0}; sample < POT_SAMPLES; ++sample)
    {
        sum += adc_read();
        sleep_us(POT_SAMPLE_GAP_US);
    }
    const std::uint32_t average {sum / POT_SAMPLES};

    static std::uint32_t raw {0};
    const std::uint32_t change {average > raw ? average - raw : raw - average};
    if (change > POT_DEAD_BAND)
    {
        raw = average;
    }

    return std::min(raw * gui::ProgressBar::MAX_PERCENT / FULL_RAW,
                    gui::ProgressBar::MAX_PERCENT);
}

int main()
{
    stdio_init_all();

    std::cout << "Dual GUI started. Turn the knob." << std::endl;

    adc_init();
    adc_gpio_init(POT_PIN);

    hw::I2cBus& bus {shared_bus()};
    if (!bus.is_free())
    {
        std::cout << "I2C bus is stuck. Take the power off the Pico and the PicoBricks, "
                  << "then put it back." << std::endl;
    }
    hw::Ssd1306 display {bus};
    gui::Screen screen {display};

    const gui::Label title {LEFT, TITLE_Y, "Climate"};
    gui::Label temperature {LEFT, TEMPERATURE_Y, "waiting"};
    gui::ProgressBar humidity {LEFT, BAR_Y, BAR_WIDTH, BAR_HEIGHT};
    gui::Label period {LEFT, PERIOD_Y, ""};

    const std::array<const gui::Widget*, WIDGET_COUNT> widgets {&title, &temperature,
                                                                &humidity, &period};

    sleep_ms(PROBE_MS);

    multicore_launch_core1(measure_on_core1);

    std::uint32_t period_ms {0};
    while (true)
    {
        const std::uint32_t new_period_ms {MIN_PERIOD_MS +
                                           (read_pot_percent() * PERIOD_STEP_MS)};
        if (new_period_ms != period_ms && multicore_fifo_wready())
        {
            period_ms = new_period_ms;
            multicore_fifo_push_blocking(period_ms);
            period.set_text("every " + std::to_string(period_ms) + " ms");
        }

        if (multicore_fifo_rvalid())
        {
            const std::uint32_t measurement {multicore_fifo_pop_blocking()};
            temperature.set_text(tenths_text(temperature_of(measurement)) + " C");
            humidity.set_percent(humidity_of(measurement) / TENTHS);
        }

        screen.clear();
        for (const gui::Widget* widget : widgets)
        {
            screen.draw(*widget);
        }
        screen.show();

        sleep_ms(UPDATE_MS);
    }
}
