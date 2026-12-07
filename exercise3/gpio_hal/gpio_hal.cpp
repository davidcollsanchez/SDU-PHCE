#include <cstdint>

#include "hardware/structs/io_bank0.h"
#include "hardware/structs/padsbank0.h"
#include "hardware/structs/sio.h"
#include "pico/stdlib.h"

constexpr uint32_t LED_PIN = 7u;
constexpr uint32_t BUTTON_PIN = 10u;

int main()
{

    pads_bank0_hw->io[LED_PIN] &= ~PADS_BANK0_GPIO0_OD_BITS;
    io_bank0_hw->io[LED_PIN].ctrl = GPIO_FUNC_SIO;
    sio_hw->gpio_clr = 1u << LED_PIN;
    sio_hw->gpio_oe_set = 1u << LED_PIN;

    io_bank0_hw->io[BUTTON_PIN].ctrl = GPIO_FUNC_SIO;
    pads_bank0_hw->io[BUTTON_PIN] |= PADS_BANK0_GPIO0_IE_BITS;
    pads_bank0_hw->io[BUTTON_PIN] &= ~PADS_BANK0_GPIO0_PUE_BITS;
    pads_bank0_hw->io[BUTTON_PIN] |= PADS_BANK0_GPIO0_PDE_BITS;

    while (true)
    {
        bool button_pressed = sio_hw->gpio_in & (1u << BUTTON_PIN);

        if (button_pressed)
        {
            sio_hw->gpio_set = 1u << LED_PIN;
        }
        else
        {
            sio_hw->gpio_clr = 1u << LED_PIN;
        }

        sleep_ms(10);
    }
}
