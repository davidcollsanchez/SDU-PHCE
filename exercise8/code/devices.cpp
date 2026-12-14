#include <cstdint>
#include <iostream>
#include <string>

#include "pico/stdlib.h"

constexpr std::uint32_t REPEAT_MS {5000};

class Device
{
public:
    explicit Device(const std::string& name) : name_ {name} {}
    virtual ~Device() = default;

    const std::string& name() const { return name_; }

    void describe() const { std::cout << name_ << " describe(): a device" << std::endl; }

    virtual void self_test() const { std::cout << name_ << " self_test(): no test" << std::endl; }

private:
    std::string name_;
};

class Buzzer : public Device
{
public:
    Buzzer() : Device {"Buzzer"} {}

    void describe() const { std::cout << name() << " describe(): makes a sound" << std::endl; }

    void self_test() const override { std::cout << name() << " self_test(): beep" << std::endl; }
};

class Button : public Device
{
public:
    Button() : Device {"Button"} {}

    void describe() const { std::cout << name() << " describe(): reads a press" << std::endl; }

    void self_test() const override { std::cout << name() << " self_test(): press me" << std::endl; }
};

void check(const Device& device)
{
    device.describe();
    device.self_test();
}

int main()
{
    stdio_init_all();

    while (true)
    {
        const Device device {"Device"};
        const Buzzer buzzer;

        std::cout << "-- called on the object --" << std::endl;
        device.describe();
        device.self_test();
        buzzer.describe();
        buzzer.self_test();
        const Button button;
        button.describe();
        button.self_test();

        std::cout << "-- called through const Device& --" << std::endl;
        check(device);
        check(buzzer);
        check(button);

        std::cout << "sizeof: Buzzer " << sizeof(Buzzer) << " bytes" << std::endl;
        std::cout << std::endl;
        sleep_ms(REPEAT_MS);
    }
}
