#include "modules/physics/box2d/joint/WeldJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type WeldJoint::type("WeldJoint", &Joint::type);

        WeldJoint::WeldJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                             bool collideConnected) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2WeldJointDef definition {};
            this->init(definition, body1, body2, xA, yA, xB, yB, collideConnected);
            this->joint = (b2WeldJoint*)this->createJoint(&definition);
        }

        WeldJoint::WeldJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                             bool collideConnected, float referenceAngle) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2WeldJointDef definition {};
            this->init(definition, body1, body2, xA, yA, xB, yB, collideConnected);
            definition.referenceAngle = referenceAngle;
            this->joint               = (b2WeldJoint*)this->createJoint(&definition);
        }

        WeldJoint::~WeldJoint()
        {}

        void WeldJoint::init(b2WeldJointDef& definition, Body* body1, Body* body2, float xA, float yA,
                             float xB, float yB, bool collideConnected)
        {
            definition.Initialize(body1->body, body2->body, Physics::scaleDown(b2Vec2(xA, yA)));
            definition.localAnchorB     = body2->body->GetLocalPoint(Physics::scaleDown(b2Vec2(xB, yB)));
            definition.collideConnected = collideConnected;
        }

        void WeldJoint::setStiffness(float stiffness)
        {
            this->joint->SetStiffness(stiffness);
        }

        float WeldJoint::getStiffness() const
        {
            return this->joint->GetStiffness();
        }

        void WeldJoint::setDamping(float damping)
        {
            this->joint->SetDamping(damping);
        }

        float WeldJoint::getDamping() const
        {
            return this->joint->GetDamping();
        }

        float WeldJoint::getReferenceAngle() const
        {
            return this->joint->GetReferenceAngle();
        }
    } // namespace box2d
} // namespace love
