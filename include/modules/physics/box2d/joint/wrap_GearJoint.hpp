#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/GearJoint.hpp"
#include "modules/physics/box2d/wrap_Joint.hpp"

namespace love
{
    int open_gearjoint(lua_State* L);

    box2d::GearJoint* luax_checkgearjoint(lua_State* L, int index);
} // namespace love

namespace Wrap_GearJoint
{
    int setRatio(lua_State* L);

    int getRatio(lua_State* L);

    int getJoints(lua_State* L);
} // namespace Wrap_GearJoint
