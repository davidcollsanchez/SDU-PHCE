#include <array>
#include <cstdint>
#include <iostream>

#include "hardware/gpio.h"
#include "pico/stdlib.h"

constexpr uint LED_PIN {7};
constexpr uint BUZZER_PIN {20};
constexpr std::int32_t BLINK_MS {250};
constexpr std::uint32_t NOTE_GAP_MS {30};

struct Toggler
{
    uint pin;
    bool level;
    volatile unsigned int toggles;
};

namespace
{
    Toggler led {LED_PIN, false, 0};
    Toggler buzzer {BUZZER_PIN, false, 0};
}

bool toggle_callback(repeating_timer_t* t)
{
    auto* toggler {static_cast<Toggler*>(t->user_data)};

    toggler->level = !toggler->level;
    gpio_put(toggler->pin, toggler->level);
    ++toggler->toggles;

    return true;
}

struct Note
{
    std::uint32_t freq_hz;
    std::uint32_t ms;
};

constexpr std::uint32_t C4 {262};
constexpr std::uint32_t D4 {294};
constexpr std::uint32_t E4 {330};
constexpr std::uint32_t F4 {349};
constexpr std::uint32_t G4 {392};
constexpr std::uint32_t REST {0};

constexpr std::uint32_t Q {300};

constexpr std::array<Note, 16> MELODY {{
    {E4, Q}, {E4, Q}, {F4, Q}, {G4, Q},
    {G4, Q}, {F4, Q}, {E4, Q}, {D4, Q},
    {C4, Q}, {C4, Q}, {D4, Q}, {E4, Q},
    {E4, Q * 3 / 2}, {D4, Q / 2}, {D4, Q * 2},
    {REST, Q * 2},
}};

void play_note(const Note& note, Toggler& speaker)
{
    if (note.freq_hz == 0)
    {
        sleep_ms(note.ms);
        return;
    }

    const std::int64_t half_period_us {1'000'000 / (2 * note.freq_hz)};

    repeating_timer_t timer {};
    add_repeating_timer_us(-half_period_us, toggle_callback, &speaker, &timer);
    sleep_ms(note.ms);
    cancel_repeating_timer(&timer);

    gpio_put(speaker.pin, false);
    sleep_ms(NOTE_GAP_MS);
}

int main()
{
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_init(BUZZER_PIN);
    gpio_set_dir(BUZZER_PIN, GPIO_OUT);

    repeating_timer_t led_timer {};
    add_repeating_timer_ms(-BLINK_MS, toggle_callback, &led, &led_timer);

    std::cout << "timer_music started." << std::endl;

    while (true)
    {
        for (const Note& note : MELODY)
        {
            play_note(note, buzzer);
        }

        std::cout << "LED toggled " << led.toggles << " times, buzzer toggled "
                  << buzzer.toggles << " times" << std::endl;
        sleep_ms(1000);
    }
}
