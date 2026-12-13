#pragma once

#include "modules/physics/box2d/Shape.hpp"

namespace love
{
    namespace box2d
    {
        class PolygonShape : public Shape
        {
          public:
            static love::Type type;

            PolygonShape(Body* body, const b2PolygonShape& shape);

            virtual ~PolygonShape();

            int getPoints(lua_State* L);

            bool validate() const;
        };
    } // namespace box2d
} // namespace love
