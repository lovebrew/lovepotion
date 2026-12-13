#include "modules/physics/box2d/joint/wrap_GearJoint.hpp"

using namespace love;

int Wrap_GearJoint::setRatio(lua_State* L)
{
    auto* self  = luax_checkgearjoint(L, 1);
    float ratio = (float)luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setRatio(ratio); });

    return 0;
}

int Wrap_GearJoint::getRatio(lua_State* L)
{
    auto* self = luax_checkgearjoint(L, 1);
    lua_pushnumber(L, self->getRatio());
    return 1;
}

int Wrap_GearJoint::getJoints(lua_State* L)
{
    auto* self           = luax_checkgearjoint(L, 1);
    box2d::Joint* jointA = nullptr;
    box2d::Joint* jointB = nullptr;

    luax_catchexcept(L, [&]() {
        jointA = self->getJointA();
        jointB = self->getJointB();
    });

    luax_pushjoint(L, jointA);
    luax_pushjoint(L, jointB);
    return 2;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
	{ "setRatio",  Wrap_GearJoint::setRatio  },
	{ "getRatio",  Wrap_GearJoint::getRatio  },
	{ "getJoints", Wrap_GearJoint::getJoints }
};
// clang-format on

namespace love
{
    box2d::GearJoint* luax_checkgearjoint(lua_State* L, int index)
    {
        auto* joint = luax_checktype<box2d::GearJoint>(L, index);
        if (!joint->isValid())
            luaL_error(L, "Attempt to use destroyed joint.");

        return joint;
    }

    int open_gearjoint(lua_State* L)
    {
        return luax_register_type(L, &box2d::GearJoint::type, functions);
    }
} // namespace love
