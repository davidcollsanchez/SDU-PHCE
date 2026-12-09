#include <cstdint>
#include <iostream>

#include "pico/stdlib.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t BLINK_MS {1000};

class Led
{
public:
    explicit Led(std::uint32_t pin) : pin_ {pin}, state_ {false}
    {
        gpio_init(pin_);
        gpio_set_dir(pin_, GPIO_OUT);
        gpio_put(pin_, state_);
    }

    void on()
    {
        state_ = true;
        gpio_put(pin_, state_);
    }

    void off()
    {
        state_ = false;
        gpio_put(pin_, state_);
    }

    void toggle()
    {
        if (state_)
        {
            off();
        }
        else
        {
            on();
        }
    }

    bool is_on() const
    {
        return state_;
    }

private:
    std::uint32_t pin_;
    bool state_;
};

int main()
{
    stdio_init_all();

    Led led {LED_PIN};

    while (true)
    {
        led.toggle();
        std::cout << (led.is_on() ? "LED is on" : "LED is off") << std::endl;
        sleep_ms(BLINK_MS);
    }
}
