#pragma once

#include "MotorJoint.hpp"
#include "common/luax.hpp"


namespace love
{
    int open_motorjoint(lua_State* L);

    box2d::MotorJoint* luax_checkmotorjoint(lua_State* L, int index);
} // namespace love

namespace Wrap_MotorJoint
{
    int setLinearOffset(lua_State* L);

    int getLinearOffset(lua_State* L);

    int setAngularOffset(lua_State* L);

    int getAngularOffset(lua_State* L);

    int setMaxForce(lua_State* L);

    int getMaxForce(lua_State* L);

    int setMaxTorque(lua_State* L);

    int getMaxTorque(lua_State* L);

    int setCorrectionFactor(lua_State* L);

    int getCorrectionFactor(lua_State* L);
} // namespace Wrap_MotorJoint
