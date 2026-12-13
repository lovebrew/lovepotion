#include "modules/physics/box2d/wrap_Joint.hpp"
#include "modules/physics/box2d/Body.hpp"

using namespace love;

int Wrap_Joint::getType(lua_State* L)
{
    auto* self = luax_checkjoint(L, 1);

    std::string_view type {};
    Joint::getConstant(self->getType(), type);
    luax_pushstring(L, type);

    return 1;
}

int Wrap_Joint::getBodies(lua_State* L)
{
    auto* self  = luax_checkjoint(L, 1);
    Body* bodyA = nullptr;
    Body* bodyB = nullptr;

    luax_catchexcept(L, [&]() {
        bodyA = self->getBodyA();
        bodyB = self->getBodyB();
    });

    luax_pushtype(L, bodyA);
    luax_pushtype(L, bodyB);

    return 2;
}

int Wrap_Joint::getAnchors(lua_State* L)
{
    auto* self = luax_checkjoint(L, 1);
    lua_remove(L, 1);

    return self->getAnchors(L);
}

int Wrap_Joint::getReactionForce(lua_State* L)
{
    auto* self = luax_checkjoint(L, 1);
    lua_remove(L, 1);

    return self->getReactionForce(L);
}

int Wrap_Joint::getReactionTorque(lua_State* L)
{
    auto* self   = luax_checkjoint(L, 1);
    float inv_dt = (float)luaL_checknumber(L, 2);

    lua_pushnumber(L, self->getReactionTorque(inv_dt));

    return 1;
}

int Wrap_Joint::getCollideConnected(lua_State* L)
{
    auto* self = luax_checkjoint(L, 1);
    luax_pushboolean(L, self->getCollideConnected());

    return 1;
}

int Wrap_Joint::setUserData(lua_State* L)
{
    auto* self = luax_checkjoint(L, 1);
    lua_remove(L, 1);

    return self->setUserData(L);
}

int Wrap_Joint::getUserData(lua_State* L)
{
    auto* self = luax_checkjoint(L, 1);
    lua_remove(L, 1);

    return self->getUserData(L);
}

int Wrap_Joint::destroy(lua_State* L)
{
    auto* self = luax_checkjoint(L, 1);
    luax_catchexcept(L, [&]() { self->destroyJoint(); });

    return 0;
}

int Wrap_Joint::isDestroyed(lua_State* L)
{
    auto* self = luax_checktype<box2d::Joint>(L, 1);
    luax_pushboolean(L, !self->isValid());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getType",              Wrap_Joint::getType             },
    { "getBodies",            Wrap_Joint::getBodies           },
    { "getAnchors",           Wrap_Joint::getAnchors          },
    { "getReactionForce",     Wrap_Joint::getReactionForce    },
    { "getReactionTorque",    Wrap_Joint::getReactionTorque   },
    { "getCollideConnected",  Wrap_Joint::getCollideConnected },
    { "setUserData",          Wrap_Joint::setUserData         },
    { "getUserData",          Wrap_Joint::getUserData         },
    { "destroy",              Wrap_Joint::destroy             },
    { "isDestroyed",          Wrap_Joint::isDestroyed         }
};
// clang-format on

namespace love
{
    box2d::Joint* luax_checkjoint(lua_State* L, int index)
    {
        return luax_checktype<box2d::Joint>(L, index);
    }

    void luax_pushjoint(lua_State* L, box2d::Joint* joint)
    {
        if (joint != nullptr)
        {
            switch (joint->getType())
            {
                // TODO: other joints
                default:
                    luax_pushtype(L, joint);
                    break;
            }
        }
        else
            lua_pushnil(L);
    }

    int open_joint(lua_State* L)
    {
        return luax_register_type(L, &box2d::Joint::type, functions);
    }
} // namespace love
