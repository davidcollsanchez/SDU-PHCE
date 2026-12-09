#include "application.h"

#include <cstdint>
#include <iostream>

#include "pico/stdlib.h"

namespace
{
    constexpr std::uint32_t ADC_TO_PWM_SHIFT {4};
    constexpr std::uint32_t UPDATE_MS {100};
}

app::Application::Application(const hw::Potentiometer& pot, hw::PwmLed& led)
    : pot_ {pot}, led_ {led}
{
}

void app::Application::run()
{
    while (true)
    {
        const std::uint16_t raw {pot_.read()};
        led_.set_level(static_cast<std::uint16_t>(raw >> ADC_TO_PWM_SHIFT));

        std::cout << "raw " << raw << "  level " << led_.level() << std::endl;

        sleep_ms(UPDATE_MS);
    }
}
