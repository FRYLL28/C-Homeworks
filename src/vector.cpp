#include "vector.hpp"
#include <cmath>

Vector operator+(const Vector& lhs, const Vector& rhs)
{
    return Vector(lhs.x+rhs.x, lhs.y+rhs.y);
}
Vector operator-(const Vector& lhs, const Vector& rhs)
{
    return Vector(lhs.x-rhs.x, lhs.y-rhs.y);
}
Vector operator*(const Vector& lhs, double number)
{
    return Vector(lhs.x*number, lhs.y*number);
}
double Length(const Vector& vector)
{
    return std::sqrt(vector.x*vector.x + vector.y*vector.y);
}
double Dot(const Vector& lhs, const Vector& rhs)
{
    return (lhs.x*rhs.x + lhs.y*rhs.y);
}
double Cross(const Vector& lhs, const Vector& rhs)
{
    return (lhs.x*rhs.y - lhs.y*rhs.x);
}
