#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/PrismaticJoint.hpp"

namespace love
{
    int open_prismaticjoint(lua_State* L);

    box2d::PrismaticJoint* luax_checkprismaticjoint(lua_State* L, int index);
} // namespace love

namespace Wrap_PrismaticJoint
{
    int getJointTranslation(lua_State* L);
    int getJointSpeed(lua_State* L);
    int setMotorEnabled(lua_State* L);
    int isMotorEnabled(lua_State* L);
    int setMaxMotorForce(lua_State* L);
    int setMotorSpeed(lua_State* L);
    int getMotorSpeed(lua_State* L);
    int getMotorForce(lua_State* L);
    int getMaxMotorForce(lua_State* L);
    int setLimitsEnabled(lua_State* L);
    int areLimitsEnabled(lua_State* L);
    int setUpperLimit(lua_State* L);
    int setLowerLimit(lua_State* L);
    int setLimits(lua_State* L);
    int getLowerLimit(lua_State* L);
    int getUpperLimit(lua_State* L);
    int getLimits(lua_State* L);
    int getAxis(lua_State* L);
    int getReferenceAngle(lua_State* L);
} // namespace Wrap_PrismaticJoint
