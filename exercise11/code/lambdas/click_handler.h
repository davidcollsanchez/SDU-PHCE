#ifndef CLICK_HANDLER_H
#define CLICK_HANDLER_H

#include <cstdint>
#include <functional>

#include "pico/stdlib.h"

namespace hw
{
    // The PicoBricks button, plus a callback that runs on every click.
    //
    // The callback is a std::function<void()>. It can hold a lambda with captures,
    // a lambda without captures, a plain function pointer or a functor.
    // The callback can be swapped at any time with set_callback().
    //
    // Like Session 4: the interrupt (ISR) only notes the click. poll() runs the
    // callback from main(), so the callback may use I2C, std::cout and so on.
    class ClickHandler
    {
    public:
        using Callback = std::function<void()>;

        explicit ClickHandler(std::uint32_t pin);
        virtual ~ClickHandler() noexcept;

        // Not copyable: the ISR points at one specific object.
        ClickHandler(const ClickHandler&) = delete;
        ClickHandler& operator=(const ClickHandler&) = delete;

        void set_callback(Callback callback);

        // Call this in the main loop. Runs the callback once per click.
        void poll();

    private:
        // The SDK wants a plain C function pointer here, not a std::function.
        // A static member function has no hidden 'this', so it fits.
        static void isr(unsigned int gpio, std::uint32_t events);

        std::uint32_t pin_;
        Callback callback_;
        volatile bool clicked_ {false};
        volatile std::uint32_t last_click_us_ {0};

        // The ISR is static, so it finds the object through this pointer.
        // That means one ClickHandler at a time.
        static ClickHandler* instance_;
    };
}

#endif  // CLICK_HANDLER_H
