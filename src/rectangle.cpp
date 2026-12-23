#include "rectangle.hpp"
#include "vector.hpp"

Rectangle::Rectangle(const Point& first, const Point& second, double ratio)
    : Polygon({first, first, second, second})
{
    if (ratio > 0 && ratio < 1){
        ratio = 1 / ratio;
    }
    Vector diagonal(first, second);
    Vector turned(-diagonal.y, diagonal.x);
    double k = 1 + ratio * ratio;
    double left_x = first.x + diagonal.x / k + turned.x * ratio / k;
    double left_y = first.y + diagonal.y / k + turned.y * ratio / k;
    vertices_[1] = Point(left_x, left_y);
    vertices_[3] = Point(first.x + second.x - left_x, first.y + second.y - left_y);
}

Point Rectangle::Center() const
{
    return Point((vertices_[0].x + vertices_[2].x) / 2, (vertices_[0].y + vertices_[2].y) / 2);
}

std::pair<Line, Line> Rectangle::Diagonals() const
{
    return std::make_pair(Line(vertices_[0], vertices_[2]), Line(vertices_[1], vertices_[3]));
}
