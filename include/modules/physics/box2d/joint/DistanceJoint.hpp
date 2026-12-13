#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class DistanceJoint : public Joint
        {
          public:
            static love::Type type;

            DistanceJoint(Body* body1, Body* body2, float x1, float y1, float x2, float y2,
                          bool collideConnected);

            virtual ~DistanceJoint();

            void setLength(float length);

            float getLength() const;

            void setStiffness(float k);

            float getStiffness() const;

            void setDamping(float ratio);

            float getDamping() const;

          private:
            b2DistanceJoint* joint;
        };
    } // namespace box2d
} // namespace love
