#include <cstdint>
#include <iostream>
#include <numeric>

#include "pico/stdlib.h"

constexpr std::uint32_t REPEAT_MS {5000};

class Fraction
{
public:
    Fraction(int numerator, int denominator)
        : numerator_ {numerator}, denominator_ {denominator}
    {
        reduce();
    }

    int numerator() const { return numerator_; }
    int denominator() const { return denominator_; }

    Fraction operator-() const
    {
        return Fraction {-numerator_, denominator_};
    }

    Fraction& operator++()
    {
        numerator_ += denominator_;
        return *this;
    }

    Fraction& operator--()
    {
        numerator_ -= denominator_;
        return *this;
    }

    const Fraction operator++(int)
    {
        const Fraction copy {*this};
        ++(*this);
        return copy;
    }

    const Fraction operator--(int)
    {
        const Fraction copy {*this};
        --(*this);
        return copy;
    }

private:
    void reduce()
    {
        const int divisor {std::gcd(numerator_, denominator_)};
        numerator_ /= divisor;
        denominator_ /= divisor;
        if (denominator_ < 0)
        {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
    }

    int numerator_;
    int denominator_;
};

bool operator==(const Fraction& left, const Fraction& right)
{
    return left.numerator() == right.numerator() && left.denominator() == right.denominator();
}

std::ostream& operator<<(std::ostream& stream, const Fraction& fraction)
{
    stream << fraction.numerator() << '/' << fraction.denominator();
    return stream;
}

void show(const char* label, const Fraction& fraction)
{
    std::cout << label << fraction << std::endl;
}

int main()
{
    stdio_init_all();

    while (true)
    {
        Fraction f {3, 4};
        show("f   = ", f);

        show("-f  = ", -f);
        show("f   = ", f);

        show("++f = ", ++f);
        show("f   = ", f);
        show("f++ = ", f++);
        show("f   = ", f);

        show("--f = ", --f);
        show("f   = ", f);
        show("f-- = ", f--);
        show("f   = ", f);

        std::cout << "f == 3/4: " << (f == Fraction {3, 4} ? "yes" : "no") << std::endl;

        std::cout << "f = " << f << ", -f = " << -f << ", f++ = " << f++ << std::endl;

        std::cout << std::endl;
        sleep_ms(REPEAT_MS);
    }
}
