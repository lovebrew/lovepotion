#include "modules/physics/box2d/joint/wrap_PrismaticJoint.hpp"

using namespace love;

int Wrap_PrismaticJoint::getJointTranslation(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_pushnumber(L, self->getJointTranslation());
    return 1;
}

int Wrap_PrismaticJoint::getJointSpeed(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_pushnumber(L, self->getJointSpeed());
    return 1;
}

int Wrap_PrismaticJoint::setMotorEnabled(lua_State* L)
{
    auto* self   = luax_checkprismaticjoint(L, 1);
    bool enabled = luax_checkboolean(L, 2);
    self->setMotorEnabled(enabled);
    return 0;
}

int Wrap_PrismaticJoint::isMotorEnabled(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    luax_pushboolean(L, self->isMotorEnabled());
    return 1;
}

int Wrap_PrismaticJoint::setMaxMotorForce(lua_State* L)
{
    auto* self  = luax_checkprismaticjoint(L, 1);
    float force = (float)luaL_checknumber(L, 2);
    self->setMaxMotorForce(force);
    return 0;
}

int Wrap_PrismaticJoint::setMotorSpeed(lua_State* L)
{
    auto* self  = luax_checkprismaticjoint(L, 1);
    float speed = (float)luaL_checknumber(L, 2);
    self->setMotorSpeed(speed);
    return 0;
}

int Wrap_PrismaticJoint::getMotorSpeed(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_pushnumber(L, self->getMotorSpeed());
    return 1;
}

int Wrap_PrismaticJoint::getMotorForce(lua_State* L)
{
    auto* self             = luax_checkprismaticjoint(L, 1);
    float inverseDeltaTime = (float)luaL_checknumber(L, 2);
    lua_pushnumber(L, self->getMotorForce(inverseDeltaTime));
    return 1;
}

int Wrap_PrismaticJoint::getMaxMotorForce(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_pushnumber(L, self->getMaxMotorForce());
    return 1;
}

int Wrap_PrismaticJoint::setLimitsEnabled(lua_State* L)
{
    auto* self   = luax_checkprismaticjoint(L, 1);
    bool enabled = luax_checkboolean(L, 2);
    self->setLimitsEnabled(enabled);
    return 0;
}

int Wrap_PrismaticJoint::areLimitsEnabled(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    luax_pushboolean(L, self->areLimitsEnabled());
    return 1;
}

int Wrap_PrismaticJoint::setUpperLimit(lua_State* L)
{
    auto* self  = luax_checkprismaticjoint(L, 1);
    float limit = (float)luaL_checknumber(L, 2);
    luax_catchexcept(L, [&]() { self->setUpperLimit(limit); });
    return 0;
}

int Wrap_PrismaticJoint::setLowerLimit(lua_State* L)
{
    auto* self  = luax_checkprismaticjoint(L, 1);
    float limit = (float)luaL_checknumber(L, 2);
    luax_catchexcept(L, [&]() { self->setLowerLimit(limit); });
    return 0;
}

int Wrap_PrismaticJoint::setLimits(lua_State* L)
{
    auto* self  = luax_checkprismaticjoint(L, 1);
    float lower = (float)luaL_checknumber(L, 2);
    float upper = (float)luaL_checknumber(L, 3);
    luax_catchexcept(L, [&]() { self->setLimits(lower, upper); });
    return 0;
}

int Wrap_PrismaticJoint::getLowerLimit(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_pushnumber(L, self->getLowerLimit());
    return 1;
}

int Wrap_PrismaticJoint::getUpperLimit(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_pushnumber(L, self->getUpperLimit());
    return 1;
}

int Wrap_PrismaticJoint::getLimits(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_remove(L, 1);
    return self->getLimits(L);
}

int Wrap_PrismaticJoint::getAxis(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_remove(L, 1);
    return self->getAxis(L);
}

int Wrap_PrismaticJoint::getReferenceAngle(lua_State* L)
{
    auto* self = luax_checkprismaticjoint(L, 1);
    lua_pushnumber(L, self->getReferenceAngle());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getJointTranslation", Wrap_PrismaticJoint::getJointTranslation },
    { "getJointSpeed",       Wrap_PrismaticJoint::getJointSpeed       },
    { "setMotorEnabled",     Wrap_PrismaticJoint::setMotorEnabled     },
    { "isMotorEnabled",      Wrap_PrismaticJoint::isMotorEnabled      },
    { "setMaxMotorForce",    Wrap_PrismaticJoint::setMaxMotorForce    },
    { "setMotorSpeed",       Wrap_PrismaticJoint::setMotorSpeed       },
    { "getMotorSpeed",       Wrap_PrismaticJoint::getMotorSpeed       },
    { "getMotorForce",       Wrap_PrismaticJoint::getMotorForce       },
    { "getMaxMotorForce",    Wrap_PrismaticJoint::getMaxMotorForce    },
    { "setLimitsEnabled",    Wrap_PrismaticJoint::setLimitsEnabled    },
    { "areLimitsEnabled",    Wrap_PrismaticJoint::areLimitsEnabled    },
    { "setUpperLimit",       Wrap_PrismaticJoint::setUpperLimit       },
    { "setLowerLimit",       Wrap_PrismaticJoint::setLowerLimit       },
    { "setLimits",           Wrap_PrismaticJoint::setLimits           },
    { "getLowerLimit",       Wrap_PrismaticJoint::getLowerLimit       },
    { "getUpperLimit",       Wrap_PrismaticJoint::getUpperLimit       },
    { "getLimits",           Wrap_PrismaticJoint::getLimits           },
    { "getAxis",             Wrap_PrismaticJoint::getAxis             },
    { "getReferenceAngle",   Wrap_PrismaticJoint::getReferenceAngle   }
};
// clang-format on

namespace love
{
    box2d::PrismaticJoint* luax_checkprismaticjoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::PrismaticJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");
        return joint;
    }

    int open_prismaticjoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::PrismaticJoint::type, functions);
    }
} // namespace love
