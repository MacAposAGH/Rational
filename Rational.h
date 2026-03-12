#pragma once
#include <array>
#include <iosfwd>

using namespace std;

class Rational {
public:
    Rational(int numerator, int denominator = 1);

    ~Rational();

    Rational(const Rational &copy);

    Rational &operator=(const Rational &other);

    Rational &operator=(int i);

    int numerator() const { return numer; }
    int denominator() const { return denom; }
    int greatestCommonDivisor() const { return gcdND; }

    static int greatest_common_divisor(int a, int b);

    static array<Rational, 2> common_denominator(const Rational &a, const Rational &b);

    static Rational normalize(const Rational &other);

    static Rational normalized(int numerator, int denominator);

    Rational operator+(const Rational &other) const;

    Rational operator-(const Rational &other) const;

    Rational operator*(const Rational &other) const;

    Rational operator/(const Rational &other) const;

    Rational operator+() const;

    Rational operator-() const;

    bool operator==(const Rational &other) const;

    bool operator>=(const Rational &other) const;

    bool operator<=(const Rational &other) const;

    bool operator>(const Rational &other) const;

    bool operator<(const Rational &other) const;

private:
    int numer;
    int denom;
    int gcdND;

    struct NoCheck {
    };

    Rational(const int numerator, const int denominator, const NoCheck) : numer(numerator), denom(denominator),
                                                                          gcdND(greatest_common_divisor(
                                                                              numerator, denominator)) {
    }

    Rational(const int numerator, const int denominator, const int gcd, const NoCheck) : numer(numerator),
        denom(denominator),
        gcdND(gcd) {
    }

    void initialize(int numerator, int denominator);

    friend std::ostream &operator<<(std::ostream &, const Rational &);

    friend std::istream &operator>>(std::istream &, Rational &);
};

Rational operator+(const Rational &r, int i);

Rational operator+(int i, const Rational &r);

Rational operator-(const Rational &r, int i);

Rational operator-(int i, const Rational &r);

Rational operator*(const Rational &r, int i);

Rational operator*(int i, const Rational &r);

Rational operator/(const Rational &r, int i);

Rational operator/(int i, const Rational &r);
