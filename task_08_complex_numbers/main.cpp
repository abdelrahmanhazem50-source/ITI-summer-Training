#include <cmath>
#include <iostream>

class Complex
{
private:
    double real;
    double imaginary;

public:
    Complex()
    {
        real = 0;
        imaginary = 0;
    }

    Complex(double realValue, double imaginaryValue)
    {
        real = realValue;
        imaginary = imaginaryValue;
    }

    Complex(const Complex &other)
    {
        real = other.real;
        imaginary = other.imaginary;
    }

    Complex &operator=(const Complex &other)
    {
        if (this != &other)
        {
            real = other.real;
            imaginary = other.imaginary;
        }

        return *this;
    }

    ~Complex()
    {
        // No manual cleanup is needed because the class stores normal values.
    }

    double getReal() const
    {
        return real;
    }

    double getImaginary() const
    {
        return imaginary;
    }

    void setReal(double value)
    {
        real = value;
    }

    void setImaginary(double value)
    {
        imaginary = value;
    }

    double magnitude() const
    {
        return std::sqrt(real * real + imaginary * imaginary);
    }

    Complex add(const Complex &other) const
    {
        return Complex(real + other.real, imaginary + other.imaginary);
    }

    Complex subtract(const Complex &other) const
    {
        return Complex(real - other.real, imaginary - other.imaginary);
    }

    Complex operator+(const Complex &other) const
    {
        return add(other);
    }

    Complex operator-(const Complex &other) const
    {
        return subtract(other);
    }

    Complex operator*(const Complex &other) const
    {
        double resultReal =
            real * other.real - imaginary * other.imaginary;
        double resultImaginary =
            real * other.imaginary + imaginary * other.real;

        return Complex(resultReal, resultImaginary);
    }

    Complex operator/(const Complex &other) const
    {
        double denominator =
            other.real * other.real + other.imaginary * other.imaginary;

        if (denominator == 0)
        {
            return Complex();
        }

        double resultReal =
            (real * other.real + imaginary * other.imaginary) / denominator;
        double resultImaginary =
            (imaginary * other.real - real * other.imaginary) / denominator;

        return Complex(resultReal, resultImaginary);
    }

    Complex &operator+=(const Complex &other)
    {
        real += other.real;
        imaginary += other.imaginary;
        return *this;
    }

    Complex &operator-=(const Complex &other)
    {
        real -= other.real;
        imaginary -= other.imaginary;
        return *this;
    }

    Complex &operator++()
    {
        real++;
        imaginary++;
        return *this;
    }

    Complex operator++(int)
    {
        Complex oldValue(*this);
        real++;
        imaginary++;
        return oldValue;
    }

    Complex &operator--()
    {
        real--;
        imaginary--;
        return *this;
    }

    Complex operator--(int)
    {
        Complex oldValue(*this);
        real--;
        imaginary--;
        return oldValue;
    }

    bool operator==(const Complex &other) const
    {
        return real == other.real && imaginary == other.imaginary;
    }

    bool operator!=(const Complex &other) const
    {
        return !(*this == other);
    }

    bool operator<(const Complex &other) const
    {
        return magnitude() < other.magnitude();
    }

    bool operator>(const Complex &other) const
    {
        return magnitude() > other.magnitude();
    }

    explicit operator double() const
    {
        return magnitude();
    }

    void operator()() const
    {
        std::cout << *this << '\n';
    }

    friend std::ostream &operator<<(std::ostream &output,
                                    const Complex &number)
    {
        if (number.real == 0 && number.imaginary == 0)
        {
            output << 0;
            return output;
        }

        if (number.real != 0)
        {
            output << number.real;
        }

        if (number.imaginary > 0)
        {
            if (number.real != 0)
            {
                output << " + ";
            }
            output << number.imaginary << 'i';
        }
        else if (number.imaginary < 0)
        {
            if (number.real != 0)
            {
                output << " - ";
            }
            else
            {
                output << '-';
            }
            output << -number.imaginary << 'i';
        }

        return output;
    }

    friend std::istream &operator>>(std::istream &input, Complex &number)
    {
        std::cout << "Enter real part: ";
        input >> number.real;
        std::cout << "Enter imaginary part: ";
        input >> number.imaginary;
        return input;
    }
};

int main()
{
    Complex first;
    Complex second;

    std::cout << "Enter the first complex number.\n";
    std::cin >> first;
    std::cout << "Enter the second complex number.\n";
    std::cin >> second;

    std::cout << "\nFirst number: " << first << '\n';
    std::cout << "Second number: " << second << '\n';
    std::cout << "Addition: " << first + second << '\n';
    std::cout << "Subtraction: " << first - second << '\n';
    std::cout << "Multiplication: " << first * second << '\n';

    if (second.getReal() == 0 && second.getImaginary() == 0)
    {
        std::cout << "Division: undefined because the divisor is zero.\n";
    }
    else
    {
        std::cout << "Division: " << first / second << '\n';
    }

    Complex changed = first;
    changed += second;
    std::cout << "After += : " << changed << '\n';
    changed -= second;
    std::cout << "After -= : " << changed << '\n';

    Complex oldValue = changed++;
    std::cout << "Postfix ++ returned: " << oldValue << '\n';
    std::cout << "Value after postfix ++: " << changed << '\n';
    std::cout << "Value after prefix --: " << --changed << '\n';

    std::cout << "Equal? " << (first == second ? "Yes" : "No") << '\n';
    std::cout << "First has greater magnitude? "
              << (first > second ? "Yes" : "No") << '\n';
    std::cout << "First magnitude: "
              << static_cast<double>(first) << '\n';

    std::cout << "Function-call operator output: ";
    first();

    return 0;
}
