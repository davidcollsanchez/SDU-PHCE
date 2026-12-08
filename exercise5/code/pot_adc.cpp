#include <cstdint>
#include <iostream>

#include "hardware/adc.h"
#include "pico/stdlib.h"

constexpr uint POT_PIN {26};
constexpr uint POT_ADC_INPUT {0};
constexpr float VREF {3.3f};
constexpr float ADC_MAX {4095.0f};
constexpr float POT_OHMS {10000.0f};

float raw_to_volts(std::uint16_t raw)
{
    return raw / ADC_MAX * VREF;
}

float raw_to_ohms(std::uint16_t raw)
{
    return raw / ADC_MAX * POT_OHMS;
}

int main()
{
    stdio_init_all();

    adc_init();
    adc_gpio_init(POT_PIN);
    adc_select_input(POT_ADC_INPUT);

    std::cout << "pot_adc started. Turn the knob." << std::endl;

    while (true)
    {
        const std::uint16_t raw {adc_read()};

        std::cout << "raw " << raw
                  << "  volts " << raw_to_volts(raw)
                  << "  ohms " << raw_to_ohms(raw)
                  << "  9-bit " << (raw >> 3) << std::endl;

        sleep_ms(250);
    }
}
