#pragma once

#include "modules/physics/box2d/Shape.hpp"
#include "modules/physics/box2d/shape/EdgeShape.hpp"

namespace love
{
    namespace box2d
    {
        class ChainShape : public Shape
        {
          public:
            static love::Type type;

            ChainShape(Body* body, const b2ChainShape& shape);

            virtual ~ChainShape();

            void setNextVertex(float x, float y);

            void setPreviousVertex(float x, float y);

            b2Vec2 getNextVertex() const;

            b2Vec2 getPreviousVertex() const;

            EdgeShape* getChildEdge(int index) const;

            int getVertexCount() const;

            b2Vec2 getPoint(int index) const;

            const b2Vec2* getPoints() const;
        };
    } // namespace box2d
} // namespace love
