#include "modules/physics/box2d/joint/FrictionJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type FrictionJoint::type("FrictionJoint", &Joint::type);

        FrictionJoint::FrictionJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                     bool collideConnected) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2FrictionJointDef definition;
            definition.Initialize(body1->body, body2->body, Physics::scaleDown(b2Vec2(xA, yA)));
            definition.localAnchorB     = body2->body->GetLocalPoint(Physics::scaleDown(b2Vec2(xB, yB)));
            definition.collideConnected = collideConnected;
            this->joint                 = (b2FrictionJoint*)this->createJoint(&definition);
        }

        FrictionJoint::~FrictionJoint()
        {}

        void FrictionJoint::setMaxForce(float force)
        {
            this->joint->SetMaxForce(Physics::scaleDown(force));
        }

        float FrictionJoint::getMaxForce() const
        {
            return Physics::scaleUp(this->joint->GetMaxForce());
        }

        void FrictionJoint::setMaxTorque(float torque)
        {
            this->joint->SetMaxTorque(Physics::scaleDown(Physics::scaleDown(torque)));
        }

        float FrictionJoint::getMaxTorque() const
        {
            return Physics::scaleUp(Physics::scaleUp(this->joint->GetMaxTorque()));
        }
    } // namespace box2d
} // namespace love
