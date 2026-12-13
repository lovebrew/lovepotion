#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/shape/CircleShape.hpp"

namespace love
{
    int open_circleshape(lua_State* L);

    box2d::CircleShape* luax_checkcircleshape(lua_State* L, int index);
} // namespace love

namespace Wrap_CircleShape
{
    int getRadius(lua_State* L);

    int setRadius(lua_State* L);

    int getPoint(lua_State* L);

    int setPoint(lua_State* L);
} // namespace Wrap_CircleShape
