#include "modules/physics/box2d/joint/wrap_MouseJoint.hpp"

using namespace love;

int Wrap_MouseJoint::setTarget(lua_State* L)
{
    auto* self = luax_checkmousejoint(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    self->setTarget(x, y);

    return 0;
}

int Wrap_MouseJoint::getTarget(lua_State* L)
{
    auto* self = luax_checkmousejoint(L, 1);
    lua_remove(L, 1);
    return self->getTarget(L);
}

int Wrap_MouseJoint::setMaxForce(lua_State* L)
{
    auto* self     = luax_checkmousejoint(L, 1);
    float maxForce = (float)luaL_checknumber(L, 2);

    self->setMaxForce(maxForce);

    return 0;
}

int Wrap_MouseJoint::getMaxForce(lua_State* L)
{
    auto* self = luax_checkmousejoint(L, 1);
    lua_pushnumber(L, self->getMaxForce());
    return 1;
}

int Wrap_MouseJoint::setStiffness(lua_State* L)
{
    auto* self      = luax_checkmousejoint(L, 1);
    float stiffness = (float)luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setStiffness(stiffness); });

    return 0;
}

int Wrap_MouseJoint::getStiffness(lua_State* L)
{
    auto* self = luax_checkmousejoint(L, 1);
    lua_pushnumber(L, self->getStiffness());
    return 1;
}

int Wrap_MouseJoint::setDamping(lua_State* L)
{
    auto* self    = luax_checkmousejoint(L, 1);
    float damping = (float)luaL_checknumber(L, 2);

    self->setDamping(damping);

    return 0;
}

int Wrap_MouseJoint::getDamping(lua_State* L)
{
    auto* self = luax_checkmousejoint(L, 1);
    lua_pushnumber(L, self->getDamping());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "setTarget",    Wrap_MouseJoint::setTarget    },
    { "getTarget",    Wrap_MouseJoint::getTarget    },
    { "setMaxForce",  Wrap_MouseJoint::setMaxForce  },
    { "getMaxForce",  Wrap_MouseJoint::getMaxForce  },
    { "setStiffness", Wrap_MouseJoint::setStiffness },
    { "getStiffness", Wrap_MouseJoint::getStiffness },
    { "setDamping",   Wrap_MouseJoint::setDamping   },
    { "getDamping",   Wrap_MouseJoint::getDamping   }
};
// clang-format on
//
namespace love
{
    box2d::MouseJoint* luax_checkmousejoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::MouseJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_mousejoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::MouseJoint::type, functions);
    }
} // namespace love
