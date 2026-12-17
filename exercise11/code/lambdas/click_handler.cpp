#include "click_handler.h"

#include <cstdint>
#include <utility>

#include "hardware/gpio.h"
#include "pico/stdlib.h"

namespace
{
    constexpr std::uint32_t DEBOUNCE_US {20'000};  // 20 ms, as in Session 4
}

hw::ClickHandler* hw::ClickHandler::instance_ {nullptr};

hw::ClickHandler::ClickHandler(std::uint32_t pin) : pin_ {pin}
{
    gpio_init(pin_);
    gpio_set_dir(pin_, GPIO_IN);
    gpio_pull_down(pin_);  // pressed = high

    instance_ = this;
    gpio_set_irq_enabled_with_callback(pin_, GPIO_IRQ_EDGE_RISE, true, &ClickHandler::isr);
}

hw::ClickHandler::~ClickHandler() noexcept
{
    gpio_set_irq_enabled(pin_, GPIO_IRQ_EDGE_RISE, false);
    instance_ = nullptr;
}

void hw::ClickHandler::set_callback(Callback callback)
{
    // std::move: the std::function is handed over, not copied
    callback_ = std::move(callback);
}

void hw::ClickHandler::poll()
{
    if (!clicked_)
    {
        return;
    }
    clicked_ = false;

    // An empty std::function converts to false. Calling it would throw.
    if (callback_)
    {
        callback_();
    }
}

void hw::ClickHandler::isr(unsigned int gpio, std::uint32_t events)
{
    if (instance_ == nullptr || gpio != instance_->pin_ || (events & GPIO_IRQ_EDGE_RISE) == 0u)
    {
        return;
    }

    const std::uint32_t now_us {time_us_32()};
    if (now_us - instance_->last_click_us_ < DEBOUNCE_US)
    {
        return;  // bounce
    }
    instance_->last_click_us_ = now_us;
    instance_->clicked_ = true;
}
