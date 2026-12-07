#include <stdio.h>
#include "pico/stdlib.h"

#define LED_PIN 7
#define BLINK_DELAY_MS 250

enum led_state { LED_OFF = 0, LED_ON = 1 };

struct blinker {
    uint pin;
    uint delay_ms;
};

static void blink_once(struct blinker* b) {
    gpio_put(b->pin, LED_ON);
    sleep_ms(b->delay_ms);
    gpio_put(b->pin, LED_OFF);
    sleep_ms(b->delay_ms);
}

int main() {
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    struct blinker b = { .pin = LED_PIN, .delay_ms = BLINK_DELAY_MS };
    puts("C11 blinker started");

    while (true) {
        blink_once(&b);
    }
    return 0;
}
