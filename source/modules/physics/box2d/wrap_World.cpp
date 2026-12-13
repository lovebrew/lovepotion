#include "modules/physics/box2d/wrap_World.hpp"

using namespace love;

int Wrap_World::update(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    float dt   = (float)luaL_checknumber(L, 2);

    self->setCallbacksL(L);

    if (lua_isnoneornil(L, 3))
        luax_catchexcept(L, [&]() { self->update(dt); });
    else
    {
        int velocityiterations = (int)luaL_checkinteger(L, 3);
        int positioniterations = (int)luaL_checkinteger(L, 4);
        luax_catchexcept(L, [&]() { self->update(dt, velocityiterations, positioniterations); });
    }

    return 0;
}

int Wrap_World::setCallbacks(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);
    return self->setCallbacks(L);
}

int Wrap_World::getCallbacks(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);
    return self->getCallbacks(L);
}

int Wrap_World::setContactFilter(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);
    return self->setContactFilter(L);
}

int Wrap_World::getContactFilter(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);
    return self->getContactFilter(L);
}

int Wrap_World::setGravity(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    self->setGravity(x, y);

    return 0;
}

int Wrap_World::getGravity(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);
    return self->getGravity(L);
}

int Wrap_World::translateOrigin(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    luax_catchexcept(L, [&]() { self->translateOrigin(x, y); });

    return 0;
}

int Wrap_World::setSleepingAllowed(lua_State* L)
{
    auto* self   = luax_checkworld(L, 1);
    bool allowed = luax_checkboolean(L, 2);

    self->setSleepingAllowed(allowed);

    return 0;
}

int Wrap_World::isSleepingAllowed(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    luax_pushboolean(L, self->isSleepingAllowed());
    return 1;
}

int Wrap_World::isLocked(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    luax_pushboolean(L, self->isLocked());
    return 1;
}

int Wrap_World::getBodyCount(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_pushinteger(L, self->getBodyCount());
    return 1;
}

int Wrap_World::getJointCount(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_pushinteger(L, self->getJointCount());
    return 1;
}

int Wrap_World::getContactCount(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_pushinteger(L, self->getContactCount());
    return 1;
}

int Wrap_World::getBodies(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getBodies(L); });
    return ret;
}

int Wrap_World::getJoints(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getJoints(L); });
    return ret;
}

int Wrap_World::getContacts(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getContacts(L); });
    return ret;
}

int Wrap_World::queryShapesInArea(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);
    return self->queryShapesInArea(L);
}

int Wrap_World::getShapesInArea(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getShapesInArea(L); });
    return ret;
}

int Wrap_World::rayCast(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->rayCast(L); });
    return ret;
}

int Wrap_World::rayCastAny(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->rayCastAny(L); });
    return ret;
}

int Wrap_World::rayCastClosest(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->rayCastClosest(L); });
    return ret;
}

int Wrap_World::destroy(lua_State* L)
{
    auto* self = luax_checkworld(L, 1);
    luax_catchexcept(L, [&]() { self->destroy(); });

    return 0;
}

int Wrap_World::isDestroyed(lua_State* L)
{
    auto* self = luax_checktype<box2d::World>(L, 1);
    luax_pushboolean(L, !self->isValid());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "update",             Wrap_World::update             },
    { "setCallbacks",       Wrap_World::setCallbacks       },
    { "getCallbacks",       Wrap_World::getCallbacks       },
    { "setContactFilter",   Wrap_World::setContactFilter   },
    { "getContactFilter",   Wrap_World::getContactFilter   },
    { "setGravity",         Wrap_World::setGravity         },
    { "getGravity",         Wrap_World::getGravity         },
    { "translateOrigin",    Wrap_World::translateOrigin    },
    { "setSleepingAllowed", Wrap_World::setSleepingAllowed },
    { "isSleepingAllowed",  Wrap_World::isSleepingAllowed  },
    { "isLocked",           Wrap_World::isLocked           },
    { "getBodyCount",       Wrap_World::getBodyCount       },
    { "getJointCount",      Wrap_World::getJointCount      },
    { "getContactCount",    Wrap_World::getContactCount    },
    { "getBodies",          Wrap_World::getBodies          },
    { "getJoints",          Wrap_World::getJoints          },
    { "getContacts",        Wrap_World::getContacts        },
    { "queryShapesInArea",  Wrap_World::queryShapesInArea  },
    { "getShapesInArea",    Wrap_World::getShapesInArea    },
    { "rayCast",            Wrap_World::rayCast            },
    { "rayCastAny",         Wrap_World::rayCastAny         },
    { "rayCastClosest",     Wrap_World::rayCastClosest     },
    { "destroy",            Wrap_World::destroy            },
    { "isDestroyed",        Wrap_World::isDestroyed        }
};
// clang-format on

namespace love
{
    box2d::World* luax_checkworld(lua_State* L, int index)
    {
        auto* world = luax_checktype<box2d::World>(L, index);
        if (!world->isValid())
            luaL_error(L, "Attempt to use destroyed world.");
        return world;
    }

    int open_world(lua_State* L)
    {
        return luax_register_type(L, &box2d::World::type, functions);
    }
} // namespace love
