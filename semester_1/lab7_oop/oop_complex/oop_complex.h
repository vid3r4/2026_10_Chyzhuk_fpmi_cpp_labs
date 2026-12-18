#pragma once

#include <iostream>

class Complex {
private:
    double m_Real = 0.0;
    double m_Imag = 0.0;

public:
    Complex(double Real = 0.0, double Imag = 0.0);
    Complex(const Complex& other) = default;

    void Real(double Real);
    void Imag(double Imag);

    Complex& operator=(const Complex& other) = default;

    double Real() const;
    double Imag() const;
    double Abs() const;

    Complex operator+() const;
    Complex operator-() const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

    friend std::ostream& operator<<(std::ostream& os, const Complex& c);
    friend std::istream& operator>>(std::istream& is, Complex& c);
};

Complex operator+(const Complex& a, const Complex& b);
Complex operator-(const Complex& a, const Complex& b);
Complex operator*(const Complex& a, const Complex& b);
Complex operator/(const Complex& a, const Complex& b);

bool operator==(const Complex& a, const Complex& b);
bool operator!=(const Complex& a, const Complex& b);
