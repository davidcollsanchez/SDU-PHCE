#ifndef POTENTIOMETER_H
#define POTENTIOMETER_H

#include <cstdint>

namespace hw
{
    class Potentiometer
    {
    public:
        static constexpr std::uint16_t MAX_VALUE {4095};

        explicit Potentiometer(std::uint32_t pin);

        std::uint16_t read() const;

    private:
        std::uint32_t pin_;
        std::uint32_t adc_input_;
    };
}

#endif
