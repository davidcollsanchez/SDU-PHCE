#include <iostream>

#include "pico/stdlib.h"

void countdown(int n)
{
    if (n == 0)
    {
        std::cout << "Liftoff!" << std::endl;
        return;
    }
    std::cout << n << std::endl;
    countdown(n - 1);
    std::cout << "back in " << n << std::endl;
}

int sum_to(int n)
{
    if (n == 0)
    {
        return 0;
    }
    return n + sum_to(n - 1);
}

int factorial(int n)
{
    if (n == 0)
    {
        return 1;
    }
    return n * factorial(n - 1);
}

int main()
{
    stdio_init_all();
    sleep_ms(2000);

    countdown(5);
    std::cout << "sum_to(10) = " << sum_to(10) << std::endl;
    std::cout << "factorial(5) = " << factorial(5) << std::endl;

    while (true)
    {
        sleep_ms(1000);
    }
}
