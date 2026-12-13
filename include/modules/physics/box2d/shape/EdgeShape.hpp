#pragma once

#include "modules/physics/box2d/Shape.hpp"

namespace love
{
    namespace box2d
    {
        class EdgeShape : public Shape
        {
          public:
            static love::Type type;

            EdgeShape(Body* body, const b2EdgeShape& shape);

            virtual ~EdgeShape();

            void setNextVertex(float x, float y);

            b2Vec2 getNextVertex() const;

            void setPreviousVertex(float x, float y);

            b2Vec2 getPreviousVertex() const;

            int getPoints(lua_State* L);
        };
    } // namespace box2d
} // namespace love
