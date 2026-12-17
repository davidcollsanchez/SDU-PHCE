#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <string>
#include <string_view>

#include "click_handler.h"
#include "hardware/i2c.h"
#include "i2c_bus.h"
#include "led.h"
#include "pico/stdlib.h"
#include "rgb_led.h"
#include "ssd1306.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t BUTTON_PIN {10};
constexpr std::uint32_t SDA_PIN {4};
constexpr std::uint32_t SCL_PIN {5};
constexpr std::uint32_t I2C_BAUDRATE {100'000};
constexpr std::uint32_t POLL_MS {10};
constexpr std::uint8_t DIM {40};
constexpr std::size_t CALLBACK_COUNT {7};

constexpr std::uint32_t TEXT_COLUMN {0};
constexpr std::uint32_t TEXT_PAGE {3};

constexpr int SMALL {2};
constexpr int BIG {3};
constexpr int BEFORE {10};
constexpr int AFTER {99};
constexpr int ADD {5};
constexpr double FRACTION {3.5};

void say_hello()
{
    std::cout << "plain function: hello" << std::endl;
}

void show_lambda_types()
{
    std::cout << "=== Lambda types ===" << std::endl;

    auto no_capture {[]() { std::cout << "1. no captures" << std::endl; }};
    no_capture();

    auto add {[](int a, int b) -> int { return a + b; }};
    std::cout << "2. add(2, 3) = " << add(SMALL, BIG) << std::endl;

    auto by_ref_count {0};
    auto by_ref {[&by_ref_count]() { ++by_ref_count; }};
    by_ref();
    by_ref();
    std::cout << "3. by reference: original is now " << by_ref_count << std::endl;

    int value {BEFORE};
    auto by_value {[value]() { std::cout << "4. by value: " << value << std::endl; }};
    value = AFTER;
    by_value();

    auto original {0};
    auto mutable_lambda {[original]() mutable { return ++original; }};
    mutable_lambda();
    std::cout << "5. mutable: copy = " << mutable_lambda() << ", original = " << original
              << std::endl;

    auto counter {[n = 0]() mutable { return ++n; }};
    counter();
    counter();
    std::cout << "6. init capture: third call = " << counter() << std::endl;

    auto show {[](auto x) { std::cout << "7. generic: " << x << std::endl; }};
    show(BEFORE);
    show(FRACTION);
    show("text");

    auto make_adder {[](int n) { return [n](int x) { return x + n; }; }};
    auto add_five {make_adder(ADD)};
    std::cout << "8. factory: add_five(10) = " << add_five(BEFORE) << std::endl;

    auto stored_auto {[]() { std::cout << "a) auto" << std::endl; }};
    stored_auto();

    void (*stored_pointer)() {[]() { std::cout << "b) function pointer" << std::endl; }};
    stored_pointer();

    stored_pointer = say_hello;
    stored_pointer();

    std::function<void()> stored_function {
        [value]() { std::cout << "c) std::function, captured = " << value << std::endl; }};
    stored_function();
    stored_function = []() { std::cout << "c) same std::function, another lambda" << std::endl; };
    stored_function();
    stored_function = say_hello;
    stored_function();

    std::cout << "=== end ===" << std::endl << std::endl;
}

struct NamedCallback
{
    std::string_view name;
    std::function<void()> action;
};

int main()
{
    stdio_init_all();

    std::cout << "lambdas started" << std::endl;
    show_lambda_types();

    hw::Led led {LED_PIN};
    hw::RgbLed rgb;
    hw::I2cBus bus {i2c0, SDA_PIN, SCL_PIN, I2C_BAUDRATE};
    if (!bus.is_free())
    {
        std::cout << "I2C bus is stuck. Take the power off the Pico and the PicoBricks, "
                  << "then put it back." << std::endl;
    }
    hw::Ssd1306 display {bus};
    hw::ClickHandler button {BUTTON_PIN};

    auto led_on {[&led]() { led.set(true); }};

    auto make_color_callback {[&rgb](std::uint8_t red, std::uint8_t green, std::uint8_t blue)
                              {
                                  return [&rgb, red, green, blue]()
                                  { rgb.set_color(red, green, blue); };
                              }};
    auto color_red {make_color_callback(DIM, 0, 0)};
    auto color_green {make_color_callback(0, DIM, 0)};
    auto color_blue {make_color_callback(0, 0, DIM)};

    auto oled_text {[&display]()
                    {
                        display.clear();
                        display.draw_text(TEXT_COLUMN, TEXT_PAGE, "Hello, lambda!");
                        display.show();
                    }};

    auto console_print {[]() { std::cout << "Button pressed!" << std::endl; }};

    auto combined {[led_on, color_green, console_print, oled_text]()
                   {
                       led_on();
                       color_green();
                       console_print();
                       oled_text();
                   }};

    auto all_off {[&led, &rgb, &display]()
                  {
                      led.set(false);
                      rgb.off();
                      display.clear();
                      display.show();
                  }};

    const std::array<NamedCallback, CALLBACK_COUNT> callbacks {{
        {"LED on", led_on},
        {"Colored LED: red", color_red},
        {"Colored LED: blue", color_blue},
        {"OLED text", oled_text},
        {"Console print", console_print},
        {"Combined", combined},
        {"All off", all_off},
    }};

    button.set_callback([&callbacks, index = std::size_t {0}]() mutable
                        {
                            std::cout << "Running: " << callbacks[index].name << std::endl;
                            callbacks[index].action();
                            index = (index + 1) % callbacks.size();
                        });

    button.set_callback([&led, &display, clicks = 0u]() mutable
                        {
                            ++clicks;
                            led.set(!led.is_on());
                            const std::string state {led.is_on() ? "LED on" : "LED off"};
                            display.clear();
                            display.draw_text(TEXT_COLUMN, TEXT_PAGE,
                                              "Click " + std::to_string(clicks) + ": " + state);
                            display.show();
                            std::cout << "Click " << clicks << ": " << state << std::endl;
                        });

    std::cout << "Press the button." << std::endl;

    while (true)
    {
        button.poll();
        sleep_ms(POLL_MS);
    }
}
