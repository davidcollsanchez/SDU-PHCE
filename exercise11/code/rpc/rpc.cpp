#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string_view>

#include "core_rpc.h"
#include "pico/multicore.h"
#include "pico/stdlib.h"

constexpr std::uint32_t LED_PIN {7};
constexpr std::uint32_t SLOW_MS {1000};
constexpr std::uint32_t BLINK_MS {50};
constexpr std::uint32_t ROUND_MS {2000};
constexpr std::uint32_t CLAMP_LIMIT {5};

constexpr std::uint32_t WHICH_CORE {0};
constexpr std::uint32_t SLOW_DOUBLE {1};
constexpr std::uint32_t CLAMP {2};
constexpr std::uint32_t TOTAL {3};

std::uint32_t which_core(std::uint32_t)
{
    return get_core_num();
}

std::uint32_t slow_double(std::uint32_t value)
{
    sleep_ms(SLOW_MS);
    return value + value;
}

class Total
{
public:
    std::uint32_t operator()(std::uint32_t value)
    {
        total_ += value;
        return total_;
    }

private:
    std::uint32_t total_ {0};
};

void print_result(std::string_view name, std::uint32_t argument, std::uint32_t result)
{
    std::cout << name << "(" << argument << ") = ";
    if (result == rpc::NO_FUNCTION)
    {
        std::cout << "no function" << std::endl;
    }
    else
    {
        std::cout << result << std::endl;
    }
}

int main()
{
    stdio_init_all();

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    std::cout << "main() runs on core " << get_core_num() << std::endl;

    std::uint32_t limit {CLAMP_LIMIT};

    rpc::add(WHICH_CORE, which_core);

    rpc::add(SLOW_DOUBLE, slow_double);

    rpc::add(CLAMP, [limit](std::uint32_t value) { return std::min(value, limit); });

    rpc::add(TOTAL, Total {});

    rpc::start();

    auto count {1u};
    while (true)
    {
        std::cout << std::endl;
        print_result("which_core", 0, rpc::call(WHICH_CORE, 0));
        print_result("clamp", count, rpc::call(CLAMP, count));
        print_result("total", count, rpc::call(TOTAL, count));

        print_result("slow_double", count, rpc::call(SLOW_DOUBLE, count));

        rpc::send(SLOW_DOUBLE, count);
        auto toggles {0u};
        while (!rpc::ready())
        {
            gpio_put(LED_PIN, !gpio_get(LED_PIN));
            ++toggles;
            sleep_ms(BLINK_MS);
        }
        print_result("slow_double, non-blocking", count, rpc::receive());
        std::cout << "LED toggles while waiting: " << toggles << std::endl;

        ++count;
        sleep_ms(ROUND_MS);
    }
}
