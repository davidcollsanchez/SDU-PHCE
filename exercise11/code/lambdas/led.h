#ifndef LED_H
#define LED_H

#include <cstdint>

namespace hw
{
    // The PicoBricks red LED: a plain on/off pin (GP7).
    class Led
    {
    public:
        explicit Led(std::uint32_t pin);

        void set(bool on);
        bool is_on() const;

    private:
        std::uint32_t pin_;
        bool on_;
    };
}

#endif  // LED_H
