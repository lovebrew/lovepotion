#include "modules/physics/Shape.hpp"
#include "common/Object.hpp"

namespace love
{
    Type Shape::type("Shape", &Object::type);

    Shape::~Shape()
    {}
} // namespace love
