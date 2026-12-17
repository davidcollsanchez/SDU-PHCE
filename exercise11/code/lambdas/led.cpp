#include "led.h"

#include <cstdint>

#include "hardware/gpio.h"

hw::Led::Led(std::uint32_t pin) : pin_ {pin}, on_ {false}
{
    gpio_init(pin_);
    gpio_set_dir(pin_, GPIO_OUT);
    gpio_put(pin_, on_);
}

void hw::Led::set(bool on)
{
    on_ = on;
    gpio_put(pin_, on_);
}

bool hw::Led::is_on() const
{
    return on_;
}
