#include <stdio.h>
#include "pico/stdlib.h"

constexpr uint led_pin = 7;
constexpr uint blink_delay_ms = 250;

enum class LedState : bool { Off = false, On = true };

struct blinker {
    uint pin;
    uint delay_ms;
};

static void waste_time() {
    for (uint32_t i = 0; i < 1000000; ++i) {
    }
}

static void blink_once(struct blinker* b) {
    gpio_put(b->pin, static_cast<bool>(LedState::On));
    waste_time();
    sleep_ms(b->delay_ms);
    gpio_put(b->pin, static_cast<bool>(LedState::Off));
    sleep_ms(b->delay_ms);
}

int main() {
    stdio_init_all();

    gpio_init(led_pin);
    gpio_set_dir(led_pin, GPIO_OUT);

    struct blinker b = { .pin = led_pin, .delay_ms = blink_delay_ms };
    puts("C++17 blinker started");

    while (true) {
        blink_once(&b);
    }
    return 0;
}
