#include "ellipse.hpp"
#include "constants.hpp"
#include "vector.hpp"
#include <cmath>

Ellipse::Ellipse(const Point& focus1, const Point& focus2, double sum)
    : focus1_{focus1}, focus2_{focus2}, sum_{sum} {}

std::pair<Point, Point> Ellipse::Focuses() const
{
    return std::make_pair(focus1_, focus2_);
}

Point Ellipse::Center() const
{
    return Point((focus1_.x + focus2_.x) / 2, (focus1_.y + focus2_.y) / 2);
}

double Ellipse::Eccentricity() const
{
    return Distance(focus1_, focus2_) / sum_;
}

std::pair<Line, Line> Ellipse::Directrices() const
{
    Point center = Center();
    Vector to_focus(center, focus2_);
    double a = sum_ / 2;
    double c = Distance(focus1_, focus2_) / 2;
    Vector shift = to_focus * (a * a / (c * c));
    Vector turned(-to_focus.y, to_focus.x);
    Point first(center.x + shift.x, center.y + shift.y);
    Point second(center.x - shift.x, center.y - shift.y);
    Point first_other(first.x + turned.x, first.y + turned.y);
    Point second_other(second.x + turned.x, second.y + turned.y);
    return std::make_pair(Line(first, first_other), Line(second, second_other));
}

double Ellipse::Perimeter() const
{
    double a = sum_ / 2;
    return 4 * a * std::comp_ellint_2(Eccentricity());
}

double Ellipse::Area() const
{
    double a = sum_ / 2;
    double c = Distance(focus1_, focus2_) / 2;
    double b = std::sqrt(a * a - c * c);
    return kPi * a * b;
}

bool Ellipse::operator==(const Shape& other) const
{
    const Ellipse* ellipse = dynamic_cast<const Ellipse*>(&other);
    if (ellipse == nullptr){
        return false;
    }
    if (std::abs(sum_ - ellipse->sum_) > kEps){
        return false;
    }
    return (focus1_ == ellipse->focus1_ && focus2_ == ellipse->focus2_) ||
           (focus1_ == ellipse->focus2_ && focus2_ == ellipse->focus1_);
}

bool Ellipse::IsCongruentTo(const Shape& other) const
{
    const Ellipse* ellipse = dynamic_cast<const Ellipse*>(&other);
    if (ellipse == nullptr){
        return false;
    }
    return std::abs(sum_ - ellipse->sum_) <= kEps &&
           std::abs(Distance(focus1_, focus2_) - Distance(ellipse->focus1_, ellipse->focus2_)) <= kEps;
}

bool Ellipse::IsSimilarTo(const Shape& other) const
{
    const Ellipse* ellipse = dynamic_cast<const Ellipse*>(&other);
    if (ellipse == nullptr){
        return false;
    }
    return std::abs(Eccentricity() - ellipse->Eccentricity()) <= kEps;
}

bool Ellipse::ContainsPoint(const Point& point) const
{
    return Distance(point, focus1_) + Distance(point, focus2_) <= sum_ + kEps;
}

void Ellipse::Rotate(const Point& center, double angle)
{
    focus1_ = RotatePoint(focus1_, center, angle);
    focus2_ = RotatePoint(focus2_, center, angle);
}

void Ellipse::Reflect(const Point& center)
{
    focus1_ = ReflectPoint(focus1_, center);
    focus2_ = ReflectPoint(focus2_, center);
}

void Ellipse::Reflect(const Line& axis)
{
    focus1_ = ReflectPoint(focus1_, axis);
    focus2_ = ReflectPoint(focus2_, axis);
}

void Ellipse::Scale(const Point& center, double coefficient)
{
    focus1_ = ScalePoint(focus1_, center, coefficient);
    focus2_ = ScalePoint(focus2_, center, coefficient);
    sum_ = sum_ * std::abs(coefficient);
}
