#include "triangle.hpp"
#include "vector.hpp"

Triangle::Triangle(const Point& first, const Point& second, const Point& third)
    : Polygon({first, second, third}) {}

Circle Triangle::CircumscribedCircle() const
{
    Point a = vertices_[0];
    Vector b(a, vertices_[1]);
    Vector c(a, vertices_[2]);
    double d = 2 * Cross(b, c);
    double b_squared = Dot(b, b);
    double c_squared = Dot(c, c);
    double x = (c.y * b_squared - b.y * c_squared) / d;
    double y = (b.x * c_squared - c.x * b_squared) / d;
    Point center(a.x + x, a.y + y);
    return Circle(center, Distance(center, a));
}

Circle Triangle::InscribedCircle() const
{
    Point a = vertices_[0];
    Point b = vertices_[1];
    Point c = vertices_[2];
    double side_a = Distance(b, c);
    double side_b = Distance(a, c);
    double side_c = Distance(a, b);
    double perimeter = side_a + side_b + side_c;
    double x = (side_a * a.x + side_b * b.x + side_c * c.x) / perimeter;
    double y = (side_a * a.y + side_b * b.y + side_c * c.y) / perimeter;
    return Circle(Point(x, y), 2 * Area() / perimeter);
}

Point Triangle::Centroid() const
{
    double x = (vertices_[0].x + vertices_[1].x + vertices_[2].x) / 3;
    double y = (vertices_[0].y + vertices_[1].y + vertices_[2].y) / 3;
    return Point(x, y);
}

Point Triangle::Orthocenter() const
{
    Point center = CircumscribedCircle().Center();
    double x = vertices_[0].x + vertices_[1].x + vertices_[2].x - 2 * center.x;
    double y = vertices_[0].y + vertices_[1].y + vertices_[2].y - 2 * center.y;
    return Point(x, y);
}

Line Triangle::EulerLine() const
{
    Point center = CircumscribedCircle().Center();
    Point centroid = Centroid();
    if (center == centroid){
        return Line(vertices_[0], center);
    }
    return Line(center, centroid);
}

Circle Triangle::NinePointsCircle() const
{
    Circle big = CircumscribedCircle();
    Point center = big.Center();
    Point orthocenter = Orthocenter();
    Point middle((center.x + orthocenter.x) / 2, (center.y + orthocenter.y) / 2);
    return Circle(middle, big.Radius() / 2);
}
