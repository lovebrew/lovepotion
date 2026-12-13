#include "modules/physics/box2d/shape/wrap_EdgeShape.hpp"

using namespace love;

int Wrap_EdgeShape::setNextVertex(lua_State* L)
{
    auto* self = luax_checkedgeshape(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    luax_catchexcept(L, [&]() { self->setNextVertex(x, y); });

    return 0;
}

int Wrap_EdgeShape::setPreviousVertex(lua_State* L)
{
    auto* self = luax_checkedgeshape(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    luax_catchexcept(L, [&]() { self->setPreviousVertex(x, y); });

    return 0;
}

int Wrap_EdgeShape::getNextVertex(lua_State* L)
{
    auto* self = luax_checkedgeshape(L, 1);

    b2Vec2 vertex;
    luax_catchexcept(L, [&]() { vertex = self->getNextVertex(); });

    lua_pushnumber(L, vertex.x);
    lua_pushnumber(L, vertex.y);

    return 2;
}

int Wrap_EdgeShape::getPreviousVertex(lua_State* L)
{
    auto* self = luax_checkedgeshape(L, 1);

    b2Vec2 vertex;
    luax_catchexcept(L, [&]() { vertex = self->getPreviousVertex(); });

    lua_pushnumber(L, vertex.x);
    lua_pushnumber(L, vertex.y);

    return 2;
}

int Wrap_EdgeShape::getPoints(lua_State* L)
{
    auto* self = luax_checkedgeshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getPoints(L); });

    return ret;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "setNextVertex",     Wrap_EdgeShape::setNextVertex     },
    { "setPreviousVertex", Wrap_EdgeShape::setPreviousVertex },
    { "getNextVertex",     Wrap_EdgeShape::getNextVertex     },
    { "getPreviousVertex", Wrap_EdgeShape::getPreviousVertex },
    { "getPoints",         Wrap_EdgeShape::getPoints         },
};
// clang-format on

namespace love
{
    box2d::EdgeShape* luax_checkedgeshape(lua_State* L, int index)
    {
        return luax_checktype<box2d::EdgeShape>(L, index);
    }

    int open_edgeshape(lua_State* L)
    {
        return luax_register_type(L, &box2d::EdgeShape::type, functions);
    }
} // namespace love
