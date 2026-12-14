#include <cstdint>
#include <iostream>

#include "hardware/i2c.h"
#include "i2c_bus.h"
#include "pico/stdlib.h"
#include "shtc3.h"

constexpr std::uint32_t SDA_PIN {4};
constexpr std::uint32_t SCL_PIN {5};
constexpr std::uint32_t I2C_BAUDRATE {100'000};
constexpr std::uint32_t UPDATE_MS {2000};

constexpr unsigned FIRST_ADDRESS {0x08};
constexpr unsigned LAST_ADDRESS {0x77};

void scan(hw::I2cBus& bus)
{
    std::cout << "I2C devices:";
    for (unsigned address {FIRST_ADDRESS}; address <= LAST_ADDRESS; ++address)
    {
        if (bus.probe(static_cast<std::uint8_t>(address)))
        {
            std::cout << " 0x" << std::hex << address << std::dec;
        }
    }
    std::cout << std::endl;
}

int main()
{
    stdio_init_all();

    std::cout << "climate started" << std::endl;

    hw::I2cBus bus {i2c0, SDA_PIN, SCL_PIN, I2C_BAUDRATE};
    if (!bus.is_free())
    {
        std::cout << "I2C bus is stuck. Take the power off the Pico and the PicoBricks, "
                  << "then put it back." << std::endl;
    }

    hw::Shtc3 sensor {bus};
    scan(bus);

    while (true)
    {
        if (sensor.measure())
        {
            std::cout << "Temperature: " << sensor.temperature() << " C, humidity: "
                      << sensor.humidity() << " %" << std::endl;
        }
        else
        {
            std::cout << "measure failed" << std::endl;
        }

        sleep_ms(UPDATE_MS);
    }
}
