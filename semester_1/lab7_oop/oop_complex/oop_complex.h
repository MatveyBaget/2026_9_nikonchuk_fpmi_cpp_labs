#pragma once

#include <cmath>

class Complex {
private:
    double real_ = 0.0;
    double imag_ = 0.0;

public:
    Complex() = default;
    Complex(double real, double imag = 0.0);

    double Real() const;
    double Imag() const;

    void Real(double real);
    void Imag(double imag);

    double Abs() const;

    Complex operator+() const;
    Complex operator-() const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);
};

Complex operator+(Complex lhs, const Complex& rhs);
Complex operator-(Complex lhs, const Complex& rhs);
Complex operator*(Complex lhs, const Complex& rhs);
Complex operator/(Complex lhs, const Complex& rhs);

bool operator==(const Complex& lhs, const Complex& rhs);
bool operator!=(const Complex& lhs, const Complex& rhs);
