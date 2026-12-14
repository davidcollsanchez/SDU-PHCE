#include <cstdint>
#include <iostream>
#include <string>

#include "pico/stdlib.h"

constexpr std::uint32_t REPEAT_MS {5000};

template <typename Derived>
class Device
{
public:
    const std::string& name() const { return name_; }

    void describe() const { std::cout << name_ << " describe(): a device" << std::endl; }

    void self_test() const { static_cast<const Derived*>(this)->run_self_test(); }

protected:
    explicit Device(const std::string& name) : name_ {name} {}

private:
    std::string name_;
};

class Buzzer : public Device<Buzzer>
{
public:
    Buzzer() : Device<Buzzer> {"Buzzer"} {}

    void describe() const { std::cout << name() << " describe(): makes a sound" << std::endl; }

    void run_self_test() const { std::cout << name() << " self_test(): beep" << std::endl; }
};

class Button : public Device<Button>
{
public:
    Button() : Device<Button> {"Button"} {}

    void describe() const { std::cout << name() << " describe(): reads a press" << std::endl; }

    void run_self_test() const { std::cout << name() << " self_test(): press me" << std::endl; }
};

template <typename Derived>
void check(const Device<Derived>& device)
{
    device.describe();
    device.self_test();
}

int main()
{
    stdio_init_all();

    while (true)
    {
        const Buzzer buzzer;

        std::cout << "-- called on the object --" << std::endl;
        buzzer.describe();
        buzzer.self_test();
        const Button button;
        button.describe();
        button.self_test();

        std::cout << "-- called through const Device<Derived>& --" << std::endl;
        check(buzzer);
        check(button);

        std::cout << "sizeof: Buzzer " << sizeof(Buzzer) << " bytes" << std::endl;
        std::cout << std::endl;
        sleep_ms(REPEAT_MS);
    }
}
