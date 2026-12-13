#include "modules/physics/box2d/wrap_Shape.hpp"

using namespace love;

int Wrap_Shape::getType(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    std::string_view type {};
    Shape::getConstant(self->getType(), type);

    luax_pushstring(L, type);
    return 1;
}

int Wrap_Shape::getRadius(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    float radius = 0;
    luax_catchexcept(L, [&]() { radius = self->getRadius(); });

    lua_pushnumber(L, radius);
    return 1;
}

int Wrap_Shape::getChildCount(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    int childCount = 0;
    luax_catchexcept(L, [&]() { childCount = self->getChildCount(); });

    lua_pushinteger(L, childCount);
    return 1;
}

int Wrap_Shape::setFriction(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    float arg1 = (float)luaL_checknumber(L, 2);
    luax_catchexcept(L, [&]() { self->setFriction(arg1); });
    return 0;
}

int Wrap_Shape::setRestitution(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    float arg1 = (float)luaL_checknumber(L, 2);
    luax_catchexcept(L, [&]() { self->setRestitution(arg1); });
    return 0;
}

int Wrap_Shape::setDensity(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    float arg1 = (float)luaL_checknumber(L, 2);
    luax_catchexcept(L, [&]() { self->setDensity(arg1); });
    return 0;
}

int Wrap_Shape::setSensor(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    bool arg1  = luax_checkboolean(L, 2);
    luax_catchexcept(L, [&]() { self->setSensor(arg1); });
    return 0;
}

int Wrap_Shape::getFriction(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    float friction = 0;
    luax_catchexcept(L, [&]() { friction = self->getFriction(); });

    lua_pushnumber(L, friction);
    return 1;
}

int Wrap_Shape::getRestitution(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    float restitution = 0;
    luax_catchexcept(L, [&]() { restitution = self->getRestitution(); });

    lua_pushnumber(L, restitution);
    return 1;
}

int Wrap_Shape::getDensity(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    float density = 0;
    luax_catchexcept(L, [&]() { density = self->getDensity(); });

    lua_pushnumber(L, density);
    return 1;
}

int Wrap_Shape::isSensor(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    bool sensor = false;
    luax_catchexcept(L, [&]() { sensor = self->isSensor(); });

    luax_pushboolean(L, sensor);
    return 1;
}

int Wrap_Shape::getBody(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    Body* body = self->getBody();
    if (body == nullptr)
        return 0;

    luax_pushtype(L, body);
    return 1;
}

int Wrap_Shape::testPoint(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    bool result = false;
    if (!lua_isnoneornil(L, 4))
    {
        float r  = (float)luaL_checknumber(L, 4);
        float px = (float)luaL_checknumber(L, 5);
        float py = (float)luaL_checknumber(L, 6);
        luax_catchexcept(L, [&]() { result = self->testPoint(x, y, r, px, py); });
    }
    else
        luax_catchexcept(L, [&]() { result = self->testPoint(x, y); });

    lua_pushboolean(L, result);
    return 1;
}

int Wrap_Shape::rayCast(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->rayCast(L); });

    return ret;
}

int Wrap_Shape::computeAABB(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->computeAABB(L); });

    return ret;
}

int Wrap_Shape::computeMass(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->computeMass(L); });
    return ret;
}

int Wrap_Shape::setFilterData(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    int v[3];
    v[0] = (int)luaL_checkinteger(L, 2);
    v[1] = (int)luaL_checkinteger(L, 3);
    v[2] = (int)luaL_checkinteger(L, 4);

    luax_catchexcept(L, [&]() { self->setFilterData(v); });
    return 0;
}

int Wrap_Shape::getFilterData(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);

    int v[3];
    luax_catchexcept(L, [&]() { self->getFilterData(v); });

    lua_pushinteger(L, v[0]);
    lua_pushinteger(L, v[1]);
    lua_pushinteger(L, v[2]);

    return 3;
}

int Wrap_Shape::setCategory(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->setCategory(L); });

    return ret;
}

int Wrap_Shape::getCategory(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getCategory(L); });

    return ret;
}

int Wrap_Shape::setMask(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->setMask(L); });

    return ret;
}

int Wrap_Shape::getMask(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getMask(L); });

    return ret;
}

int Wrap_Shape::setUserData(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->setUserData(L); });

    return ret;
}

int Wrap_Shape::getUserData(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getUserData(L); });

    return ret;
}

int Wrap_Shape::getBoundingBox(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getBoundingBox(L); });

    return ret;
}

int Wrap_Shape::getMassData(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getMassData(L); });

    return ret;
}

int Wrap_Shape::getGroupIndex(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    int index  = 0;
    luax_catchexcept(L, [&]() { index = self->getGroupIndex(); });

    lua_pushinteger(L, index);

    return 1;
}

int Wrap_Shape::setGroupIndex(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    int index  = (int)luaL_checkinteger(L, 2);

    luax_catchexcept(L, [&]() { self->setGroupIndex(index); });

    return 0;
}

int Wrap_Shape::destroy(lua_State* L)
{
    auto* self = luax_checkshape(L, 1);
    luax_catchexcept(L, [&]() { self->destroy(); });
    return 0;
}

int Wrap_Shape::isDestroyed(lua_State* L)
{
    auto* self = luax_checktype<box2d::Shape>(L, 1);
    luax_pushboolean(L, !self->isValid());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getType",         Wrap_Shape::getType        },
    { "getRadius",       Wrap_Shape::getRadius      },
    { "getChildCount",   Wrap_Shape::getChildCount  },
    { "setFriction",     Wrap_Shape::setFriction    },
    { "setRestitution",  Wrap_Shape::setRestitution },
    { "setDensity",      Wrap_Shape::setDensity     },
    { "setSensor",       Wrap_Shape::setSensor      },
    { "getFriction",     Wrap_Shape::getFriction    },
    { "getRestitution",  Wrap_Shape::getRestitution },
    { "getDensity",      Wrap_Shape::getDensity     },
    { "isSensor",        Wrap_Shape::isSensor       },
    { "getBody",         Wrap_Shape::getBody        },
    { "testPoint",       Wrap_Shape::testPoint      },
    { "rayCast",         Wrap_Shape::rayCast        },
    { "computeAABB",     Wrap_Shape::computeAABB    },
    { "computeMass",     Wrap_Shape::computeMass    },
    { "setFilterData",   Wrap_Shape::setFilterData  },
    { "getFilterData",   Wrap_Shape::getFilterData  },
    { "setCategory",     Wrap_Shape::setCategory    },
    { "getCategory",     Wrap_Shape::getCategory    },
    { "setMask",         Wrap_Shape::setMask        },
    { "getMask",         Wrap_Shape::getMask        },
    { "setUserData",     Wrap_Shape::setUserData    },
    { "getUserData",     Wrap_Shape::getUserData    },
    { "getBoundingBox",  Wrap_Shape::getBoundingBox },
    { "getMassData",     Wrap_Shape::getMassData    },
    { "getGroupIndex",   Wrap_Shape::getGroupIndex  },
    { "setGroupIndex",   Wrap_Shape::setGroupIndex  },
    { "destroy",         Wrap_Shape::destroy        },
    { "isDestroyed",     Wrap_Shape::isDestroyed    }
};
// clang-format on

namespace love
{
    box2d::Shape* luax_checkshape(lua_State* L, int index)
    {
        return luax_checktype<box2d::Shape>(L, index);
    }

    void luax_pushshape(lua_State* L, box2d::Shape* shape)
    {
        if (shape != nullptr)
        {
            switch (shape->getType())
            {
                // TODO: other shapes
                default:
                    luax_pushtype(L, shape);
                    break;
            }
        }
        else
            lua_pushnil(L);
    }

    int open_shape(lua_State* L)
    {
        return luax_register_type(L, &box2d::Shape::type, functions);
    }
} // namespace love
