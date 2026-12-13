#include "modules/physics/box2d/joint/wrap_PulleyJoint.hpp"

using namespace love;

int Wrap_PulleyJoint::getGroundAnchors(lua_State* L)
{
    auto* self = luax_checkpulleyjoint(L, 1);
    lua_remove(L, 1);
    return self->getGroundAnchors(L);
}

int Wrap_PulleyJoint::getLengthA(lua_State* L)
{
    auto* self = luax_checkpulleyjoint(L, 1);
    lua_pushnumber(L, self->getLengthA());
    return 1;
}

int Wrap_PulleyJoint::getLengthB(lua_State* L)
{
    auto* self = luax_checkpulleyjoint(L, 1);
    lua_pushnumber(L, self->getLengthB());
    return 1;
}

int Wrap_PulleyJoint::getRatio(lua_State* L)
{
    auto* self = luax_checkpulleyjoint(L, 1);
    lua_pushnumber(L, self->getRatio());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
	{ "getGroundAnchors", Wrap_PulleyJoint::getGroundAnchors },
	{ "getLengthA",       Wrap_PulleyJoint::getLengthA       },
	{ "getLengthB",       Wrap_PulleyJoint::getLengthB       },
	{ "getRatio",         Wrap_PulleyJoint::getRatio         }
};
// clang-format on

namespace love
{
    box2d::PulleyJoint* luax_checkpulleyjoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::PulleyJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_pulleyjoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::PulleyJoint::type, functions);
    }
} // namespace love
