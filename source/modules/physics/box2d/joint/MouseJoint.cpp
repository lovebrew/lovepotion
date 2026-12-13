#include "modules/physics/box2d/joint/MouseJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

#include <float.h>

namespace love
{
    namespace box2d
    {
        Type MouseJoint::type("MouseJoint", &Joint::type);

        MouseJoint::MouseJoint(Body* body1, float x, float y) : Joint(body1), joint(NULL)
        {
            if (body1->getType() == Body::BODY_KINEMATIC)
                throw love::Exception("Cannot attach a MouseJoint to a kinematic body");

            b2MouseJointDef definition {};

            definition.bodyA    = body1->world->getGroundBody();
            definition.bodyB    = body1->body;
            definition.maxForce = 1000.0f * body1->body->GetMass();
            definition.target   = Physics::scaleDown(b2Vec2(x, y));
            Physics::computeLinearStiffness(definition.stiffness, definition.damping, 5.0, 0.7,
                                            definition.bodyA, definition.bodyB);
            this->joint = (b2MouseJoint*)this->createJoint(&definition);
        }

        MouseJoint::~MouseJoint()
        {}

        void MouseJoint::setTarget(float x, float y)
        {
            this->joint->SetTarget(Physics::scaleDown(b2Vec2(x, y)));
        }

        int MouseJoint::getTarget(lua_State* L)
        {
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetTarget().x));
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetTarget().y));
            return 2;
        }

        void MouseJoint::setMaxForce(float force)
        {
            this->joint->SetMaxForce(Physics::scaleDown(force));
        }

        float MouseJoint::getMaxForce() const
        {
            return Physics::scaleUp(this->joint->GetMaxForce());
        }

        void MouseJoint::setStiffness(float k)
        {
            if (k <= FLT_EPSILON * 2)
                throw love::Exception("MouseJoint Stiffness must be a positive number.");

            this->joint->SetStiffness(k);
        }

        float MouseJoint::getStiffness() const
        {
            return this->joint->GetStiffness();
        }

        void MouseJoint::setDamping(float d)
        {
            this->joint->SetDamping(d);
        }

        float MouseJoint::getDamping() const
        {
            return this->joint->GetDamping();
        }
    } // namespace box2d
} // namespace love
