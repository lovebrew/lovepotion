#include "common/luax.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    box2d::World* luax_checkworld(lua_State* L, int index);

    int open_world(lua_State* L);
} // namespace love

namespace Wrap_World
{
    int update(lua_State* L);

    int setCallbacks(lua_State* L);

    int getCallbacks(lua_State* L);

    int setContactFilter(lua_State* L);

    int getContactFilter(lua_State* L);

    int setGravity(lua_State* L);

    int getGravity(lua_State* L);

    int translateOrigin(lua_State* L);

    int setSleepingAllowed(lua_State* L);

    int isSleepingAllowed(lua_State* L);

    int isLocked(lua_State* L);

    int getBodyCount(lua_State* L);

    int getJointCount(lua_State* L);

    int getContactCount(lua_State* L);

    int getBodies(lua_State* L);

    int getJoints(lua_State* L);

    int getContacts(lua_State* L);

    int queryShapesInArea(lua_State* L);

    int queryBoundingBox(lua_State* L);

    int getShapesInArea(lua_State* L);

    int rayCast(lua_State* L);

    int rayCastAny(lua_State* L);

    int rayCastClosest(lua_State* L);

    int destroy(lua_State* L);

    int isDestroyed(lua_State* L);
} // namespace Wrap_World
