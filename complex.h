#ifndef COMPLEX_COMPLEX_H
#define COMPLEX_COMPLEX_H
#include <stdexcept>

class complex {
    int real, imaginary;

public:
    complex() : real(0), imaginary(0) {
    }

    complex(int _real, int _imaginary) : real(_real), imaginary(_imaginary) {
    }

    complex(std::string &str) {
        std::istringstream iss(str);
        char i_sign;
        int _real, _imaginary;
        iss >> _real >> _imaginary >> i_sign;
        if (i_sign != 'i') throw std::invalid_argument("Cant parse it");
        this->real = _real;
        this->imaginary = _imaginary;
    }

    complex &operator+=(complex &other) {
        real += other.real;
        imaginary += other.imaginary;
        return *this;
    }

    complex &operator-=(complex &other) {
        real -= other.real;
        imaginary -= other.imaginary;
        return *this;
    }

    complex &operator*=(const complex &other) {
        int new_real = real * other.real - imaginary * other.imaginary;
        int new_imag = real * other.imaginary + imaginary * other.real;
        real = new_real;
        imaginary = new_imag;
        return *this;
    }

    complex &operator/=(const complex &other) {
        int denominator = other.real * other.real + other.imaginary * other.imaginary;
        if (denominator == 0) throw std::invalid_argument("Can't divide by zero");
        int new_real = (real * other.real + imaginary * other.imaginary) / denominator;
        int new_imag = (imaginary * other.real - real * other.imaginary) / denominator;
        real = new_real;
        imaginary = new_imag;
        return *this;
    }

    bool operator==(const complex &other) const {
        return (real == other.real && imaginary == other.imaginary);
    }

    bool operator!=(const complex &other) const {
        return !(real == other.real && imaginary == other.imaginary);
    }

    friend std::ostream operator<<(std::ostream &os, complex c) {
        return os << c.real << c.imaginary;
    }

    friend std::istream operator>>(std::istream &iss, complex &c) {
        return iss >> c.real >> c.imaginary;
    }

    operator std::string() {
        std::ostringstream res;
        res << real << imaginary << 'i';
        return res.str();
    }
};

complex operator+(complex left, const complex &right) {
    return left += right;
}

complex operator-(complex left, const complex &right) {
    return left -= right;
}

complex operator*(complex left, const complex &right) {
    return left *= right;
}

complex operator/(complex left, const complex &right) {
    return left /= right;
}

#endif //COMPLEX_COMPLEX_H
