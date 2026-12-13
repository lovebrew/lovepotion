#include "modules/physics/box2d/Contact.hpp"
#include "common/Exception.hpp"
#include "common/luax.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"
#include <lua.h>

namespace love
{
    namespace box2d
    {
        Type Contact::type("Contact", &Object::type);

        Contact::Contact(World* world, b2Contact* contact) : contact(contact), world(world)
        {
            world->registerObject(contact, this);
        }

        Contact::~Contact()
        {
            this->invalidate();
        }

        void Contact::invalidate()
        {
            if (this->contact != nullptr)
            {
                this->world->unregisterObject(this->contact);
                this->contact = nullptr;
            }
        }

        bool Contact::isValid()
        {
            return this->contact != nullptr;
        }

        int Contact::getPositions(lua_State* L)
        {
            luax_assert_argc(L, 1, 1);

            b2WorldManifold manifold {};
            this->contact->GetWorldManifold(&manifold);

            int points = this->contact->GetManifold()->pointCount;

            for (int i = 0; i < points; i++)
            {
                auto position = Physics::scaleUp(manifold.points[i]);
                lua_pushnumber(L, position.x);
                lua_pushnumber(L, position.y);
            }

            return points * 2;
        }

        int Contact::getNormal(lua_State* L)
        {
            luax_assert_argc(L, 1, 1);

            b2WorldManifold manifold {};
            this->contact->GetWorldManifold(&manifold);

            lua_pushnumber(L, manifold.normal.x);
            lua_pushnumber(L, manifold.normal.y);

            return 2;
        }

        float Contact::getFriction() const
        {
            return this->contact->GetFriction();
        }

        float Contact::getRestitution() const
        {
            return this->contact->GetRestitution();
        }

        bool Contact::isEnabled() const
        {
            return this->contact->IsEnabled();
        }

        bool Contact::isTouching() const
        {
            return this->contact->IsTouching();
        }

        void Contact::setFriction(float friction)
        {
            this->contact->SetFriction(friction);
        }

        void Contact::setRestitution(float restitution)
        {
            this->contact->SetRestitution(restitution);
        }

        void Contact::setEnabled(bool enabled)
        {
            this->contact->SetEnabled(enabled);
        }

        void Contact::resetFriction()
        {
            this->contact->ResetFriction();
        }

        void Contact::resetRestitution()
        {
            this->contact->ResetRestitution();
        }

        float Contact::getTangentSpeed() const
        {
            return this->contact->GetTangentSpeed();
        }

        void Contact::setTangentSpeed(float speed)
        {
            this->contact->SetTangentSpeed(speed);
        }

        void Contact::getChildren(int& childA, int& childB)
        {
            childA = this->contact->GetChildIndexA();
            childB = this->contact->GetChildIndexB();
        }

        void Contact::getShapes(Shape*& a, Shape*& b)
        {
            a = (Shape*)(this->contact->GetFixtureA()->GetUserData().pointer);
            b = (Shape*)(this->contact->GetFixtureB()->GetUserData().pointer);

            if (!a || !b)
                throw love::Exception("A Shape has escaped Memoizer!");
        }
    } // namespace box2d
} // namespace love
