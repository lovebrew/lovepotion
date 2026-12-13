#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class GearJoint : public Joint
        {
          public:
            static love::Type type;

            GearJoint(Joint* joint1, Joint* joint2, float ratio, bool collideConnected);

            virtual ~GearJoint();

            void setRatio(float ratio);

            float getRatio() const;

            Joint* getJointA() const;

            Joint* getJointB() const;

          private:
            b2GearJoint* joint;
        };
    } // namespace box2d
} // namespace love
