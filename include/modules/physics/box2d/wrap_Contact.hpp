#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/Contact.hpp"

namespace love
{
    int open_contact(lua_State* L);

    box2d::Contact* luax_checkcontact(lua_State* L, int index);
} // namespace love

namespace Wrap_Contact
{
    int getPositions(lua_State* L);

    int getNormal(lua_State* L);

    int getFriction(lua_State* L);

    int getRestitution(lua_State* L);

    int isEnabled(lua_State* L);

    int isTouching(lua_State* L);

    int setFriction(lua_State* L);

    int setRestitution(lua_State* L);

    int setEnabled(lua_State* L);

    int resetFriction(lua_State* L);

    int resetRestitution(lua_State* L);

    int setTangentSpeed(lua_State* L);

    int getTangentSpeed(lua_State* L);

    int getChildren(lua_State* L);

    int getShapes(lua_State* L);

    int isDestroyed(lua_State* L);
} // namespace Wrap_Contact
