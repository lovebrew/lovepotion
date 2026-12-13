#include "modules/physics/box2d/shape/EdgeShape.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type EdgeShape::type("EdgeShape", &Shape::type);

        EdgeShape::EdgeShape(Body* body, const b2EdgeShape& shape) : Shape(body, shape)
        {}

        EdgeShape::~EdgeShape()
        {}

        void EdgeShape::setNextVertex(float x, float y)
        {
            this->throwIfShapeNotValid();
            auto* e = (b2EdgeShape*)this->shape;
            b2Vec2 v(x, y);
            e->m_vertex3  = Physics::scaleDown(v);
            e->m_oneSided = true;
        }

        b2Vec2 EdgeShape::getNextVertex() const
        {
            this->throwIfShapeNotValid();
            auto* e = (b2EdgeShape*)this->shape;
            return Physics::scaleUp(e->m_vertex3);
        }

        void EdgeShape::setPreviousVertex(float x, float y)
        {
            this->throwIfShapeNotValid();
            auto* e = (b2EdgeShape*)this->shape;
            b2Vec2 v(x, y);
            e->m_vertex0  = Physics::scaleDown(v);
            e->m_oneSided = true;
        }

        b2Vec2 EdgeShape::getPreviousVertex() const
        {
            this->throwIfShapeNotValid();
            auto* e = (b2EdgeShape*)this->shape;
            return Physics::scaleUp(e->m_vertex0);
        }

        int EdgeShape::getPoints(lua_State* L)
        {
            this->throwIfShapeNotValid();
            auto* e = (b2EdgeShape*)this->shape;

            auto v1 = Physics::scaleUp(e->m_vertex1);
            auto v2 = Physics::scaleUp(e->m_vertex2);

            lua_pushnumber(L, v1.x);
            lua_pushnumber(L, v1.y);
            lua_pushnumber(L, v2.x);
            lua_pushnumber(L, v2.y);

            return 4;
        }
    } // namespace box2d
} // namespace love
