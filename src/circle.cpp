#include "circle.hpp"

Circle::Circle(const Point& center, double radius)
    : Ellipse(center, center, 2 * radius) {}

double Circle::Radius() const
{
    return sum_ / 2;
}
