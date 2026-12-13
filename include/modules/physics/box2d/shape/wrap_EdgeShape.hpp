#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/shape/EdgeShape.hpp"

namespace love
{
    box2d::EdgeShape* luax_checkedgeshape(lua_State* L, int index);

    int open_edgeshape(lua_State* L);
} // namespace love

namespace Wrap_EdgeShape
{
    int setNextVertex(lua_State* L);

    int setPreviousVertex(lua_State* L);

    int getNextVertex(lua_State* L);

    int getPreviousVertex(lua_State* L);

    int getPoints(lua_State* L);
} // namespace Wrap_EdgeShape
