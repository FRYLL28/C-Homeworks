#include "line.hpp"
#include "constants.hpp"
#include <cmath>

Line::Line(const Point& p1, const Point& p2)
    : a_(p1.y - p2.y), b_(p2.x - p1.x), c_(p1.x * p2.y - p2.x * p1.y) {}

Line::Line(double k, double shift)
    : a_(k), b_(-1), c_(shift) {}

Line::Line(const Point& p, double k)
    : a_(k), b_(-1), c_(p.y - k * p.x) {}

double Line::A() const
{
    return a_;
}
double Line::B() const
{
    return b_;
}
double Line::C() const
{
    return c_;
}

bool Line::operator==(const Line& other) const
{
    return std::abs(a_ * other.b_ - other.a_ * b_) < kEps &&
           std::abs(a_ * other.c_ - other.a_ * c_) < kEps &&
           std::abs(b_ * other.c_ - other.b_ * c_) < kEps;
}
bool Line::operator!=(const Line& other) const
{
    return !(*this == other);
}

double Distance(const Point& p, const Line& l)
{
    return std::abs(l.A() * p.x + l.B() * p.y + l.C()) / std::sqrt(l.A() * l.A() + l.B() * l.B());
}
double Distance(const Line& l, const Point& p)
{
    return Distance(p, l);
}

Point ReflectPoint(const Point& point, const Line& axis)
{
    double t = (axis.A() * point.x + axis.B() * point.y + axis.C()) / (axis.A() * axis.A() + axis.B() * axis.B());
    return Point(point.x - 2 * axis.A() * t, point.y - 2 * axis.B() * t);
}
