#pragma once
#include "point.hpp"

class Line
{
public:
    Line(const Point& p1, const Point& p2);
    Line(double k, double shift);
    Line(const Point& p, double k);

    bool operator==(const Line& other) const;
    bool operator!=(const Line& other) const;

    double A() const;
    double B() const;
    double C() const;

private:
    double a_;
    double b_;
    double c_;
};

double Distance(const Point& p, const Line& l);
double Distance(const Line& l, const Point& p);
Point ReflectPoint(const Point& point, const Line& axis);
