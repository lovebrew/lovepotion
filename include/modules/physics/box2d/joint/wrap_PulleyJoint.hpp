#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/PulleyJoint.hpp"

namespace love
{
    box2d::PulleyJoint* luax_checkpulleyjoint(lua_State* L, int index);

    int open_pulleyjoint(lua_State* L);
} // namespace love

namespace Wrap_PulleyJoint
{
    int getGroundAnchors(lua_State* L);

    int getLengthA(lua_State* L);

    int getLengthB(lua_State* L);

    int getRatio(lua_State* L);
} // namespace Wrap_PulleyJoint
