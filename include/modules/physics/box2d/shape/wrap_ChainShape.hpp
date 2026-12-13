#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/shape/ChainShape.hpp"

namespace love
{
    int open_chainshape(lua_State* L);

    box2d::ChainShape* luax_checkchainshape(lua_State* L, int index);
} // namespace love

namespace Wrap_ChainShape
{
    int setNextVertex(lua_State* L);

    int setPreviousVertex(lua_State* L);

    int getVertexCount(lua_State* L);

    int getPoint(lua_State* L);

    int getNextVertex(lua_State* L);

    int getPreviousVertex(lua_State* L);

    int getPoints(lua_State* L);
} // namespace Wrap_ChainShape
