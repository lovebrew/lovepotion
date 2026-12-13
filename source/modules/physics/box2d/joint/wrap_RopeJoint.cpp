#include "modules/physics/box2d/joint/wrap_RopeJoint.hpp"

using namespace love;

int Wrap_RopeJoint::getMaxLength(lua_State* L)
{
    auto* self = luax_checkropejoint(L, 1);
    lua_pushnumber(L, self->getMaxLength());
    return 1;
}

int Wrap_RopeJoint::setMaxLength(lua_State* L)
{
    auto* self      = luax_checkropejoint(L, 1);
    float maxLength = (float)luaL_checknumber(L, 2);

    self->setMaxLength(maxLength);

    return 0;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getMaxLength", Wrap_RopeJoint::getMaxLength },
    { "setMaxLength", Wrap_RopeJoint::setMaxLength }
};
// clang-format on

namespace love
{
    box2d::RopeJoint* luax_checkropejoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::RopeJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_ropejoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::RopeJoint::type, functions);
    }
} // namespace love
