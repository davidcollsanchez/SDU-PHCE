#include <cstdint>
#include <iostream>

#include "hardware/gpio.h"
#include "hardware/sync.h"
#include "pico/stdlib.h"

constexpr uint LED_PIN {7};
constexpr uint BUTTON_PIN {10};
constexpr std::uint32_t WORK_MS {500};
constexpr std::uint32_t DEBOUNCE_US {20000};

namespace
{
    volatile bool led_on {false};
    volatile unsigned int pending_presses {0};
    volatile std::uint32_t last_press_us {0};
}

void button_isr(uint gpio, std::uint32_t events)
{
    if (gpio != BUTTON_PIN || (events & GPIO_IRQ_EDGE_RISE) == 0u)
    {
        return;
    }

    const std::uint32_t now_us {time_us_32()};

    if (now_us - last_press_us < DEBOUNCE_US)
    {
        return;
    }
    last_press_us = now_us;

    led_on = !led_on;
    gpio_put(LED_PIN, led_on);
    ++pending_presses;
}

unsigned int take_pending_presses()
{
    const std::uint32_t saved {save_and_disable_interrupts()};
    const unsigned int presses {pending_presses};
    pending_presses = 0;
    restore_interrupts(saved);

    return presses;
}

int main()
{
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, false);

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_down(BUTTON_PIN);

    gpio_set_irq_enabled_with_callback(BUTTON_PIN, GPIO_IRQ_EDGE_RISE, true, &button_isr);

    std::cout << "irq_led_toggle started. Press the button." << std::endl;

    unsigned int total_presses {0};

    while (true)
    {
        const unsigned int presses {take_pending_presses()};
        if (presses > 0)
        {
            total_presses += presses;
            std::cout << "Presses this cycle: " << presses << ", total: " << total_presses
                      << std::endl;
        }

        sleep_ms(WORK_MS);
    }
}
