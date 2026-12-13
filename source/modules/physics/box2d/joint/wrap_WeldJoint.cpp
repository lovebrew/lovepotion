#include "modules/physics/box2d/joint/wrap_WeldJoint.hpp"

using namespace love;

int Wrap_WeldJoint::setStiffness(lua_State* L)
{
    auto* self      = luax_checkweldjoint(L, 1);
    float stiffness = (float)luaL_checknumber(L, 2);
    self->setStiffness(stiffness);
    return 0;
}

int Wrap_WeldJoint::getStiffness(lua_State* L)
{
    auto* self = luax_checkweldjoint(L, 1);
    lua_pushnumber(L, self->getStiffness());
    return 1;
}

int Wrap_WeldJoint::setDamping(lua_State* L)
{
    auto* self    = luax_checkweldjoint(L, 1);
    float damping = (float)luaL_checknumber(L, 2);
    self->setDamping(damping);
    return 0;
}

int Wrap_WeldJoint::getDamping(lua_State* L)
{
    auto* self = luax_checkweldjoint(L, 1);
    lua_pushnumber(L, self->getDamping());
    return 1;
}

int Wrap_WeldJoint::getReferenceAngle(lua_State* L)
{
    auto* self = luax_checkweldjoint(L, 1);
    lua_pushnumber(L, self->getReferenceAngle());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "setStiffness",      Wrap_WeldJoint::setStiffness     },
    { "getStiffness",      Wrap_WeldJoint::getStiffness     },
    { "setDamping",        Wrap_WeldJoint::setDamping       },
    { "getDamping",        Wrap_WeldJoint::getDamping       },
    { "getReferenceAngle", Wrap_WeldJoint::getReferenceAngle }
};
// clang-format on

namespace love
{
    box2d::WeldJoint* luax_checkweldjoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::WeldJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_weldjoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::WeldJoint::type, functions);
    }
} // namespace love
