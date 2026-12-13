#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/WeldJoint.hpp"

namespace love
{
    int open_weldjoint(lua_State* L);

    box2d::WeldJoint* luax_checkweldjoint(lua_State* L, int index);
} // namespace love

namespace Wrap_WeldJoint
{
    int setStiffness(lua_State* L);

    int getStiffness(lua_State* L);

    int setDamping(lua_State* L);

    int getDamping(lua_State* L);

    int getReferenceAngle(lua_State* L);
} // namespace Wrap_WeldJoint
