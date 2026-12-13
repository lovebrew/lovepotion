#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    box2d::Joint* luax_checkjoint(lua_State* L, int index);

    void luax_pushjoint(lua_State* L, box2d::Joint* joint);

    int open_joint(lua_State* L);
} // namespace love

namespace Wrap_Joint
{
    int getType(lua_State* L);

    int getBodies(lua_State* L);

    int getAnchors(lua_State* L);

    int getReactionForce(lua_State* L);

    int getReactionTorque(lua_State* L);

    int getCollideConnected(lua_State* L);

    int setUserData(lua_State* L);

    int getUserData(lua_State* L);

    int destroy(lua_State* L);

    int isDestroyed(lua_State* L);
} // namespace Wrap_Joint
