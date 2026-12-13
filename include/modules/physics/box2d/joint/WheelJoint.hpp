#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class WheelJoint : public Joint
        {
          public:
            static love::Type type;

            WheelJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB, float ax, float ay,
                       bool collideConnected);

            virtual ~WheelJoint();

            float getJointTranslation() const;

            float getJointSpeed() const;

            void setMotorEnabled(bool enable);

            bool isMotorEnabled() const;

            void setMotorSpeed(float speed);

            float getMotorSpeed() const;

            void setMaxMotorTorque(float torque);

            float getMaxMotorTorque() const;

            float getMotorTorque(float dt) const;

            void setStiffness(float k);

            float getStiffness() const;

            void setDamping(float ratio);

            float getDamping() const;

            int getAxis(lua_State* L);

          private:
            b2WheelJoint* joint;
        };
    } // namespace box2d
} // namespace love
