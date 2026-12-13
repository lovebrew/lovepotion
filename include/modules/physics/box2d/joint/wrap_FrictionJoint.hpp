#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/FrictionJoint.hpp"

namespace love
{
    int open_frictionjoint(lua_State* L);

    box2d::FrictionJoint* luax_checkfrictionjoint(lua_State* L, int index);
} // namespace love

namespace Wrap_FrictionJoint
{
    int setMaxForce(lua_State* L);

    int getMaxForce(lua_State* L);

    int setMaxTorque(lua_State* L);

    int getMaxTorque(lua_State* L);
} // namespace Wrap_FrictionJoint
