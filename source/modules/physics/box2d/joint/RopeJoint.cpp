#include "modules/physics/box2d/joint/RopeJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type RopeJoint::type("RopeJoint", &Joint::type);

        RopeJoint::RopeJoint(Body* body1, Body* body2, float x1, float y1, float x2, float y2,
                             float maxLength, bool collideConnected) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2DistanceJointDef definition;
            definition.bodyA = body1->body;
            definition.bodyB = body2->body;
            body1->getLocalPoint(x1, y1, x1, y1);
            body2->getLocalPoint(x2, y2, x2, y2);
            definition.localAnchorA.x   = Physics::scaleDown(x1);
            definition.localAnchorA.y   = Physics::scaleDown(y1);
            definition.localAnchorB.x   = Physics::scaleDown(x2);
            definition.localAnchorB.y   = Physics::scaleDown(y2);
            definition.maxLength        = Physics::scaleDown(maxLength);
            definition.collideConnected = collideConnected;
            this->joint                 = (b2DistanceJoint*)this->createJoint(&definition);
        }

        RopeJoint::~RopeJoint()
        {}

        float RopeJoint::getMaxLength() const
        {
            return Physics::scaleUp(this->joint->GetMaxLength());
        }

        void RopeJoint::setMaxLength(float maxLength)
        {
            this->joint->SetMaxLength(Physics::scaleDown(maxLength));
        }
    } // namespace box2d
} // namespace love
