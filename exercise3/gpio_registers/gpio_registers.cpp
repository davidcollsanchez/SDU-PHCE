#include <cstdint>

#include "pico/stdlib.h"

constexpr uint32_t IO_BANK0_BASE_ADDR = 0x40014000u;
constexpr uint32_t PADS_BANK0_BASE_ADDR = 0x4001c000u;
constexpr uint32_t SIO_BASE_ADDR = 0xd0000000u;
constexpr uint32_t LED_PIN = 7u;
constexpr uint32_t BUTTON_PIN = 10u;

static inline volatile uint32_t& reg(uint32_t address)
{
    return *reinterpret_cast<volatile uint32_t*>(address);
}

int main()
{
    reg(PADS_BANK0_BASE_ADDR + 0x04u + 4u * LED_PIN) &= ~(1u << 7);

    reg(IO_BANK0_BASE_ADDR + 0x04u + 8u * LED_PIN) = 5u;

    reg(SIO_BASE_ADDR + 0x018u) = 1u << LED_PIN;
    reg(SIO_BASE_ADDR + 0x024u) = 1u << LED_PIN;

    reg(IO_BANK0_BASE_ADDR + 0x04u + 8u * BUTTON_PIN) = 5u;
    volatile uint32_t& button_pad = reg(PADS_BANK0_BASE_ADDR + 0x04u + 4u * BUTTON_PIN);
    button_pad |= 1u << 6;
    button_pad &= ~(1u << 3);
    button_pad |= 1u << 2;

    while (true)
    {
        bool button_pressed = reg(SIO_BASE_ADDR + 0x004u) & (1u << BUTTON_PIN);

        if (button_pressed)
        {
            reg(SIO_BASE_ADDR + 0x014u) = 1u << LED_PIN;
        }
        else
        {
            reg(SIO_BASE_ADDR + 0x018u) = 1u << LED_PIN;
        }

        sleep_ms(10);
    }
}
