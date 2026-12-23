#include "shape.hpp"

bool Shape::operator!=(const Shape& other) const
{
    return !(*this == other);
}
