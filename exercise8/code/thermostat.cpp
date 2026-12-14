#include <cstdint>
#include <iostream>

#include "pico/stdlib.h"

constexpr std::uint32_t REPEAT_MS {5000};
constexpr float TARGET_CELSIUS {21.0f};
constexpr float COLD_CELSIUS {18.0f};
constexpr float START_CELSIUS {20.0f};

class FakeSensor
{
public:
    FakeSensor() { std::cout << "  FakeSensor made" << std::endl; }
    ~FakeSensor() { std::cout << "  FakeSensor gone" << std::endl; }

    float read() const { return celsius_; }
    void set(float celsius) { celsius_ = celsius; }

private:
    float celsius_ {START_CELSIUS};
};

class Heater
{
public:
    Heater() { std::cout << "  Heater made" << std::endl; }
    ~Heater() { std::cout << "  Heater gone" << std::endl; }

    bool is_on() const { return on_; }
    void set(bool on) { on_ = on; }

private:
    bool on_ {false};
};

class InheritingThermostat : public FakeSensor
{
public:
    explicit InheritingThermostat(float target) : target_ {target} {}

    void update() { heater_.set(read() < target_); }
    bool heating() const { return heater_.is_on(); }

private:
    float target_;
    Heater heater_;
};

class ComposingThermostat
{
public:
    ComposingThermostat(float target, const FakeSensor& sensor)
        : target_ {target}, sensor_ {sensor}
    {
    }

    void update() { heater_.set(sensor_.read() < target_); }
    bool heating() const { return heater_.is_on(); }

private:
    float target_;
    const FakeSensor& sensor_;
    Heater heater_;
};

int main()
{
    stdio_init_all();

    while (true)
    {
        std::cout << "-- IT: inheritance --" << std::endl;
        {
            InheritingThermostat it {TARGET_CELSIUS};
            it.set(COLD_CELSIUS);
            it.update();
            std::cout << "  it heating: " << (it.heating() ? "yes" : "no") << std::endl;
        }
        std::cout << "-- it is gone --" << std::endl;

        std::cout << "-- CT: composition and aggregation --" << std::endl;
        FakeSensor sensor;
        {
            ComposingThermostat ct {TARGET_CELSIUS, sensor};
            sensor.set(COLD_CELSIUS);
            ct.update();
            std::cout << "  ct heating: " << (ct.heating() ? "yes" : "no") << std::endl;
        }
        std::cout << "-- ct is gone --" << std::endl;

        std::cout << "  sensor: " << sensor.read() << " C" << std::endl;

        std::cout << std::endl;
        sleep_ms(REPEAT_MS);
    }
}
