#include "modules/physics/box2d/joint/PulleyJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type PulleyJoint::type("PulleyJoint", &Joint::type);

        PulleyJoint::PulleyJoint(Body* bodyA, Body* bodyB, b2Vec2 groundAnchorA, b2Vec2 groundAnchorB,
                                 b2Vec2 anchorA, b2Vec2 anchorB, float ratio, bool collideConnected) :
            Joint(bodyA, bodyB),
            joint(NULL)
        {
            b2PulleyJointDef definition {};
            definition.Initialize(bodyA->body, bodyB->body, Physics::scaleDown(groundAnchorA),
                                  Physics::scaleDown(groundAnchorB), Physics::scaleDown(anchorA),
                                  Physics::scaleDown(anchorB), ratio);
            definition.collideConnected = collideConnected;
            this->joint                 = (b2PulleyJoint*)this->createJoint(&definition);
        }

        PulleyJoint::~PulleyJoint()
        {}

        int PulleyJoint::getGroundAnchors(lua_State* L)
        {
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetGroundAnchorA().x));
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetGroundAnchorA().y));
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetGroundAnchorB().x));
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetGroundAnchorB().y));
            return 4;
        }

        float PulleyJoint::getLengthA() const
        {
            return Physics::scaleUp(this->joint->GetLengthA());
        }

        float PulleyJoint::getLengthB() const
        {
            return Physics::scaleUp(this->joint->GetLengthB());
        }

        float PulleyJoint::getRatio() const
        {
            return this->joint->GetRatio();
        }
    } // namespace box2d
} // namespace love
