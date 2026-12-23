#pragma once
#include "polygon.hpp"
#include <utility>

class Rectangle : public Polygon
{
public:
    Rectangle(const Point& first, const Point& second, double ratio);

    Point Center() const;
    std::pair<Line, Line> Diagonals() const;
};
