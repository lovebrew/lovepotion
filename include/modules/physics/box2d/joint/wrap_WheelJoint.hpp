#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/joint/WheelJoint.hpp"

namespace love
{
    int open_wheeljoint(lua_State* L);

    box2d::WheelJoint* luax_checkwheeljoint(lua_State* L, int index);
} // namespace love

namespace Wrap_WheelJoint
{
    int getJointTranslation(lua_State* L);

    int getJointSpeed(lua_State* L);

    int setMotorEnabled(lua_State* L);

    int isMotorEnabled(lua_State* L);

    int setMotorSpeed(lua_State* L);

    int getMotorSpeed(lua_State* L);

    int setMaxMotorTorque(lua_State* L);

    int getMaxMotorTorque(lua_State* L);

    int getMotorTorque(lua_State* L);

    int setStiffness(lua_State* L);

    int getStiffness(lua_State* L);

    int setDamping(lua_State* L);

    int getDamping(lua_State* L);

    int getAxis(lua_State* L);
} // namespace Wrap_WheelJoint
