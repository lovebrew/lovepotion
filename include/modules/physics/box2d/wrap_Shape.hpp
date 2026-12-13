#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/Shape.hpp"

namespace love
{
    box2d::Shape* luax_checkshape(lua_State* L, int index);

    void luax_pushshape(lua_State* L, box2d::Shape* shape);

    int open_shape(lua_State* L);
} // namespace love

namespace Wrap_Shape
{
    int getType(lua_State* L);

    int getRadius(lua_State* L);

    int getChildCount(lua_State* L);

    int setFriction(lua_State* L);

    int setRestitution(lua_State* L);

    int setDensity(lua_State* L);

    int setSensor(lua_State* L);

    int getFriction(lua_State* L);

    int getRestitution(lua_State* L);

    int getDensity(lua_State* L);

    int isSensor(lua_State* L);

    int getBody(lua_State* L);

    int testPoint(lua_State* L);

    int rayCast(lua_State* L);

    int computeAABB(lua_State* L);

    int computeMass(lua_State* L);

    int setFilterData(lua_State* L);

    int getFilterData(lua_State* L);

    int setCategory(lua_State* L);

    int getCategory(lua_State* L);

    int setMask(lua_State* L);

    int getMask(lua_State* L);

    int setUserData(lua_State* L);

    int getUserData(lua_State* L);

    int getBoundingBox(lua_State* L);

    int getMassData(lua_State* L);

    int getGroupIndex(lua_State* L);

    int setGroupIndex(lua_State* L);

    int destroy(lua_State* L);

    int isDestroyed(lua_State* L);
} // namespace Wrap_Shape
