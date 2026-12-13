#include "modules/physics/box2d/joint/wrap_FrictionJoint.hpp"

using namespace love;

int Wrap_FrictionJoint::setMaxForce(lua_State* L)
{
    auto* self     = luax_checkfrictionjoint(L, 1);
    float maxForce = (float)luaL_checknumber(L, 2);
    luax_catchexcept(L, [&]() { self->setMaxForce(maxForce); });
    return 0;
}

int Wrap_FrictionJoint::getMaxForce(lua_State* L)
{
    auto* self = luax_checkfrictionjoint(L, 1);
    lua_pushnumber(L, self->getMaxForce());
    return 1;
}

int Wrap_FrictionJoint::setMaxTorque(lua_State* L)
{
    auto* self      = luax_checkfrictionjoint(L, 1);
    float maxTorque = (float)luaL_checknumber(L, 2);
    luax_catchexcept(L, [&]() { self->setMaxTorque(maxTorque); });
    return 0;
}

int Wrap_FrictionJoint::getMaxTorque(lua_State* L)
{
    auto* self = luax_checkfrictionjoint(L, 1);
    lua_pushnumber(L, self->getMaxTorque());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "setMaxForce",  Wrap_FrictionJoint::setMaxForce  },
    { "getMaxForce",  Wrap_FrictionJoint::getMaxForce  },
    { "setMaxTorque", Wrap_FrictionJoint::setMaxTorque },
    { "getMaxTorque", Wrap_FrictionJoint::getMaxTorque }
};
// clang-format on

namespace love
{
    box2d::FrictionJoint* luax_checkfrictionjoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::FrictionJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");
        return joint;
    }

    int open_frictionjoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::FrictionJoint::type, functions);
    }
} // namespace love
