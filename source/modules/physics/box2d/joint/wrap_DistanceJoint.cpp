#include "modules/physics/box2d/joint/wrap_DistanceJoint.hpp"

using namespace love;

int Wrap_DistanceJoint::setLength(lua_State* L)
{
    auto* self   = luax_checkdistancejoint(L, 1);
    float length = (float)luaL_checknumber(L, 2);
    self->setLength(length);
    return 0;
}

int Wrap_DistanceJoint::getLength(lua_State* L)
{
    auto* self = luax_checkdistancejoint(L, 1);
    lua_pushnumber(L, self->getLength());
    return 1;
}

int Wrap_DistanceJoint::setStiffness(lua_State* L)
{
    auto* self      = luax_checkdistancejoint(L, 1);
    float stiffness = (float)luaL_checknumber(L, 2);
    self->setStiffness(stiffness);
    return 0;
}

int Wrap_DistanceJoint::getStiffness(lua_State* L)
{
    auto* self = luax_checkdistancejoint(L, 1);
    lua_pushnumber(L, self->getStiffness());
    return 1;
}

int Wrap_DistanceJoint::setDamping(lua_State* L)
{
    auto* self    = luax_checkdistancejoint(L, 1);
    float damping = (float)luaL_checknumber(L, 2);
    self->setDamping(damping);
    return 0;
}

int Wrap_DistanceJoint::getDamping(lua_State* L)
{
    auto* self = luax_checkdistancejoint(L, 1);
    lua_pushnumber(L, self->getDamping());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "setLength",    Wrap_DistanceJoint::setLength    },
    { "getLength",    Wrap_DistanceJoint::getLength    },
    { "setStiffness", Wrap_DistanceJoint::setStiffness },
    { "getStiffness", Wrap_DistanceJoint::getStiffness },
    { "setDamping",   Wrap_DistanceJoint::setDamping   },
    { "getDamping",   Wrap_DistanceJoint::getDamping   }
};
// clang-format on

namespace love
{
    box2d::DistanceJoint* luax_checkdistancejoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::DistanceJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_distancejoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::DistanceJoint::type, functions);
    }
} // namespace love
