#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class MouseJoint : public Joint
        {
          public:
            static love::Type type;

            MouseJoint(Body* body1, float x, float y);

            virtual ~MouseJoint();

            void setTarget(float x, float y);

            int getTarget(lua_State* L);

            void setMaxForce(float force);

            float getMaxForce() const;

            void setFrequency(float hz);

            float getFrequency() const;

            void setDampingRatio(float ratio);

            float getDampingRatio() const;

            void setStiffness(float k);

            float getStiffness() const;

            void setDamping(float ratio);

            float getDamping() const;

            virtual Body* getBodyA() const;

            virtual Body* getBodyB() const;

          private:
            b2MouseJoint* joint;
        };
    } // namespace box2d
} // namespace love
