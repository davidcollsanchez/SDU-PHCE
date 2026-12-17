#include <cstdint>

#include "pico/stdlib.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t BLINK_MS {500};

class LedSwitch
{
public:
    explicit LedSwitch(std::uint32_t pin) : pin_ {pin}
    {
        gpio_init(pin_);
        gpio_set_dir(pin_, GPIO_OUT);
    }

    void operator()(bool on) const
    {
        gpio_put(pin_, on);
    }

private:
    std::uint32_t pin_;
};

int main()
{
    stdio_init_all();

    const LedSwitch led {LED_PIN};
    const auto led_lambda {[pin = LED_PIN](bool on) { gpio_put(pin, on); }};

    while (true)
    {
        led(true);
        sleep_ms(BLINK_MS);
        led_lambda(false);
        sleep_ms(BLINK_MS);
    }
}
