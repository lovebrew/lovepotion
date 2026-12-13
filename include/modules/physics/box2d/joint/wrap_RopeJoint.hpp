#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/RopeJoint.hpp"

namespace love
{
    int open_ropejoint(lua_State* L);

    box2d::RopeJoint* luax_checkropejoint(lua_State* L, int index);
} // namespace love

namespace Wrap_RopeJoint
{
    int getMaxLength(lua_State* L);

    int setMaxLength(lua_State* L);
} // namespace Wrap_RopeJoint
