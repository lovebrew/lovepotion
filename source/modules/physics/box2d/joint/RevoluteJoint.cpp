#include "modules/physics/box2d/joint/RevoluteJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type RevoluteJoint::type("RevoluteJoint", &Joint::type);

        RevoluteJoint::RevoluteJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                     bool collideConnected) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2RevoluteJointDef definition;
            this->init(definition, body1, body2, xA, yA, xB, yB, collideConnected);
            this->joint = (b2RevoluteJoint*)this->createJoint(&definition);
        }

        RevoluteJoint::RevoluteJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                     bool collideConnected, float referenceAngle) :
            Joint(body1, body2),
            joint(NULL)
        {
            b2RevoluteJointDef definition;
            this->init(definition, body1, body2, xA, yA, xB, yB, collideConnected);
            definition.referenceAngle = referenceAngle;
            this->joint               = (b2RevoluteJoint*)this->createJoint(&definition);
        }

        RevoluteJoint::~RevoluteJoint()
        {}

        void RevoluteJoint::init(b2RevoluteJointDef& definition, Body* body1, Body* body2, float xA, float yA,
                                 float xB, float yB, bool collideConnected)
        {
            definition.Initialize(body1->body, body2->body, Physics::scaleDown(b2Vec2(xA, yA)));
            definition.localAnchorB     = body2->body->GetLocalPoint(Physics::scaleDown(b2Vec2(xB, yB)));
            definition.collideConnected = collideConnected;
        }

        float RevoluteJoint::getJointAngle() const
        {
            return this->joint->GetJointAngle();
        }

        float RevoluteJoint::getJointSpeed() const
        {
            return this->joint->GetJointSpeed();
        }

        void RevoluteJoint::setMotorEnabled(bool enable)
        {
            return this->joint->EnableMotor(enable);
        }

        bool RevoluteJoint::isMotorEnabled() const
        {
            return this->joint->IsMotorEnabled();
        }

        void RevoluteJoint::setMaxMotorTorque(float torque)
        {
            this->joint->SetMaxMotorTorque(Physics::scaleDown(Physics::scaleDown(torque)));
        }

        void RevoluteJoint::setMotorSpeed(float speed)
        {
            this->joint->SetMotorSpeed(speed);
        }

        float RevoluteJoint::getMotorSpeed() const
        {
            return this->joint->GetMotorSpeed();
        }

        float RevoluteJoint::getMotorTorque(float deltaTime) const
        {
            float inverseDeltaTime = 1.0f / deltaTime;
            return Physics::scaleUp(Physics::scaleUp(this->joint->GetMotorTorque(inverseDeltaTime)));
        }

        float RevoluteJoint::getMaxMotorTorque() const
        {
            return Physics::scaleUp(Physics::scaleUp(this->joint->GetMaxMotorTorque()));
        }

        void RevoluteJoint::setLimitsEnabled(bool enable)
        {
            this->joint->EnableLimit(enable);
        }

        bool RevoluteJoint::areLimitsEnabled() const
        {
            return this->joint->IsLimitEnabled();
        }

        void RevoluteJoint::setUpperLimit(float limit)
        {
            this->joint->SetLimits(this->joint->GetLowerLimit(), limit);
        }

        void RevoluteJoint::setLowerLimit(float limit)
        {
            this->joint->SetLimits(limit, this->joint->GetUpperLimit());
        }

        void RevoluteJoint::setLimits(float lower, float upper)
        {
            this->joint->SetLimits(lower, upper);
        }

        float RevoluteJoint::getLowerLimit() const
        {
            return this->joint->GetLowerLimit();
        }

        float RevoluteJoint::getUpperLimit() const
        {
            return this->joint->GetUpperLimit();
        }

        int RevoluteJoint::getLimits(lua_State* L)
        {
            lua_pushnumber(L, this->joint->GetLowerLimit());
            lua_pushnumber(L, this->joint->GetUpperLimit());
            return 2;
        }

        float RevoluteJoint::getReferenceAngle() const
        {
            return this->joint->GetReferenceAngle();
        }
    } // namespace box2d
} // namespace love
