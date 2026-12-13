#pragma once

#include "modules/physics/box2d/Shape.hpp"

#include <vector>

namespace love
{
    namespace box2d
    {
        class CircleShape : public Shape
        {
          public:
            static love::Type type;

            CircleShape(Body* body, const b2CircleShape& shape);

            virtual ~CircleShape();

            float getRadius() const;

            void setRadius(float radius);

            void getPoint(float& x_o, float& y_o) const;

            void setPoint(float x, float y);
        };
    } // namespace box2d
} // namespace love
