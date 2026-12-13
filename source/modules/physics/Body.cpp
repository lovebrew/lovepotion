#include "modules/physics/Body.hpp"
#include "common/Object.hpp"

namespace love
{
    Type Body::type("Body", &Object::type);

    Body::~Body()
    {}
} // namespace love
