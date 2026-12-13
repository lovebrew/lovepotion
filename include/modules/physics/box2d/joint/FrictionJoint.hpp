#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class FrictionJoint : public Joint
        {
          public:
            static love::Type type;

            FrictionJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                          bool collideConnected);

            virtual ~FrictionJoint();

            void setMaxForce(float force);

            float getMaxForce() const;

            void setMaxTorque(float torque);

            float getMaxTorque() const;

          private:
            b2FrictionJoint* joint;
        };
    } // namespace box2d
} // namespace love
