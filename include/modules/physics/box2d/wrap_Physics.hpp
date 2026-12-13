#pragma once

#include "common/luax.hpp"
#include "modules/physics/box2d/Physics.hpp"

namespace Wrap_Physics
{
    int newWorld(lua_State* L);

    int newBody(lua_State* L);

    int newCircleBody(lua_State* L);

    int newRectangleBody(lua_State* L);

    int newPolygonBody(lua_State* L);

    int newEdgeBody(lua_State* L);

    int newChainBody(lua_State* L);

    int newCircleShape(lua_State* L);

    int newRectangleShape(lua_State* L);

    int newEdgeShape(lua_State* L);

    int newPolygonShape(lua_State* L);

    int newChainShape(lua_State* L);

    int newDistanceJoint(lua_State* L);

    int newMouseJoint(lua_State* L);

    int newRevoluteJoint(lua_State* L);

    int newPrismaticJoint(lua_State* L);

    int newPulleyJoint(lua_State* L);

    int newGearJoint(lua_State* L);

    int newFrictionJoint(lua_State* L);

    int newWeldJoint(lua_State* L);

    int newWheelJoint(lua_State* L);

    int newRopeJoint(lua_State* L);

    int newMotorJoint(lua_State* L);

    int getDistance(lua_State* L);

    int setMeter(lua_State* L);

    int getMeter(lua_State* L);

    int computeLinearStiffness(lua_State* L);

    int computeLinearFrequency(lua_State* L);

    int computeAngularStiffness(lua_State* L);

    int computeAngularFrequency(lua_State* L);

    int open(lua_State* L);
} // namespace Wrap_Physics
