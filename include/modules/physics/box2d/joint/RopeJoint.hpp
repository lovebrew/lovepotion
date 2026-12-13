#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class RopeJoint : public Joint
        {
          public:
            static love::Type type;

            RopeJoint(Body* body1, Body* body2, float x1, float y1, float x2, float y2, float maxLength,
                      bool collideConnected);

            virtual ~RopeJoint();

            float getMaxLength() const;

            void setMaxLength(float length);

          private:
            b2DistanceJoint* joint;
        };
    } // namespace box2d
} // namespace love
