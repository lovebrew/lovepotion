#pragma once

#include "common/Object.hpp"
#include "common/luax.hpp"

#include "modules/physics/box2d/World.hpp"

#include <box2d/Box2D.h>
#include <box2d/b2_contact.h>

namespace love
{
    namespace box2d
    {
        class World;

        class Contact : public Object
        {
          public:
            friend class World;
            friend class World::ContactCallback;

            static Type type;

            Contact(World* world, b2Contact* contact);

            virtual ~Contact();

            void invalidate();

            bool isValid();

            int getPositions(lua_State* L);

            int getNormal(lua_State* L);

            float getFriction() const;

            float getRestitution() const;

            bool isEnabled() const;

            bool isTouching() const;

            void setFriction(float friction);

            void setRestitution(float restitution);

            void setEnabled(bool enabled);

            void resetFriction();

            void resetRestitution();

            void setTangentSpeed(float speed);

            float getTangentSpeed() const;

            void getChildren(int& childA, int& childB);

            void getShapes(Shape*& a, Shape*& b);

          private:
            b2Contact* contact;
            World* world;
        };
    } // namespace box2d
} // namespace love
