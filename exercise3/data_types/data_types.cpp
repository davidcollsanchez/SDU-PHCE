#include <cstdint>
#include <iostream>
#include <limits>

#include "pico/stdlib.h"

void print_size(const char* label, std::size_t size)
{
    std::cout << "Size of " << label << " : " << size << " byte(s)" << std::endl;
}

int main()
{
    stdio_init_all();

    print_size("char", sizeof(char));
    print_size("int", sizeof(int));
    print_size("short", sizeof(short));
    print_size("long", sizeof(long));
    print_size("long long", sizeof(long long));
    print_size("unsigned int", sizeof(unsigned int));
    print_size("bool", sizeof(bool));
    print_size("float", sizeof(float));
    print_size("double", sizeof(double));
    print_size("long double", sizeof(long double));
    print_size("char16_t", sizeof(char16_t));
    print_size("size_t", sizeof(std::size_t));

    std::cout << std::endl;

    uint8_t age = 25;

    std::cout << "uint8_t value   : " << static_cast<int>(age) << std::endl;
    print_size("uint8_t", sizeof(uint8_t));

    std::cout << "uint8_t minimum : "
              << static_cast<int>(std::numeric_limits<uint8_t>::min()) << std::endl;
    std::cout << "uint8_t maximum : "
              << static_cast<int>(std::numeric_limits<uint8_t>::max()) << std::endl;
    std::cout << std::endl;

    uint8_t number;

    number = 0;
    std::cout << "number = " << static_cast<int>(number) << std::endl;

    number = 255;
    std::cout << "number = " << static_cast<int>(number) << std::endl;

    number = 256;
    std::cout << "number = " << static_cast<int>(number) << std::endl;

    while (true)
    {
        sleep_ms(1000);
    }
}
