#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class WeldJoint : public Joint
        {
          public:
            static love::Type type;

            WeldJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                      bool collideConnected);

            WeldJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB, bool collideConnected,
                      float referenceAngle);

            virtual ~WeldJoint();

            void setStiffness(float k);

            float getStiffness() const;

            void setDamping(float ratio);

            float getDamping() const;

            float getReferenceAngle() const;

          private:
            b2WeldJoint* joint;

            void init(b2WeldJointDef& def, Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                      bool collideConnected);
        };
    } // namespace box2d
} // namespace love
