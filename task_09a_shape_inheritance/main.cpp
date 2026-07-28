#include <cmath>
#include <iostream>
#include <string>

const double PI = 3.14159;

class Shape
{
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual ~Shape()
    {
    }
};

class Circle : public Shape
{
protected:
    double radius;

public:
    Circle(double radiusValue)
    {
        radius = radiusValue;
    }

    double area() const override
    {
        return PI * radius * radius;
    }

    double perimeter() const override
    {
        return 2 * PI * radius;
    }
};

class Semicircle : public Circle
{
public:
    Semicircle(double radiusValue) : Circle(radiusValue)
    {
    }

    double area() const override
    {
        return Circle::area() / 2;
    }

    double perimeter() const override
    {
        return PI * radius + 2 * radius;
    }
};

class Rectangle : public Shape
{
protected:
    double length;
    double width;

public:
    Rectangle(double lengthValue, double widthValue)
    {
        length = lengthValue;
        width = widthValue;
    }

    double area() const override
    {
        return length * width;
    }

    double perimeter() const override
    {
        return 2 * (length + width);
    }
};

class Square : public Rectangle
{
public:
    Square(double side) : Rectangle(side, side)
    {
    }
};

class Triangle : public Shape
{
protected:
    double base;
    double height;
    double sideA;
    double sideB;
    double sideC;

public:
    Triangle(double baseValue, double heightValue,
             double firstSide, double secondSide, double thirdSide)
    {
        base = baseValue;
        height = heightValue;
        sideA = firstSide;
        sideB = secondSide;
        sideC = thirdSide;
    }

    double area() const override
    {
        return 0.5 * base * height;
    }

    double perimeter() const override
    {
        return sideA + sideB + sideC;
    }
};

class EquilateralTriangle : public Triangle
{
public:
    EquilateralTriangle(double side)
        : Triangle(side, std::sqrt(3.0) * side / 2,
                   side, side, side)
    {
    }

    double area() const override
    {
        return std::sqrt(3.0) * sideA * sideA / 4;
    }
};

class IsoscelesTriangle : public Triangle
{
public:
    IsoscelesTriangle(double equalSide, double baseValue)
        : Triangle(baseValue,
                   std::sqrt(equalSide * equalSide -
                             baseValue * baseValue / 4),
                   equalSide, equalSide, baseValue)
    {
    }
};

int main()
{
    Circle circle(5);
    Semicircle semicircle(5);
    Rectangle rectangle(8, 4);
    Square square(6);
    Triangle triangle(6, 4, 5, 5, 6);
    EquilateralTriangle equilateral(5);
    IsoscelesTriangle isosceles(5, 6);

    Shape *shapes[] = {
        &circle,
        &semicircle,
        &rectangle,
        &square,
        &triangle,
        &equilateral,
        &isosceles};

    std::string labels[] = {
        "Circle",
        "Semicircle",
        "Rectangle",
        "Square",
        "Triangle",
        "Equilateral triangle",
        "Isosceles triangle"};

    for (int index = 0; index < 7; index++)
    {
        std::cout << labels[index] << '\n';
        std::cout << "Area: " << shapes[index]->area() << '\n';
        std::cout << "Perimeter: " << shapes[index]->perimeter() << "\n\n";
    }

    return 0;
}
