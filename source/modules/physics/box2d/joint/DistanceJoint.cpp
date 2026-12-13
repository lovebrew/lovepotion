#include "modules/physics/box2d/joint/DistanceJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type DistanceJoint::type("DistanceJoint", &Joint::type);

        DistanceJoint::DistanceJoint(Body* body1, Body* body2, float x1, float y1, float x2, float y2,
                                     bool collideConnected) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2DistanceJointDef definition {};

            auto anchorA = Physics::scaleDown(b2Vec2(x1, y1));
            auto anchorB = Physics::scaleDown(b2Vec2(x2, y2));
            definition.Initialize(body1->body, body2->body, anchorA, anchorB);
            definition.collideConnected = collideConnected;
            this->joint                 = (b2DistanceJoint*)this->createJoint(&definition);
        }

        DistanceJoint::~DistanceJoint()
        {}

        void DistanceJoint::setLength(float length)
        {
            this->joint->SetLength(Physics::scaleDown(length));
        }

        float DistanceJoint::getLength() const
        {
            return Physics::scaleUp(this->joint->GetLength());
        }

        void DistanceJoint::setStiffness(float k)
        {
            this->joint->SetStiffness(k);
        }

        float DistanceJoint::getStiffness() const
        {
            return this->joint->GetStiffness();
        }

        void DistanceJoint::setDamping(float d)
        {
            this->joint->SetDamping(d);
        }

        float DistanceJoint::getDamping() const
        {
            return this->joint->GetDamping();
        }
    } // namespace box2d
} // namespace love
