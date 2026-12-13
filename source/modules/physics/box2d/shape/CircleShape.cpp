#include "modules/physics/box2d/shape/CircleShape.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type CircleShape::type("CircleShape", &Shape::type);

        CircleShape::CircleShape(Body* body, const b2CircleShape& shape) : Shape(body, shape)
        {}

        CircleShape::~CircleShape()
        {}

        float CircleShape::getRadius() const
        {
            this->throwIfShapeNotValid();
            return Physics::scaleUp(this->shape->m_radius);
        }

        void CircleShape::setRadius(float radius)
        {
            this->throwIfShapeNotValid();
            this->shape->m_radius = Physics::scaleDown(radius);
        }

        void CircleShape::getPoint(float& x_o, float& y_o) const
        {
            this->throwIfShapeNotValid();
            auto* c = (b2CircleShape*)this->shape;
            x_o     = Physics::scaleUp(c->m_p.x);
            y_o     = Physics::scaleUp(c->m_p.y);
        }

        void CircleShape::setPoint(float x, float y)
        {
            this->throwIfShapeNotValid();
            auto* c = (b2CircleShape*)this->shape;
            c->m_p  = Physics::scaleDown(b2Vec2(x, y));
        }
    } // namespace box2d
} // namespace love
