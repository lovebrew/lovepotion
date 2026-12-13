#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class PrismaticJoint : public Joint
        {
          public:
            static love::Type type;

            PrismaticJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB, float ax,
                           float ay, bool collideConnected);

            PrismaticJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB, float ax,
                           float ay, bool collideConnected, float referenceAngle);

            virtual ~PrismaticJoint();

            float getJointTranslation() const;

            float getJointSpeed() const;

            void setMotorEnabled(bool enable);

            bool isMotorEnabled() const;

            void setMaxMotorForce(float force);

            void setMotorSpeed(float speed);

            float getMotorSpeed() const;

            float getMotorForce(float inv_dt) const;

            float getMaxMotorForce() const;

            void setLimitsEnabled(bool enable);

            bool areLimitsEnabled() const;

            void setUpperLimit(float limit);

            void setLowerLimit(float limit);

            void setLimits(float lower, float upper);

            float getLowerLimit() const;

            float getUpperLimit() const;

            int getLimits(lua_State* L);

            int getAxis(lua_State* L);

            float getReferenceAngle() const;

          private:
            b2PrismaticJoint* joint;

            void init(b2PrismaticJointDef& def, Body* body1, Body* body2, float xA, float yA, float xB,
                      float yB, float ax, float ay, bool collideConnected);
        };
    } // namespace box2d
} // namespace love
