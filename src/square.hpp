#pragma once
#include "rectangle.hpp"
#include "circle.hpp"

class Square : public Rectangle
{
public:
    Square(const Point& first, const Point& second);

    Circle CircumscribedCircle() const;
    Circle InscribedCircle() const;
};
