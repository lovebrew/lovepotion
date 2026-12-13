#include "modules/physics/box2d/shape/ChainShape.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type ChainShape::type("ChainShape", &Shape::type);

        ChainShape::ChainShape(Body* body, const b2ChainShape& shape) : Shape(body, shape)
        {}

        ChainShape::~ChainShape()
        {}

        void ChainShape::setNextVertex(float x, float y)
        {
            this->throwIfShapeNotValid();
            b2Vec2 v(x, y);
            auto* c         = (b2ChainShape*)this->shape;
            c->m_nextVertex = Physics::scaleDown(v);
        }

        void ChainShape::setPreviousVertex(float x, float y)
        {
            this->throwIfShapeNotValid();
            b2Vec2 v(x, y);
            auto* c         = (b2ChainShape*)this->shape;
            c->m_prevVertex = Physics::scaleDown(v);
        }

        b2Vec2 ChainShape::getNextVertex() const
        {
            this->throwIfShapeNotValid();
            auto* c = (b2ChainShape*)this->shape;
            return Physics::scaleUp(c->m_nextVertex);
        }

        b2Vec2 ChainShape::getPreviousVertex() const
        {
            this->throwIfShapeNotValid();
            auto* c = (b2ChainShape*)this->shape;
            return Physics::scaleUp(c->m_prevVertex);
        }

        EdgeShape* ChainShape::getChildEdge(int index) const
        {
            this->throwIfShapeNotValid();
            auto* c = (b2ChainShape*)this->shape;

            b2EdgeShape edge;
            c->GetChildEdge(&edge, index);

            return new EdgeShape(nullptr, edge);
        }

        int ChainShape::getVertexCount() const
        {
            this->throwIfShapeNotValid();
            auto* c = (b2ChainShape*)this->shape;
            return c->m_count;
        }

        b2Vec2 ChainShape::getPoint(int index) const
        {
            this->throwIfShapeNotValid();
            auto* c = (b2ChainShape*)this->shape;

            if (index < 0 || index >= c->m_count)
                throw love::Exception("Physics error: index out of bounds.");

            auto& v = c->m_vertices[index];
            return Physics::scaleUp(v);
        }

        const b2Vec2* ChainShape::getPoints() const
        {
            this->throwIfShapeNotValid();
            auto* c = (b2ChainShape*)this->shape;
            return c->m_vertices;
        }
    } // namespace box2d
} // namespace love
