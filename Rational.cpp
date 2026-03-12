#include "Rational.h"

#include <iostream>

using namespace std;


void Rational::initialize(const int numerator, const int denominator) {
    if (denominator == 0) {
        throw invalid_argument("Denominator can't be zero");
    }
    if (denominator < 0) {
        numer = -numerator;
        denom = -denominator;
    }
}

Rational::Rational(const int numerator, const int denominator) : numer(numerator), denom(denominator) {
    initialize(numerator, denominator);
    gcdND = greatest_common_divisor(numer, denom);
}

Rational::Rational(const Rational &copy) = default;

Rational::~Rational() = default;

Rational &Rational::operator=(const Rational &other) {
    if (&other != this) {
        numer = other.numer;
        denom = other.denom;
        gcdND = other.gcdND;
    }
    return *this;
};

Rational &Rational::operator=(const int i) {
    numer = denom * i;
    return *this;
}

int divide(int a) {
    while (a % 2 == 0) {
        a /= 2;
    }
    return a;
}

int Rational::greatest_common_divisor(int a, int b) {
    if (a == 0) {
        return b;
    }
    a = abs(a);
    b = abs(b);
    int d = 0;
    while (a % 2 == 0 && b % 2 == 0) {
        a /= 2;
        b /= 2;
        d++;
    }
    a = divide(a);
    b = divide(b);
    while (a != b) {
        if (a > b) {
            a = divide(a - b);
        } else {
            b = divide(b - a);
        }
    }
    return a * (1 << d);
}

array<Rational, 2> Rational::common_denominator(const Rational &a, const Rational &b) {
    const Rational norm_a = normalize(a);
    const Rational norm_b = normalize(b);
    const int gcd = greatest_common_divisor(norm_a.denom, norm_b.denom);
    const int lcm = norm_a.denom * (norm_b.denom / gcd);
    return {
        Rational{norm_a.numer * (norm_b.denom / gcd), lcm, NoCheck{}},
        Rational{norm_b.numer * (norm_a.denom / gcd), lcm, NoCheck{}}
    };
}

Rational Rational::normalize(const Rational &other) {
    return {other.numer / other.gcdND, other.denom / other.gcdND, NoCheck{}};
}

Rational Rational::normalized(const int numerator, const int denominator) {
    return normalize({numerator, denominator});
}

Rational Rational::operator+(const Rational &other) const {
    const array<Rational, 2> rationals = common_denominator(*this, other);
    return normalize(Rational(rationals[0].numer + rationals[1].numer, rationals[0].denom));;
}

Rational Rational::operator-(const Rational &other) const {
    return *this + -other;
}

Rational Rational::operator*(const Rational &other) const {
    const Rational norm_a = normalize(*this);
    const Rational norm_b = normalize(other);
    return normalize(Rational(norm_a.numer * norm_b.numer, norm_a.denom * norm_b.denom));
}

Rational Rational::operator/(const Rational &other) const {
    return *this * Rational(other.denom, other.numer);
}

Rational Rational::operator+() const {
    return *this;
}

Rational Rational::operator-() const {
    return Rational{-numer, denom, gcdND, NoCheck{}};
}

bool Rational::operator==(const Rational &other) const {
    return numer * other.denom == denom * other.numer;
}

bool Rational::operator>=(const Rational &other) const {
    return *this == other || *this > other;
}

bool Rational::operator<=(const Rational &other) const {
    return *this == other || *this < other;
}

bool Rational::operator>(const Rational &other) const {
    const array<Rational, 2> rationals = common_denominator(*this, other);
    return rationals[0].numer > rationals[1].numer;
}

bool Rational::operator<(const Rational &other) const {
    const array<Rational, 2> rationals = common_denominator(*this, other);
    return rationals[0].numer < rationals[1].numer;
}

ostream &operator<<(ostream &os, const Rational &r) {
    os << r.numer << "/" << r.denom;
    return os;
}

istream &operator>>(istream &is, Rational &r) {
    cout << "p = ";
    is >> r.numer;

    cout << "q = ";
    is >> r.denom;
    return is;
}

Rational operator+(const Rational &r, const int i) {
    return r + Rational{i};
}

Rational operator+(const int i, const Rational &r) {
    return r + i;
}

Rational operator-(const Rational &r, const int i) {
    return r + -i;
}

Rational operator-(const int i, const Rational &r) {
    return -r + i;
}

Rational operator*(const Rational &r, const int i) {
    return r * Rational{i};
};

Rational operator*(const int i, const Rational &r) {
    return r * i;
};

Rational operator/(const Rational &r, const int i) {
    return r * Rational{1, i};
}

Rational operator/(const int i, const Rational &r) {
    return Rational{r.denominator(), r.numerator()} * i;
};
