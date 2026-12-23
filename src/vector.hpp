#pragma once
#include "point.hpp"

struct Vector
{
    double x;
    double y;
    Vector(double px, double py): x{px}, y{py} {}
    Vector(): x{0}, y{0} {}
    Vector(const Point& from, const Point& to): x{to.x-from.x}, y{to.y-from.y} {}
};

Vector operator+(const Vector&, const Vector&);
Vector operator-(const Vector&, const Vector&);
Vector operator*(const Vector&, double);
double Length(const Vector&);
double Dot(const Vector&, const Vector&);
double Cross(const Vector&, const Vector&);
