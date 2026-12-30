#include "modules/physics/box2d/shape/wrap_CircleShape.hpp"

using namespace love;

int Wrap_CircleShape::getRadius(lua_State* L)
{
    auto* self = love::luax_checkcircleshape(L, 1);

    float radius = 0;
    luax_catchexcept(L, [&]() { radius = self->getRadius(); });

    lua_pushnumber(L, radius);

    return 1;
}

int Wrap_CircleShape::setRadius(lua_State* L)
{
    auto* self   = love::luax_checkcircleshape(L, 1);
    float radius = (float)luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setRadius(radius); });

    return 0;
}

int Wrap_CircleShape::getPoint(lua_State* L)
{
    auto* self = love::luax_checkcircleshape(L, 1);

    float x = 0;
    float y = 0;
    luax_catchexcept(L, [&]() { self->getPoint(x, y); });

    lua_pushnumber(L, x);
    lua_pushnumber(L, y);

    return 2;
}

int Wrap_CircleShape::setPoint(lua_State* L)
{
    auto* self = love::luax_checkcircleshape(L, 1);
    float x    = (float)luaL_checknumber(L, 2);
    float y    = (float)luaL_checknumber(L, 3);

    self->setPoint(x, y);

    return 0;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getRadius", Wrap_CircleShape::getRadius },
    { "setRadius", Wrap_CircleShape::setRadius },
    { "getPoint",  Wrap_CircleShape::getPoint  },
    { "setPoint",  Wrap_CircleShape::setPoint  }
};
// clang-format on

namespace love
{
    box2d::CircleShape* luax_checkcircleshape(lua_State* L, int index)
    {
        return luax_checktype<box2d::CircleShape>(L, index);
    }

    int open_circleshape(lua_State* L)
    {
        return luax_register_type(L, &box2d::CircleShape::type, functions);
    }
} // namespace love
