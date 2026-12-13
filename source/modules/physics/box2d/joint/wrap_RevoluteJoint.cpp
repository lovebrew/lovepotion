#include "modules/physics/box2d/joint/wrap_RevoluteJoint.hpp"

using namespace love;

int Wrap_RevoluteJoint::getJointAngle(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    lua_pushnumber(L, self->getJointAngle());
    return 1;
}

int Wrap_RevoluteJoint::getJointSpeed(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    lua_pushnumber(L, self->getJointSpeed());
    return 1;
}

int Wrap_RevoluteJoint::setMotorEnabled(lua_State* L)
{
    auto* self   = luax_checkrevolutejoint(L, 1);
    bool enabled = luax_checkboolean(L, 2);

    self->setMotorEnabled(enabled);

    return 0;
}

int Wrap_RevoluteJoint::isMotorEnabled(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    luax_pushboolean(L, self->isMotorEnabled());
    return 1;
}

int Wrap_RevoluteJoint::setMaxMotorTorque(lua_State* L)
{
    auto* self   = luax_checkrevolutejoint(L, 1);
    float torque = (float)luaL_checknumber(L, 2);

    self->setMaxMotorTorque(torque);

    return 0;
}

int Wrap_RevoluteJoint::setMotorSpeed(lua_State* L)
{
    auto* self  = luax_checkrevolutejoint(L, 1);
    float speed = (float)luaL_checknumber(L, 2);

    self->setMotorSpeed(speed);

    return 0;
}

int Wrap_RevoluteJoint::getMotorSpeed(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    lua_pushnumber(L, self->getMotorSpeed());
    return 1;
}

int Wrap_RevoluteJoint::getMotorTorque(lua_State* L)
{
    auto* self      = luax_checkrevolutejoint(L, 1);
    float deltaTime = (float)luaL_checknumber(L, 2);
    lua_pushnumber(L, self->getMotorTorque(deltaTime));
    return 1;
}

int Wrap_RevoluteJoint::getMaxMotorTorque(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    lua_pushnumber(L, self->getMaxMotorTorque());
    return 1;
}

int Wrap_RevoluteJoint::setLimitsEnabled(lua_State* L)
{
    auto* self   = luax_checkrevolutejoint(L, 1);
    bool enabled = luax_checkboolean(L, 2);

    self->setLimitsEnabled(enabled);

    return 0;
}

int Wrap_RevoluteJoint::areLimitsEnabled(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    luax_pushboolean(L, self->areLimitsEnabled());
    return 1;
}

int Wrap_RevoluteJoint::setUpperLimit(lua_State* L)
{
    auto* self  = luax_checkrevolutejoint(L, 1);
    float limit = (float)luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setUpperLimit(limit); });

    return 0;
}

int Wrap_RevoluteJoint::setLowerLimit(lua_State* L)
{
    auto* self  = luax_checkrevolutejoint(L, 1);
    float limit = (float)luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setLowerLimit(limit); });

    return 0;
}

int Wrap_RevoluteJoint::setLimits(lua_State* L)
{
    auto* self  = luax_checkrevolutejoint(L, 1);
    float lower = (float)luaL_checknumber(L, 2);
    float upper = (float)luaL_checknumber(L, 3);

    luax_catchexcept(L, [&]() { self->setLimits(lower, upper); });

    return 0;
}

int Wrap_RevoluteJoint::getLowerLimit(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    lua_pushnumber(L, self->getLowerLimit());
    return 1;
}

int Wrap_RevoluteJoint::getUpperLimit(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    lua_pushnumber(L, self->getUpperLimit());
    return 1;
}

int Wrap_RevoluteJoint::getLimits(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    lua_remove(L, 1);
    return self->getLimits(L);
}

int Wrap_RevoluteJoint::getReferenceAngle(lua_State* L)
{
    auto* self = luax_checkrevolutejoint(L, 1);
    lua_pushnumber(L, self->getReferenceAngle());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getJointAngle",     Wrap_RevoluteJoint::getJointAngle     },
    { "getJointSpeed",     Wrap_RevoluteJoint::getJointSpeed     },
    { "setMotorEnabled",   Wrap_RevoluteJoint::setMotorEnabled   },
    { "isMotorEnabled",    Wrap_RevoluteJoint::isMotorEnabled    },
    { "setMaxMotorTorque", Wrap_RevoluteJoint::setMaxMotorTorque },
    { "setMotorSpeed",     Wrap_RevoluteJoint::setMotorSpeed     },
    { "getMotorSpeed",     Wrap_RevoluteJoint::getMotorSpeed     },
    { "getMotorTorque",    Wrap_RevoluteJoint::getMotorTorque    },
    { "getMaxMotorTorque", Wrap_RevoluteJoint::getMaxMotorTorque },
    { "setLimitsEnabled",  Wrap_RevoluteJoint::setLimitsEnabled  },
    { "areLimitsEnabled",  Wrap_RevoluteJoint::areLimitsEnabled  },
    { "setUpperLimit",     Wrap_RevoluteJoint::setUpperLimit     },
    { "setLowerLimit",     Wrap_RevoluteJoint::setLowerLimit     },
    { "setLimits",         Wrap_RevoluteJoint::setLimits         },
    { "getLowerLimit",     Wrap_RevoluteJoint::getLowerLimit     },
    { "getUpperLimit",     Wrap_RevoluteJoint::getUpperLimit     },
    { "getLimits",         Wrap_RevoluteJoint::getLimits         },
    { "getReferenceAngle", Wrap_RevoluteJoint::getReferenceAngle }
};
// clang-format on

namespace love
{
    box2d::RevoluteJoint* luax_checkrevolutejoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::RevoluteJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_revolutejoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::RevoluteJoint::type, functions);
    }
} // namespace love
