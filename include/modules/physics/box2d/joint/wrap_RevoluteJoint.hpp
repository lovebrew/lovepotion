#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/RevoluteJoint.hpp"

namespace love
{
    int open_revolutejoint(lua_State* L);

    box2d::RevoluteJoint* luax_checkrevolutejoint(lua_State* L, int index);
} // namespace love

namespace Wrap_RevoluteJoint
{
    int getJointAngle(lua_State* L);

    int getJointSpeed(lua_State* L);

    int setMotorEnabled(lua_State* L);

    int isMotorEnabled(lua_State* L);

    int setMaxMotorTorque(lua_State* L);

    int setMotorSpeed(lua_State* L);

    int getMotorSpeed(lua_State* L);

    int getMotorTorque(lua_State* L);

    int getMaxMotorTorque(lua_State* L);

    int setLimitsEnabled(lua_State* L);

    int areLimitsEnabled(lua_State* L);

    int setUpperLimit(lua_State* L);

    int setLowerLimit(lua_State* L);

    int setLimits(lua_State* L);

    int getLowerLimit(lua_State* L);

    int getUpperLimit(lua_State* L);

    int getLimits(lua_State* L);

    int getReferenceAngle(lua_State* L);
} // namespace Wrap_RevoluteJoint
