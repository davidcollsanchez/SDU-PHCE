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

    void print() const { std::cout << numerator_ << '/' << denominator_; }

    Fraction& operator+=(const Fraction& other)
    {
        numerator_ = numerator_ * other.denominator_ + other.numerator_ * denominator_;
        denominator_ *= other.denominator_;
        reduce();
        return *this;
    }

    Fraction operator+(const Fraction& other) const
    {
        Fraction result {*this};
        result += other;
        return result;
    }

    Fraction operator*(int factor) const
    {
        return Fraction {numerator_ * factor, denominator_};
    }

    bool operator==(const Fraction& other) const
    {
        return numerator_ == other.numerator_ && denominator_ == other.denominator_;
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

Fraction operator-(const Fraction& left, const Fraction& right)
{
    const int numerator {left.numerator() * right.denominator()
                         - right.numerator() * left.denominator()};
    return Fraction {numerator, left.denominator() * right.denominator()};
}

Fraction operator*(int factor, const Fraction& fraction)
{
    return fraction * factor;
}

void show(const char* label, const Fraction& fraction)
{
    std::cout << label;
    fraction.print();
    std::cout << std::endl;
}

int main()
{
    stdio_init_all();

    while (true)
    {
        const Fraction half {1, 2};
        const Fraction third {1, 3};
        show("half          = ", half);
        show("third         = ", third);

        Fraction sum {0, 1};
        sum += third;
        sum += third;
        sum += third;
        show("sum           = ", sum);
        show("half - third  = ", half - third);

        show("half + third  = ", half + third);
        show("half * 3      = ", half * 3);
        show("3 * half      = ", 3 * half);
        std::cout << "sum == 1/1: " << (sum == Fraction {1, 1} ? "yes" : "no") << std::endl;

        std::cout << std::endl;
        sleep_ms(REPEAT_MS);
    }
}
