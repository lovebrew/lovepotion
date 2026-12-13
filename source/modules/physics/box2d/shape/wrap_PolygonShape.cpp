#include "modules/physics/box2d/shape/wrap_PolygonShape.hpp"

using namespace love;

int Wrap_PolygonShape::getPoints(lua_State* L)
{
    auto* self = luax_checkpolygonshape(L, 1);
    lua_remove(L, 1);

    int ret = 0;
    luax_catchexcept(L, [&]() { ret = self->getPoints(L); });
    return ret;
}

int Wrap_PolygonShape::validate(lua_State* L)
{
    auto* self = luax_checkpolygonshape(L, 1);
    bool valid = false;

    luax_catchexcept(L, [&]() { valid = self->validate(); });
    luax_pushboolean(L, valid);

    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getPoints", Wrap_PolygonShape::getPoints },
    { "validate",  Wrap_PolygonShape::validate  },
};
// clang-format on

namespace love
{
    box2d::PolygonShape* luax_checkpolygonshape(lua_State* L, int index)
    {
        return luax_checktype<box2d::PolygonShape>(L, index);
    }

    int open_polygonshape(lua_State* L)
    {
        return luax_register_type(L, &box2d::PolygonShape::type, functions);
    }
} // namespace love
