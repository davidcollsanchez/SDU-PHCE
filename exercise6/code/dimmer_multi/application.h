#ifndef APPLICATION_H
#define APPLICATION_H

#include "potentiometer.h"
#include "pwm_led.h"

namespace app
{
    class Application
    {
    public:
        Application(const hw::Potentiometer& pot, hw::PwmLed& led);

        void run();

    private:
        const hw::Potentiometer& pot_;
        hw::PwmLed& led_;
    };
}

#endif
