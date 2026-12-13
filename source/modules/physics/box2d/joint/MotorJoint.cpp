#include "modules/physics/box2d/joint/MotorJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type MotorJoint::type("MotorJoint", &Joint::type);

        MotorJoint::MotorJoint(Body* body1, Body* body2) : Joint(body1, body2), joint(NULL)
        {
            b2MotorJointDef definition {};
            definition.Initialize(body1->body, body2->body);
            this->joint = (b2MotorJoint*)this->createJoint(&definition);
        }

        MotorJoint::MotorJoint(Body* body1, Body* body2, float correctionFactor, bool collideConnected) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2MotorJointDef definition {};
            definition.Initialize(body1->body, body2->body);
            definition.correctionFactor = correctionFactor;
            definition.collideConnected = collideConnected;

            this->joint = (b2MotorJoint*)this->createJoint(&definition);
        }

        MotorJoint::~MotorJoint()
        {}

        void MotorJoint::setLinearOffset(float x, float y)
        {
            this->joint->SetLinearOffset(Physics::scaleDown(b2Vec2(x, y)));
        }

        int MotorJoint::getLinearOffset(lua_State* L) const
        {
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetLinearOffset().x));
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetLinearOffset().y));
            return 2;
        }

        void MotorJoint::setAngularOffset(float angularOffset)
        {
            this->joint->SetAngularOffset(angularOffset);
        }

        float MotorJoint::getAngularOffset() const
        {
            return this->joint->GetAngularOffset();
        }

        void MotorJoint::setMaxForce(float force)
        {
            this->joint->SetMaxForce(Physics::scaleDown(force));
        }

        float MotorJoint::getMaxForce() const
        {
            return Physics::scaleUp(this->joint->GetMaxForce());
        }

        void MotorJoint::setMaxTorque(float torque)
        {
            this->joint->SetMaxTorque(Physics::scaleDown(Physics::scaleDown(torque)));
        }

        float MotorJoint::getMaxTorque() const
        {
            return Physics::scaleUp(Physics::scaleUp(this->joint->GetMaxTorque()));
        }

        void MotorJoint::setCorrectionFactor(float factor)
        {
            this->joint->SetCorrectionFactor(factor);
        }

        float MotorJoint::getCorrectionFactor() const
        {
            return this->joint->GetCorrectionFactor();
        }
    } // namespace box2d
} // namespace love
