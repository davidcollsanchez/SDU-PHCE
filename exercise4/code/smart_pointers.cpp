#include <iostream>
#include <memory>

#include "pico/stdlib.h"

int main()
{
    stdio_init_all();

    int* raw {new int {42}};
    std::cout << "*raw = " << *raw << std::endl;

    delete raw;
    raw = nullptr;

    std::cout << "raw is " << (raw ? "still set" : "nullptr") << std::endl;

    std::unique_ptr<int> first {std::make_unique<int>(42)};
    std::unique_ptr<int> second {nullptr};

    second = std::move(first);

    std::cout << "first is " << (first ? "full" : "empty")
              << ", second is " << (second ? "full" : "empty") << std::endl;

    while (true)
    {
        sleep_ms(1000);
    }
}
