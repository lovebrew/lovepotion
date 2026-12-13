#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class MotorJoint : public Joint
        {
          public:
            static love::Type type;

            MotorJoint(Body* body1, Body* body2);

            MotorJoint(Body* body1, Body* body2, float correctionFactor, bool collideConnected);

            virtual ~MotorJoint();

            void setLinearOffset(float x, float y);

            int getLinearOffset(lua_State* L) const;

            void setAngularOffset(float angularOffset);

            float getAngularOffset() const;

            void setMaxForce(float force);

            float getMaxForce() const;

            void setMaxTorque(float torque);

            float getMaxTorque() const;

            void setCorrectionFactor(float factor);

            float getCorrectionFactor() const;

          private:
            b2MotorJoint* joint;
        }; // MotorJoint
    } // namespace box2d
} // namespace love
