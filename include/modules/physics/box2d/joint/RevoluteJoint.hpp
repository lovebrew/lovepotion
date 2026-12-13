#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class RevoluteJoint : public Joint
        {
          public:
            static love::Type type;

            RevoluteJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                          bool collideConnected);

            RevoluteJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                          bool collideConnected, float referenceAngle);

            virtual ~RevoluteJoint();

            float getJointAngle() const;

            float getJointSpeed() const;

            void setMotorEnabled(bool enable);

            bool isMotorEnabled() const;

            void setMaxMotorTorque(float torque);

            void setMotorSpeed(float speed);

            float getMotorSpeed() const;

            float getMotorTorque(float dt) const;

            float getMaxMotorTorque() const;

            void setLimitsEnabled(bool enable);

            bool areLimitsEnabled() const;

            void setUpperLimit(float limit);

            void setLowerLimit(float limit);

            void setLimits(float lower, float upper);

            float getLowerLimit() const;

            float getUpperLimit() const;

            int getLimits(lua_State* L);

            float getReferenceAngle() const;

          private:
            b2RevoluteJoint* joint;

            void init(b2RevoluteJointDef& def, Body* body1, Body* body2, float xA, float yA, float xB,
                      float yB, bool collideConnected);
        };
    } // namespace box2d
} // namespace love
