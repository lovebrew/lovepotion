#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/DistanceJoint.hpp"

namespace love
{
    int open_distancejoint(lua_State* L);

    box2d::DistanceJoint* luax_checkdistancejoint(lua_State* L, int index);
} // namespace love

namespace Wrap_DistanceJoint
{
    int setLength(lua_State* L);

    int getLength(lua_State* L);

    int setStiffness(lua_State* L);

    int getStiffness(lua_State* L);

    int setDamping(lua_State* L);

    int getDamping(lua_State* L);
} // namespace Wrap_DistanceJoint
