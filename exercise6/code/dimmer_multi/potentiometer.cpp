#include "potentiometer.h"

#include <cstdint>

#include "hardware/adc.h"

namespace
{
    constexpr std::uint32_t ADC_FIRST_PIN {26};
}

hw::Potentiometer::Potentiometer(std::uint32_t pin) : pin_ {pin}, adc_input_ {pin - ADC_FIRST_PIN}
{
    adc_init();
    adc_gpio_init(pin_);
}

std::uint16_t hw::Potentiometer::read() const
{
    adc_select_input(adc_input_);
    return adc_read();
}
