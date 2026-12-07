#include <ctype.h>
#include <stdio.h>
#include "pico/stdlib.h"

#ifdef CYW43_WL_GPIO_LED_PIN
#include "pico/cyw43_arch.h"
#endif

#define UNIT_MS        200
#define DOT_MS         (1 * UNIT_MS)
#define DASH_MS        (3 * UNIT_MS)
#define SYMBOL_GAP_MS  (1 * UNIT_MS)
#define LETTER_GAP_MS  (3 * UNIT_MS)
#define WORD_GAP_MS    (7 * UNIT_MS)

int pico_led_init(void) {
#if defined(PICO_DEFAULT_LED_PIN)
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    return PICO_OK;
#elif defined(CYW43_WL_GPIO_LED_PIN)
    return cyw43_arch_init();
#endif
}

void pico_set_led(bool led_on) {
#if defined(PICO_DEFAULT_LED_PIN)
    gpio_put(PICO_DEFAULT_LED_PIN, led_on);
#elif defined(CYW43_WL_GPIO_LED_PIN)
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_on);
#endif
}

static const char *const MORSE_LETTERS[26] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..",
    ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.",
    "...",  "-",    "..-",  "...-", ".--",  "-..-", "-.--", "--.."
};

static const char *to_morse(char c) {
    c = (char)tolower((unsigned char)c);
    if (c >= 'a' && c <= 'z') {
        return MORSE_LETTERS[c - 'a'];
    }
    if (c == '!') {
        return "-.-.--";
    }
    return NULL;
}

static void blink_symbol(char symbol) {
    pico_set_led(true);
    sleep_ms(symbol == '-' ? DASH_MS : DOT_MS);
    pico_set_led(false);
}

static void blink_letter(const char *code) {
    for (int i = 0; code[i] != '\0'; i++) {
        if (i > 0) {
            sleep_ms(SYMBOL_GAP_MS);
        }
        blink_symbol(code[i]);
    }
}

static void blink_message(const char *message) {
    bool start_of_word = true;

    for (int i = 0; message[i] != '\0'; i++) {
        char c = message[i];

        if (c == ' ') {
            sleep_ms(WORD_GAP_MS);
            start_of_word = true;
            continue;
        }

        const char *code = to_morse(c);
        if (code == NULL) {
            continue;
        }

        if (!start_of_word) {
            sleep_ms(LETTER_GAP_MS);
        }
        printf("%c  %s\n", c, code);
        blink_letter(code);
        start_of_word = false;
    }
}

int main() {
    stdio_init_all();
    int rc = pico_led_init();
    hard_assert(rc == PICO_OK);

    while (true) {
        printf("--- sending: help! ---\n");
        blink_message("help!");
        sleep_ms(WORD_GAP_MS);
    }
}
