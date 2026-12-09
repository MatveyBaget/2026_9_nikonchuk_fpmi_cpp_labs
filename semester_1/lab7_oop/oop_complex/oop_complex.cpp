#include "oop_complex.h"

Complex::Complex(double real, double imag) : real_(real), imag_(imag) {
}

double Complex::Real() const {
    return real_;
}

double Complex::Imag() const {
    return imag_;
}

void Complex::Real(double real) {
    real_ = real;
}

void Complex::Imag(double imag) {
    imag_ = imag;
}

double Complex::Abs() const {
    return std::hypot(real_, imag_);
}

Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-real_, -imag_);
}

Complex& Complex::operator+=(const Complex& other) {
    real_ += other.real_;
    imag_ += other.imag_;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    real_ -= other.real_;
    imag_ -= other.imag_;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    double new_real = real_ * other.real_ - imag_ * other.imag_;
    double new_imag = real_ * other.imag_ + imag_ * other.real_;
    real_ = new_real;
    imag_ = new_imag;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    double denom = other.real_ * other.real_ + other.imag_ * other.imag_;
    double new_real = (real_ * other.real_ + imag_ * other.imag_) / denom;
    double new_imag = (imag_ * other.real_ - real_ * other.imag_) / denom;
    real_ = new_real;
    imag_ = new_imag;
    return *this;
}

Complex operator+(Complex lhs, const Complex& rhs) {
    lhs += rhs;
    return lhs;
}

Complex operator-(Complex lhs, const Complex& rhs) {
    lhs -= rhs;
    return lhs;
}

Complex operator*(Complex lhs, const Complex& rhs) {
    lhs *= rhs;
    return lhs;
}

Complex operator/(Complex lhs, const Complex& rhs) {
    lhs /= rhs;
    return lhs;
}

bool operator==(const Complex& lhs, const Complex& rhs) {
    return lhs.Real() == rhs.Real() && lhs.Imag() == rhs.Imag();
}

bool operator!=(const Complex& lhs, const Complex& rhs) {
    return !(lhs == rhs);
}
