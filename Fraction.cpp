#include <iostream>
#include <numeric>

class Fraction {
private:
    int numerator;
    int denominator;

    void simplify() {
        int common = std::gcd(numerator, denominator);
        numerator /= common;
        denominator /= common;
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }

public:
    Fraction(int num = 0, int den = 1) : numerator(num), denominator(den) {
        if (den == 0) {
            std::cerr << "Error: Division by zero!" << std::endl;
            denominator = 1;
        }
        simplify();
    }

    Fraction operator+(const Fraction& other) const {
        return Fraction(numerator * other.denominator + other.numerator * denominator,
                        denominator * other.denominator);
    }

    Fraction operator-(const Fraction& other) const {
        return Fraction(numerator * other.denominator - other.numerator * denominator,
                        denominator * other.denominator);
    }

    Fraction operator*(const Fraction& other) const {
        return Fraction(numerator * other.numerator,
                        denominator * other.denominator);
    }

    Fraction operator/(const Fraction& other) const {
        return Fraction(numerator * other.denominator,
                        denominator * other.numerator);
    }

    void print() const {
        std::cout << numerator << "/" << denominator << std::endl;
    }
};

int main() {
    Fraction f1(1, 2);
    Fraction f2(1, 3);

    Fraction resSum = f1 + f2;
    Fraction resSub = f1 - f2;
    Fraction resMul = f1 * f2;
    Fraction resDiv = f1 / f2;

    std::cout << "Sum: "; resSum.print();
    std::cout << "Sub: "; resSub.print();
    std::cout << "Mul: "; resMul.print();
    std::cout << "Div: "; resDiv.print();

    return 0;
}