#include "modules/physics/box2d/shape/PolygonShape.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Type PolygonShape::type("PolygonShape", &Shape::type);

        PolygonShape::PolygonShape(Body* body, const b2PolygonShape& shape) : Shape(body, shape)
        {}

        PolygonShape::~PolygonShape()
        {}

        int PolygonShape::getPoints(lua_State* L)
        {
            this->throwIfShapeNotValid();
            luax_assert_argc(L, 0);

            auto* p   = (b2PolygonShape*)this->shape;
            int count = p->m_count;

            for (int index = 0; index < count; index++)
            {
                auto v = Physics::scaleUp(p->m_vertices[index]);
                lua_pushnumber(L, v.x);
                lua_pushnumber(L, v.y);
            }

            return count * 2;
        }

        bool PolygonShape::validate() const
        {
            this->throwIfShapeNotValid();
            auto* p = (b2PolygonShape*)this->shape;
            return p->Validate();
        }
    } // namespace box2d
} // namespace love
