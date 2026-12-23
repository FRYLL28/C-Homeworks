#pragma once

struct Point
{
    double x;
    double y;
    Point(double px, double py): x{px}, y{py} {}
    Point(): x{0}, y{0} {}
    bool operator==(const Point&) const;
    bool operator!=(const Point&) const;
};

double Distance(const Point&, const Point&);
Point RotatePoint(const Point& point, const Point& center, double angle);
Point ReflectPoint(const Point& point, const Point& center);
Point ScalePoint(const Point& point, const Point& center, double coefficient);
