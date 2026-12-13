#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/PulleyJoint.hpp"

namespace love
{
    int open_pulleyjoint(lua_State* L);
}
