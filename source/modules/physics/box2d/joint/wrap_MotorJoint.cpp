#include "modules/physics/box2d/joint/wrap_MotorJoint.hpp"

using namespace love;

int Wrap_MotorJoint::setLinearOffset(lua_State* L)
{
    auto* self = luax_checkmotorjoint(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    self->setLinearOffset(x, y);

    return 0;
}

int Wrap_MotorJoint::getLinearOffset(lua_State* L)
{
    auto* self = luax_checkmotorjoint(L, 1);
    return self->getLinearOffset(L);
}

int Wrap_MotorJoint::setAngularOffset(lua_State* L)
{
    auto* self          = luax_checkmotorjoint(L, 1);
    float angularOffset = (float)luaL_checknumber(L, 2);

    self->setAngularOffset(angularOffset);

    return 0;
}

int Wrap_MotorJoint::getAngularOffset(lua_State* L)
{
    auto* self = luax_checkmotorjoint(L, 1);
    lua_pushnumber(L, self->getAngularOffset());
    return 1;
}

int Wrap_MotorJoint::setMaxForce(lua_State* L)
{
    auto* self     = luax_checkmotorjoint(L, 1);
    float maxForce = (float)luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setMaxForce(maxForce); });

    return 0;
}

int Wrap_MotorJoint::getMaxForce(lua_State* L)
{
    auto* self = luax_checkmotorjoint(L, 1);
    lua_pushnumber(L, self->getMaxForce());
    return 1;
}

int Wrap_MotorJoint::setMaxTorque(lua_State* L)
{
    auto* self      = luax_checkmotorjoint(L, 1);
    float maxTorque = (float)luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setMaxTorque(maxTorque); });

    return 0;
}

int Wrap_MotorJoint::getMaxTorque(lua_State* L)
{
    auto* self = luax_checkmotorjoint(L, 1);
    lua_pushnumber(L, self->getMaxTorque());
    return 1;
}

int Wrap_MotorJoint::setCorrectionFactor(lua_State* L)
{
    auto* self             = luax_checkmotorjoint(L, 1);
    float correctionFactor = (float)luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setCorrectionFactor(correctionFactor); });

    return 0;
}

int Wrap_MotorJoint::getCorrectionFactor(lua_State* L)
{
    auto* self = luax_checkmotorjoint(L, 1);
    lua_pushnumber(L, self->getCorrectionFactor());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "setLinearOffset",     Wrap_MotorJoint::setLinearOffset     },
    { "getLinearOffset",     Wrap_MotorJoint::getLinearOffset     },
    { "setAngularOffset",    Wrap_MotorJoint::setAngularOffset    },
    { "getAngularOffset",    Wrap_MotorJoint::getAngularOffset    },
    { "setMaxForce",         Wrap_MotorJoint::setMaxForce         },
    { "getMaxForce",         Wrap_MotorJoint::getMaxForce         },
    { "setMaxTorque",        Wrap_MotorJoint::setMaxTorque        },
    { "getMaxTorque",        Wrap_MotorJoint::getMaxTorque        },
    { "setCorrectionFactor", Wrap_MotorJoint::setCorrectionFactor },
    { "getCorrectionFactor", Wrap_MotorJoint::getCorrectionFactor }
};
// clang-format on
//
namespace love
{
    box2d::MotorJoint* luax_checkmotorjoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::MotorJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_motorjoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::MotorJoint::type, functions);
    }
} // namespace love
