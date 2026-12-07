#include <cstdint>
#include <iostream>
#include <limits>
#include <random>

#include "hardware/gpio.h"
#include "pico/stdlib.h"

constexpr uint LED_PIN {7};
constexpr uint BUTTON_PIN {10};
constexpr std::uint32_t POLL_MS {50};

struct Round
{
    std::uint32_t start_us;
    std::uint32_t stop_us;
    bool pressed;
};

namespace
{
    volatile Round round_state {};
}

void button_isr(uint gpio, std::uint32_t events)
{
    if (gpio != BUTTON_PIN || (events & GPIO_IRQ_EDGE_RISE) == 0u)
    {
        return;
    }

    if (!round_state.pressed)
    {
        round_state.stop_us = time_us_32();
        round_state.pressed = true;
    }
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

    std::cout << "\nReaction time game. Press the button to start." << std::endl;
    while (!round_state.pressed)
    {
        sleep_ms(10);
    }

    std::minstd_rand random_engine {round_state.stop_us};
    std::uniform_int_distribution<std::uint32_t> wait_ms {1000, 5000};

    std::uint32_t best_us {std::numeric_limits<std::uint32_t>::max()};

    while (true)
    {
        std::cout << "\nNext round in 1 second..." << std::endl;
        sleep_ms(1000);

        round_state.pressed = false;
        std::cout << "Get ready..." << std::endl;
        sleep_ms(wait_ms(random_engine));

        if (round_state.pressed)
        {
            std::cout << "Too early!" << std::endl;
            continue;
        }

        round_state.start_us = time_us_32();
        gpio_put(LED_PIN, true);

        while (!round_state.pressed)
        {
            sleep_ms(POLL_MS);
        }
        const std::uint32_t noticed_us {time_us_32()};
        gpio_put(LED_PIN, false);

        const std::uint32_t reaction_us {round_state.stop_us - round_state.start_us};

        if (reaction_us < best_us)
        {
            best_us = reaction_us;
        }

        std::cout << "Your reaction time: " << reaction_us / 1000 << " ms (best: "
                  << best_us / 1000 << " ms)" << std::endl;
        std::cout << "main() noticed the press " << (noticed_us - round_state.stop_us) / 1000
                  << " ms after it happened" << std::endl;
    }
}
