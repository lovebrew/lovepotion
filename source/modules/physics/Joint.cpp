#include "modules/physics/Joint.hpp"
#include "common/Object.hpp"

namespace love
{
    Type Joint::type("Joint", &Object::type);

    Joint::~Joint()
    {}
} // namespace love
