#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/Body.hpp"

namespace love
{
    box2d::Body* luax_checkbody(lua_State* L, int index);

    int open_body(lua_State* L);
} // namespace love

namespace Wrap_Body
{
    int getX(lua_State* L);

    int getY(lua_State* L);

    int getAngle(lua_State* L);

    int getPosition(lua_State* L);

    int getTransform(lua_State* L);

    int getLinearVelocity(lua_State* L);

    int getWorldCenter(lua_State* L);

    int getLocalCenter(lua_State* L);

    int getAngularVelocity(lua_State* L);

    int getKinematicState(lua_State* L);

    int getMass(lua_State* L);

    int getInertia(lua_State* L);

    int getMassData(lua_State* L);

    int hasCustomMassData(lua_State* L);

    int getAngularDamping(lua_State* L);

    int getLinearDamping(lua_State* L);

    int getGravityScale(lua_State* L);

    int getType(lua_State* L);

    int applyLinearImpulse(lua_State* L);

    int applyAngularImpulse(lua_State* L);

    int applyTorque(lua_State* L);

    int applyForce(lua_State* L);

    int setX(lua_State* L);

    int setY(lua_State* L);

    int setTransform(lua_State* L);

    int setLinearVelocity(lua_State* L);

    int setAngle(lua_State* L);

    int setAngularVelocity(lua_State* L);

    int setPosition(lua_State* L);

    int setKinematicState(lua_State* L);

    int resetMassData(lua_State* L);

    int setMassData(lua_State* L);

    int setMass(lua_State* L);

    int setInertia(lua_State* L);

    int setAngularDamping(lua_State* L);

    int setLinearDamping(lua_State* L);

    int setGravityScale(lua_State* L);

    int setType(lua_State* L);

    int getWorldPoint(lua_State* L);

    int getWorldVector(lua_State* L);

    int getWorldPoints(lua_State* L);

    int getLocalPoint(lua_State* L);

    int getLocalVector(lua_State* L);

    int getLocalPoints(lua_State* L);

    int getLinearVelocityFromWorldPoint(lua_State* L);

    int getLinearVelocityFromLocalPoint(lua_State* L);

    int isBullet(lua_State* L);

    int setBullet(lua_State* L);

    int isActive(lua_State* L);

    int isAwake(lua_State* L);

    int setSleepingAllowed(lua_State* L);

    int isSleepingAllowed(lua_State* L);

    int setActive(lua_State* L);

    int setAwake(lua_State* L);

    int setFixedRotation(lua_State* L);

    int isFixedRotation(lua_State* L);

    int isTouching(lua_State* L);

    int getWorld(lua_State* L);

    int getShape(lua_State* L);

    int getShapes(lua_State* L);

    int getJoints(lua_State* L);

    int getContacts(lua_State* L);

    int destroy(lua_State* L);

    int isDestroyed(lua_State* L);

    int setUserData(lua_State* L);

    int getUserData(lua_State* L);
} // namespace Wrap_Body
