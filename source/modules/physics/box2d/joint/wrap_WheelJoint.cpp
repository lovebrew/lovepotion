#include "modules/physics/box2d/joint/wrap_WheelJoint.hpp"

using namespace love;

int Wrap_WheelJoint::getJointTranslation(lua_State* L)
{
    auto* self = luax_checkwheeljoint(L, 1);
    lua_pushnumber(L, self->getJointTranslation());
    return 1;
}

int Wrap_WheelJoint::getJointSpeed(lua_State* L)
{
    auto* self = luax_checkwheeljoint(L, 1);
    lua_pushnumber(L, self->getJointSpeed());
    return 1;
}

int Wrap_WheelJoint::setMotorEnabled(lua_State* L)
{
    auto* self   = luax_checkwheeljoint(L, 1);
    bool enabled = luax_checkboolean(L, 2);
    self->setMotorEnabled(enabled);
    return 0;
}

int Wrap_WheelJoint::isMotorEnabled(lua_State* L)
{
    auto* self = luax_checkwheeljoint(L, 1);
    luax_pushboolean(L, self->isMotorEnabled());
    return 1;
}

int Wrap_WheelJoint::setMotorSpeed(lua_State* L)
{
    auto* self  = luax_checkwheeljoint(L, 1);
    float speed = (float)luaL_checknumber(L, 2);
    self->setMotorSpeed(speed);
    return 0;
}

int Wrap_WheelJoint::getMotorSpeed(lua_State* L)
{
    auto* self = luax_checkwheeljoint(L, 1);
    lua_pushnumber(L, self->getMotorSpeed());
    return 1;
}

int Wrap_WheelJoint::setMaxMotorTorque(lua_State* L)
{
    auto* self   = luax_checkwheeljoint(L, 1);
    float torque = (float)luaL_checknumber(L, 2);
    self->setMaxMotorTorque(torque);
    return 0;
}

int Wrap_WheelJoint::getMaxMotorTorque(lua_State* L)
{
    auto* self = luax_checkwheeljoint(L, 1);
    lua_pushnumber(L, self->getMaxMotorTorque());
    return 1;
}

int Wrap_WheelJoint::getMotorTorque(lua_State* L)
{
    auto* self      = luax_checkwheeljoint(L, 1);
    float deltaTime = (float)luaL_checknumber(L, 2);
    lua_pushnumber(L, self->getMotorTorque(deltaTime));
    return 1;
}

int Wrap_WheelJoint::setStiffness(lua_State* L)
{
    auto* self      = luax_checkwheeljoint(L, 1);
    float stiffness = (float)luaL_checknumber(L, 2);
    self->setStiffness(stiffness);
    return 0;
}

int Wrap_WheelJoint::getStiffness(lua_State* L)
{
    auto* self = luax_checkwheeljoint(L, 1);
    lua_pushnumber(L, self->getStiffness());
    return 1;
}

int Wrap_WheelJoint::setDamping(lua_State* L)
{
    auto* self    = luax_checkwheeljoint(L, 1);
    float damping = (float)luaL_checknumber(L, 2);
    self->setDamping(damping);
    return 0;
}

int Wrap_WheelJoint::getDamping(lua_State* L)
{
    auto* self = luax_checkwheeljoint(L, 1);
    lua_pushnumber(L, self->getDamping());
    return 1;
}

int Wrap_WheelJoint::getAxis(lua_State* L)
{
    auto* self = luax_checkwheeljoint(L, 1);
    lua_remove(L, 1);
    return self->getAxis(L);
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getJointTranslation", Wrap_WheelJoint::getJointTranslation },
    { "getJointSpeed",       Wrap_WheelJoint::getJointSpeed       },
    { "setMotorEnabled",     Wrap_WheelJoint::setMotorEnabled     },
    { "isMotorEnabled",      Wrap_WheelJoint::isMotorEnabled      },
    { "setMotorSpeed",       Wrap_WheelJoint::setMotorSpeed       },
    { "getMotorSpeed",       Wrap_WheelJoint::getMotorSpeed       },
    { "setMaxMotorTorque",   Wrap_WheelJoint::setMaxMotorTorque   },
    { "getMaxMotorTorque",   Wrap_WheelJoint::getMaxMotorTorque   },
    { "getMotorTorque",      Wrap_WheelJoint::getMotorTorque      },
    { "setStiffness",        Wrap_WheelJoint::setStiffness        },
    { "getStiffness",        Wrap_WheelJoint::getStiffness        },
    { "setDamping",          Wrap_WheelJoint::setDamping          },
    { "getDamping",          Wrap_WheelJoint::getDamping          },
    { "getAxis",             Wrap_WheelJoint::getAxis             }
};
// clang-format on

namespace love
{
    box2d::WheelJoint* luax_checkwheeljoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::WheelJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_wheeljoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::WheelJoint::type, functions);
    }
} // namespace love
