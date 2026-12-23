#pragma once
#include "shape.hpp"
#include <utility>

class Ellipse : public Shape
{
public:
    Ellipse(const Point& focus1, const Point& focus2, double sum);

    std::pair<Point, Point> Focuses() const;
    std::pair<Line, Line> Directrices() const;
    double Eccentricity() const;
    Point Center() const;

    double Perimeter() const override;
    double Area() const override;
    bool operator==(const Shape& other) const override;
    bool IsCongruentTo(const Shape& other) const override;
    bool IsSimilarTo(const Shape& other) const override;
    bool ContainsPoint(const Point& point) const override;

    void Rotate(const Point& center, double angle) override;
    void Reflect(const Point& center) override;
    void Reflect(const Line& axis) override;
    void Scale(const Point& center, double coefficient) override;

protected:
    Point focus1_;
    Point focus2_;
    double sum_;
};
