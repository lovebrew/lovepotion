#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/MouseJoint.hpp"

namespace love
{
    int open_mousejoint(lua_State* L);

    box2d::MouseJoint* luax_checkmousejoint(lua_State* L, int index);
} // namespace love

namespace Wrap_MouseJoint
{
    int setTarget(lua_State* L);

    int getTarget(lua_State* L);

    int setMaxForce(lua_State* L);

    int getMaxForce(lua_State* L);

    int setStiffness(lua_State* L);

    int getStiffness(lua_State* L);

    int setDamping(lua_State* L);

    int getDamping(lua_State* L);
} // namespace Wrap_MouseJoint
