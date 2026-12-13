#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/shape/PolygonShape.hpp"

namespace love
{
    box2d::PolygonShape* luax_checkpolygonshape(lua_State* L, int index);

    int open_polygonshape(lua_State* L);
} // namespace love

namespace Wrap_PolygonShape
{
    int getPoints(lua_State* L);

    int validate(lua_State* L);
} // namespace Wrap_PolygonShape
