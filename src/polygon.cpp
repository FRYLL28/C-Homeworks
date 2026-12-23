#include "polygon.hpp"
#include "constants.hpp"
#include "vector.hpp"
#include <cmath>

Polygon::Polygon(const std::vector<Point>& vertices): vertices_{vertices} {}

Polygon::Polygon(std::initializer_list<Point> vertices): vertices_{vertices} {}

size_t Polygon::VerticesCount() const
{
    return vertices_.size();
}

const std::vector<Point>& Polygon::GetVertices() const
{
    return vertices_;
}

bool Polygon::IsConvex() const
{
    size_t n = vertices_.size();
    bool has_left = false;
    bool has_right = false;
    for (size_t i = 0; i < n; i++){
        Vector first(vertices_[i], vertices_[(i + 1) % n]);
        Vector second(vertices_[(i + 1) % n], vertices_[(i + 2) % n]);
        double turn = Cross(first, second);
        if (turn > 0){
            has_left = true;
        }
        if (turn < 0){
            has_right = true;
        }
    }
    return !(has_left && has_right);
}

double Polygon::Perimeter() const
{
    size_t n = vertices_.size();
    double result = 0;
    for (size_t i = 0; i < n; i++){
        result += Distance(vertices_[i], vertices_[(i + 1) % n]);
    }
    return result;
}

double Polygon::Area() const
{
    size_t n = vertices_.size();
    double sum = 0;
    for (size_t i = 0; i < n; i++){
        Point a = vertices_[i];
        Point b = vertices_[(i + 1) % n];
        sum += a.x * b.y - b.x * a.y;
    }
    return std::abs(sum) / 2;
}

bool Polygon::operator==(const Shape& other) const
{
    const Polygon* polygon = dynamic_cast<const Polygon*>(&other);
    if (polygon == nullptr){
        return false;
    }
    size_t n = vertices_.size();
    if (polygon->vertices_.size() != n){
        return false;
    }
    for (size_t shift = 0; shift < n; shift++){
        bool same_direction = true;
        bool opposite_direction = true;
        for (size_t i = 0; i < n; i++){
            if (vertices_[i] != polygon->vertices_[(shift + i) % n]){
                same_direction = false;
            }
            if (vertices_[i] != polygon->vertices_[(shift + n - i) % n]){
                opposite_direction = false;
            }
        }
        if (same_direction || opposite_direction){
            return true;
        }
    }
    return false;
}

bool Polygon::Matches(const Polygon& other, double k, size_t shift, bool reversed) const
{
    size_t n = vertices_.size();
    for (size_t i = 0; i < n; i++){
        for (size_t j = i + 1; j < n; j++){
            size_t a = (shift + i) % n;
            size_t b = (shift + j) % n;
            if (reversed){
                a = (shift + n - i) % n;
                b = (shift + n - j) % n;
            }
            double mine = Distance(vertices_[i], vertices_[j]) * k;
            double theirs = Distance(other.vertices_[a], other.vertices_[b]);
            if (std::abs(mine - theirs) > kEps){
                return false;
            }
        }
    }
    return true;
}

bool Polygon::IsRelated(const Polygon& other, double k) const
{
    if (vertices_.size() != other.vertices_.size()){
        return false;
    }
    for (size_t shift = 0; shift < vertices_.size(); shift++){
        if (Matches(other, k, shift, false) || Matches(other, k, shift, true)){
            return true;
        }
    }
    return false;
}

bool Polygon::IsCongruentTo(const Shape& other) const
{
    const Polygon* polygon = dynamic_cast<const Polygon*>(&other);
    if (polygon == nullptr){
        return false;
    }
    return IsRelated(*polygon, 1);
}

bool Polygon::IsSimilarTo(const Shape& other) const
{
    const Polygon* polygon = dynamic_cast<const Polygon*>(&other);
    if (polygon == nullptr){
        return false;
    }
    return IsRelated(*polygon, polygon->Perimeter() / Perimeter());
}

bool Polygon::ContainsPoint(const Point& point) const
{
    size_t n = vertices_.size();
    bool inside = false;
    for (size_t i = 0; i < n; i++){
        Point a = vertices_[i];
        Point b = vertices_[(i + 1) % n];
        Vector side(a, b);
        Vector to_a(point, a);
        Vector to_b(point, b);
        bool on_line = std::abs(Cross(side, to_a)) <= kEps * Length(side);
        bool between = Dot(to_a, to_b) <= kEps;
        if (on_line && between){
            return true;
        }
        if ((a.y > point.y) != (b.y > point.y)){
            double cross_x = a.x + (point.y - a.y) * (b.x - a.x) / (b.y - a.y);
            if (point.x < cross_x){
                inside = !inside;
            }
        }
    }
    return inside;
}

void Polygon::Rotate(const Point& center, double angle)
{
    for (size_t i = 0; i < vertices_.size(); i++){
        vertices_[i] = RotatePoint(vertices_[i], center, angle);
    }
}

void Polygon::Reflect(const Point& center)
{
    for (size_t i = 0; i < vertices_.size(); i++){
        vertices_[i] = ReflectPoint(vertices_[i], center);
    }
}

void Polygon::Reflect(const Line& axis)
{
    for (size_t i = 0; i < vertices_.size(); i++){
        vertices_[i] = ReflectPoint(vertices_[i], axis);
    }
}

void Polygon::Scale(const Point& center, double coefficient)
{
    for (size_t i = 0; i < vertices_.size(); i++){
        vertices_[i] = ScalePoint(vertices_[i], center, coefficient);
    }
}
