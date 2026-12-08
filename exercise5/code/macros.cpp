#include <cstdint>
#include <iostream>

#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"

#define USE_BUILTIN_LED 0

#define EXERCISE 2

// #define DEBUG_MODE

#if USE_BUILTIN_LED
#include "pico/cyw43_arch.h"
#endif

#ifdef DEBUG_MODE
#define DEBUG_LOG(text, value) std::cout << "[DEBUG] " << text << value << std::endl
#else
#define DEBUG_LOG(text, value)
#endif

#if EXERCISE == 1
constexpr uint SENSOR_PIN {26};
constexpr uint SENSOR_ADC_INPUT {0};
constexpr std::uint16_t THRESHOLD {2000};
#elif EXERCISE == 2
constexpr uint SENSOR_PIN {27};
constexpr uint SENSOR_ADC_INPUT {1};
constexpr std::uint16_t THRESHOLD {865};
#else
#error "EXERCISE must be 1 or 2"
#endif

constexpr uint LED_PIN {7};
constexpr uint LOOP_MS {200};

constexpr int double_value(int x)
{
    return x * 2;
}

void led_init()
{
#if USE_BUILTIN_LED
    cyw43_arch_init();
#else
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
#endif
}

void led_set(bool on)
{
#if USE_BUILTIN_LED
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, on);
#else
    gpio_put(LED_PIN, on);
#endif
}

int main()
{
    stdio_init_all();
    sleep_ms(2000);
    led_init();

    adc_init();
    adc_gpio_init(SENSOR_PIN);
    adc_select_input(SENSOR_ADC_INPUT);

    std::cout << "macros started. EXERCISE " << EXERCISE << std::endl;
    std::cout << "double_value(3 + 4) = " << double_value(3 + 4) << std::endl;

    while (true)
    {
        const std::uint16_t raw {adc_read()};
        DEBUG_LOG("raw = ", raw);

        led_set(raw > THRESHOLD);
        sleep_ms(LOOP_MS);
    }
}
