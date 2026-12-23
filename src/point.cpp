#include "point.hpp"
#include "constants.hpp"
#include <cmath>

bool Point::operator==(const Point& other) const
{
    return std::abs(x - other.x) < kEps && std::abs(y - other.y) < kEps;
}
bool Point::operator!=(const Point& other) const
{
    return !(*this == other);
}
double Distance(const Point& lhs, const Point& rhs)
{
    return std::sqrt((lhs.x - rhs.x) * (lhs.x - rhs.x) + (lhs.y - rhs.y) * (lhs.y - rhs.y));
}
Point RotatePoint(const Point& point, const Point& center, double angle)
{
    double radians = angle * kPi / 180;
    double dx = point.x - center.x;
    double dy = point.y - center.y;
    double new_x = center.x + dx * std::cos(radians) - dy * std::sin(radians);
    double new_y = center.y + dx * std::sin(radians) + dy * std::cos(radians);
    return Point(new_x, new_y);
}
Point ReflectPoint(const Point& point, const Point& center)
{
    return Point(2 * center.x - point.x, 2 * center.y - point.y);
}
Point ScalePoint(const Point& point, const Point& center, double coefficient)
{
    return Point(center.x + (point.x - center.x) * coefficient,
                 center.y + (point.y - center.y) * coefficient);
}
