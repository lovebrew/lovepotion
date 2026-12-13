#include "modules/physics/box2d/joint/WheelJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type WheelJoint::type("WheelJoint", &Joint::type);

        WheelJoint::WheelJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB, float axisX,
                               float axisY, bool collideConnected) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2WheelJointDef definition {};

            definition.Initialize(body1->body, body2->body, Physics::scaleDown(b2Vec2(xA, yA)),
                                  b2Vec2(axisX, axisY));
            definition.localAnchorB     = body2->body->GetLocalPoint(Physics::scaleDown(b2Vec2(xB, yB)));
            definition.collideConnected = collideConnected;
            this->joint                 = (b2WheelJoint*)this->createJoint(&definition);
        }

        WheelJoint::~WheelJoint()
        {}

        float WheelJoint::getJointTranslation() const
        {
            return Physics::scaleUp(this->joint->GetJointTranslation());
        }

        float WheelJoint::getJointSpeed() const
        {
            return Physics::scaleUp(this->joint->GetJointLinearSpeed());
        }

        void WheelJoint::setMotorEnabled(bool enable)
        {
            return this->joint->EnableMotor(enable);
        }

        bool WheelJoint::isMotorEnabled() const
        {
            return this->joint->IsMotorEnabled();
        }

        void WheelJoint::setMotorSpeed(float speed)
        {
            this->joint->SetMotorSpeed(speed);
        }

        float WheelJoint::getMotorSpeed() const
        {
            return this->joint->GetMotorSpeed();
        }

        void WheelJoint::setMaxMotorTorque(float torque)
        {
            this->joint->SetMaxMotorTorque(Physics::scaleDown(Physics::scaleDown(torque)));
        }

        float WheelJoint::getMaxMotorTorque() const
        {
            return Physics::scaleUp(Physics::scaleUp(this->joint->GetMaxMotorTorque()));
        }

        float WheelJoint::getMotorTorque(float deltaTime) const
        {
            float inverseDeltaTime = 1.0f / deltaTime;
            return Physics::scaleUp(Physics::scaleUp(this->joint->GetMotorTorque(inverseDeltaTime)));
        }

        void WheelJoint::setStiffness(float stiffness)
        {
            this->joint->SetStiffness(stiffness);
        }

        float WheelJoint::getStiffness() const
        {
            return this->joint->GetStiffness();
        }

        void WheelJoint::setDamping(float ratio)
        {
            this->joint->SetDamping(ratio);
        }

        float WheelJoint::getDamping() const
        {
            return this->joint->GetDamping();
        }

        int WheelJoint::getAxis(lua_State* L)
        {
            b2Vec2 axis = this->joint->GetLocalAxisA();
            this->getBodyA()->getWorldVector(axis.x, axis.y, axis.x, axis.y);
            lua_pushnumber(L, axis.x);
            lua_pushnumber(L, axis.y);
            return 2;
        }
    } // namespace box2d
} // namespace love
