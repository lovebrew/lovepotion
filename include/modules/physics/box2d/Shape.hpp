#pragma once

#include "common/Map.hpp"
#include "common/Reference.hpp"

#include "modules/physics/Shape.hpp"
#include "modules/physics/box2d/Body.hpp"

#include <box2d/Box2D.h>

namespace love
{
    namespace box2d
    {
        class Shape : public love::Shape
        {
          public:
            friend class Physics;

            Shape(Body* body, const b2Shape& shape);

            virtual ~Shape();

            void destroy(bool implicit = false);

            bool isValid() const
            {
                return this->fixture != nullptr;
            }

            bool isShapeValid() const
            {
                return this->shape != nullptr;
            }

            bool isSensor() const;

            void setSensor(bool sensor);

            Body* getBody() const;

            void setFilterData(int* v);

            void getFilterData(int* v);

            int setUserData(lua_State* L);

            int getUserData(lua_State* L);

            void setFriction(float friction);

            void setRestitution(float restitution);

            void setDensity(float density);

            float getFriction() const;

            float getRestitution() const;

            float getDensity() const;

            bool testPoint(float x, float y) const;
            bool testPoint(float x, float y, float r, float px, float py) const;

            Type getType() const;

            float getRadius() const;

            int getChildCount() const;

            int rayCast(lua_State* L) const;

            int computeAABB(lua_State* L) const;

            int computeMass(lua_State* L) const;

            void setGroupIndex(int index);

            int getGroupIndex() const;

            int setCategory(lua_State* L);

            int setMask(lua_State* L);

            int getCategory(lua_State* L);

            int getMask(lua_State* L);

            uint16_t getBits(lua_State* L);

            int pushBits(lua_State* L, uint16_t bits);

            int getBoundingBox(lua_State* L) const;

            int getMassData(lua_State* L) const;

            void throwIfFixtureNotValid() const;

            void throwIfShapeNotValid() const;

            // clang-format off
            ENUMMAP_DECLARE(b2Shapes, Shape::Type, b2Shape::Type,
                { SHAPE_CIRCLE,  b2Shape::e_circle  },
                { SHAPE_POLYGON, b2Shape::e_polygon },
                { SHAPE_EDGE,    b2Shape::e_edge    },
                { SHAPE_CHAIN,   b2Shape::e_chain   }
            );
            // clang-format on

          protected:
            b2Shape* shape;
            bool own;

            Shape::Type shapeType;
            Body* body;
            b2Fixture* fixture;
            Reference* ref = nullptr;
        };
    } // namespace box2d
} // namespace love
