#include "modules/physics/box2d/shape/wrap_ChainShape.hpp"
#include "modules/physics/box2d/Physics.hpp"

using namespace love;

int Wrap_ChainShape::setNextVertex(lua_State* L)
{
    auto* self = love::luax_checkchainshape(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    luax_catchexcept(L, [&]() { self->setNextVertex(x, y); });

    return 0;
}

int Wrap_ChainShape::setPreviousVertex(lua_State* L)
{
    auto* self = love::luax_checkchainshape(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    luax_catchexcept(L, [&]() { self->setPreviousVertex(x, y); });

    return 0;
}

int Wrap_ChainShape::getVertexCount(lua_State* L)
{
    auto* self = love::luax_checkchainshape(L, 1);

    int count = 0;
    luax_catchexcept(L, [&]() { count = self->getVertexCount(); });

    lua_pushinteger(L, count);

    return 1;
}

int Wrap_ChainShape::getPoint(lua_State* L)
{
    auto* self = love::luax_checkchainshape(L, 1);
    int index  = (int)luaL_checkinteger(L, 2) - 1; // Convert from 1-based index

    b2Vec2 vertex {};
    luax_catchexcept(L, [&]() { vertex = self->getPoint(index); });

    lua_pushnumber(L, vertex.x);
    lua_pushnumber(L, vertex.y);

    return 2;
}

int Wrap_ChainShape::getNextVertex(lua_State* L)
{
    auto* self = love::luax_checkchainshape(L, 1);

    b2Vec2 vertex {};
    luax_catchexcept(L, [&]() { vertex = self->getNextVertex(); });
    lua_pushnumber(L, vertex.x);
    lua_pushnumber(L, vertex.y);
    return 2;
}

int Wrap_ChainShape::getPreviousVertex(lua_State* L)
{
    auto* self = love::luax_checkchainshape(L, 1);

    b2Vec2 vertex {};
    luax_catchexcept(L, [&]() { vertex = self->getPreviousVertex(); });

    lua_pushnumber(L, vertex.x);
    lua_pushnumber(L, vertex.y);

    return 2;
}

int Wrap_ChainShape::getPoints(lua_State* L)
{
    auto* self = love::luax_checkchainshape(L, 1);

    const b2Vec2* vertices = nullptr;
    luax_catchexcept(L, [&]() { vertices = self->getPoints(); });

    int count = self->getVertexCount();
    if (!lua_checkstack(L, count * 2))
        return luaL_error(L, "Too many return values");

    for (int i = 0; i < count; i++)
    {
        auto vertex = box2d::Physics::scaleUp(vertices[i]);
        lua_pushnumber(L, vertex.x);
        lua_pushnumber(L, vertex.y);
    }

    return count * 2;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "setNextVertex",     Wrap_ChainShape::setNextVertex     },
    { "setPreviousVertex", Wrap_ChainShape::setPreviousVertex },
    { "getVertexCount",    Wrap_ChainShape::getVertexCount    },
    { "getPoint",          Wrap_ChainShape::getPoint          },
    { "getNextVertex",     Wrap_ChainShape::getNextVertex     },
    { "getPreviousVertex", Wrap_ChainShape::getPreviousVertex },
    { "getPoints",         Wrap_ChainShape::getPoints         }
};
// clang-format on

namespace love
{
    box2d::ChainShape* luax_checkchainshape(lua_State* L, int index)
    {
        return luax_checktype<box2d::ChainShape>(L, index);
    }

    int open_chainshape(lua_State* L)
    {
        return luax_register_type(L, &box2d::ChainShape::type, functions);
    }
} // namespace love
