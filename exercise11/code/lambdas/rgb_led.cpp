#include "rgb_led.h"

#include <cstdint>

#include "pico/status_led.h"

hw::RgbLed::RgbLed()
{
    status_led_init();
}

void hw::RgbLed::set_color(std::uint8_t red, std::uint8_t green, std::uint8_t blue)
{
    colored_status_led_set_on_with_color(PICO_COLORED_STATUS_LED_COLOR_FROM_RGB(red, green, blue));
}

void hw::RgbLed::off()
{
    colored_status_led_set_state(false);
}
