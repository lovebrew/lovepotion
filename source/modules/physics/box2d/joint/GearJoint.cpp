#include "modules/physics/box2d/joint/GearJoint.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type GearJoint::type("GearJoint", &Joint::type);

        GearJoint::GearJoint(Joint* joint1, Joint* joint2, float ratio, bool collideConnected) :
            Joint(joint1->body2, joint2->body2),
            joint(NULL)
        {
            b2GearJointDef definition {};
            definition.joint1           = joint1->joint;
            definition.joint2           = joint2->joint;
            definition.bodyA            = joint1->body2->body;
            definition.bodyB            = joint1->body2->body;
            definition.ratio            = ratio;
            definition.collideConnected = collideConnected;

            this->joint = (b2GearJoint*)this->createJoint(&definition);
        }

        GearJoint::~GearJoint()
        {}

        void GearJoint::setRatio(float ratio)
        {
            this->joint->SetRatio(ratio);
        }

        float GearJoint::getRatio() const
        {
            return this->joint->GetRatio();
        }

        Joint* GearJoint::getJointA() const
        {
            auto* b2joint = joint->GetJoint1();
            if (b2joint == nullptr)
                return nullptr;

            auto* j = (Joint*)(b2joint->GetUserData().pointer);
            if (j == nullptr)
                throw love::Exception("A joint has escaped Memoizer!");

            return j;
        }

        Joint* GearJoint::getJointB() const
        {
            auto* b2joint = joint->GetJoint2();
            if (b2joint == nullptr)
                return nullptr;

            auto* j = (Joint*)(b2joint->GetUserData().pointer);
            if (j == nullptr)
                throw love::Exception("A joint has escaped Memoizer!");

            return j;
        }
    } // namespace box2d
} // namespace love
