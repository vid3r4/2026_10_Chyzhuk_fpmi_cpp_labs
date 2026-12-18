#include "oop_complex.h"

#include <cmath>
#include <stdexcept>

Complex::Complex(double Real, double Imag) : m_Real(Real), m_Imag(Imag) {
}

void Complex::Real(double Real) {
    m_Real = Real;
}

void Complex::Imag(double Imag) {
    m_Imag = Imag;
}

double Complex::Real() const {
    return m_Real;
}

double Complex::Imag() const {
    return m_Imag;
}

double Complex::Abs() const {
    return std::hypot(m_Real, m_Imag);
}

Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-m_Real, -m_Imag);
}

Complex& Complex::operator+=(const Complex& other) {
    m_Real += other.m_Real;
    m_Imag += other.m_Imag;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    m_Real -= other.m_Real;
    m_Imag -= other.m_Imag;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    const double new_real = m_Real * other.m_Real - m_Imag * other.m_Imag;
    const double new_imag = m_Real * other.m_Imag + m_Imag * other.m_Real;
    m_Real = new_real;
    m_Imag = new_imag;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    const double denom = other.m_Real * other.m_Real + other.m_Imag * other.m_Imag;
    if (denom == 0.0) {
        throw std::invalid_argument("Division by zero");
    }
    const double new_real = (m_Real * other.m_Real + m_Imag * other.m_Imag) / denom;
    const double new_imag = (m_Imag * other.m_Real - m_Real * other.m_Imag) / denom;
    m_Real = new_real;
    m_Imag = new_imag;
    return *this;
}

Complex operator+(const Complex& a, const Complex& b) {
    Complex result = a;
    result += b;
    return result;
}

Complex operator-(const Complex& a, const Complex& b) {
    Complex result = a;
    result -= b;
    return result;
}

Complex operator*(const Complex& a, const Complex& b) {
    Complex result = a;
    result *= b;
    return result;
}

Complex operator/(const Complex& a, const Complex& b) {
    Complex result = a;
    result /= b;
    return result;
}

bool operator==(const Complex& a, const Complex& b) {
    constexpr double kEps = 1e-9;
    return std::fabs(a.Real() - b.Real()) < kEps && std::fabs(a.Imag() - b.Imag()) < kEps;
}

bool operator!=(const Complex& a, const Complex& b) {
    return !(a == b);
}

std::ostream& operator<<(std::ostream& os, const Complex& c) {
    const double real = (c.m_Real == 0.0) ? 0.0 : c.m_Real;
    const double imag = (c.m_Imag == 0.0) ? 0.0 : c.m_Imag;

    os << real;
    if (imag >= 0.0) {
        os << '+' << imag << 'i';
    } else {
        os << imag << 'i';
    }
    return os;
}
