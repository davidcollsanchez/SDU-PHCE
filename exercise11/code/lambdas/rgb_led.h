#ifndef RGB_LED_H
#define RGB_LED_H

#include <cstdint>

namespace hw
{
    // The PicoBricks colored LED (a WS2812 on GP6), driven through pico_status_led,
    // as in Session 5. Needs PICO_DEFAULT_WS2812_PIN=6 in CMakeLists.txt.
    class RgbLed
    {
    public:
        RgbLed();

        // Each colour is 0 (off) to 255 (full). The LED is very bright: stay low.
        void set_color(std::uint8_t red, std::uint8_t green, std::uint8_t blue);
        void off();
    };
}

#endif  // RGB_LED_H
