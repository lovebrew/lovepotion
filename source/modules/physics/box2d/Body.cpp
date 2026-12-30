#include "common/Exception.hpp"
#include "common/luax.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Joint.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/Shape.hpp"
#include "modules/physics/box2d/wrap_Joint.hpp"
#include "modules/physics/box2d/wrap_Shape.hpp"

namespace love
{
    namespace box2d
    {
        Body::Body(World* world, b2Vec2 pos, Body::Type type) : world(world), hasCustomMass(false)
        {
            b2BodyDef definition {};
            definition.position         = Physics::scaleDown(pos);
            definition.userData.pointer = (uintptr_t)this;
            this->body                  = world->world->CreateBody(&definition);

            this->retain();
            this->setType(type);
        }

        Body::~Body()
        {
            if (this->ref)
                delete this->ref;
        }

        float Body::getX()
        {
            return Physics::scaleUp(this->body->GetPosition().x);
        }

        float Body::getY()
        {
            return Physics::scaleUp(this->body->GetPosition().y);
        }

        void Body::getPosition(float& x, float& y)
        {
            auto v = Physics::scaleUp(this->body->GetPosition());
            x      = v.x;
            y      = v.y;
        }

        void Body::getLinearVelocity(float& x, float& y)
        {
            auto v = Physics::scaleUp(this->body->GetLinearVelocity());
            x      = v.x;
            y      = v.y;
        }

        float Body::getAngle()
        {
            return this->body->GetAngle();
        }

        void Body::getWorldCenter(float& x, float& y)
        {
            auto v = Physics::scaleUp(this->body->GetWorldCenter());
            x      = v.x;
            y      = v.y;
        }

        void Body::getLocalCenter(float& x, float& y)
        {
            auto v = Physics::scaleUp(this->body->GetLocalCenter());
            x      = v.x;
            y      = v.y;
        }

        float Body::getAngularVelocity() const
        {
            return this->body->GetAngularVelocity();
        }

        void Body::getKinematicState(b2Vec2& pos, float& angle, b2Vec2& velocity, float& angleVeloctiy) const
        {
            pos           = Physics::scaleUp(this->body->GetPosition());
            angle         = this->body->GetAngle();
            velocity      = Physics::scaleUp(this->body->GetLinearVelocity());
            angleVeloctiy = this->body->GetAngularVelocity();
        }

        float Body::getMass() const
        {
            return this->body->GetMass();
        }

        float Body::getInertia() const
        {
            return Physics::scaleUp(Physics::scaleUp(this->body->GetInertia()));
        }

        int Body::getMassData(lua_State* L)
        {
            b2MassData data {};
            this->body->GetMassData(&data);
            auto center = Physics::scaleUp(data.center);

            lua_pushnumber(L, center.x);
            lua_pushnumber(L, center.y);
            lua_pushnumber(L, data.mass);
            lua_pushnumber(L, Physics::scaleUp(Physics::scaleUp(data.I)));

            return 4;
        }

        float Body::getAngularDamping() const
        {
            return this->body->GetAngularDamping();
        }

        float Body::getLinearDamping() const
        {
            return this->body->GetLinearDamping();
        }

        float Body::getGravityScale() const
        {
            return this->body->GetGravityScale();
        }

        Body::Type Body::getType() const
        {
            switch (body->GetType())
            {
                case b2_staticBody:
                    return BODY_STATIC;
                    break;
                case b2_dynamicBody:
                    return BODY_DYNAMIC;
                    break;
                case b2_kinematicBody:
                    return BODY_KINEMATIC;
                    break;
                default:
                    return BODY_INVALID;
                    break;
            }
        }

        void Body::applyLinearImpulse(float jx, float jy, bool wake)
        {
            auto impulse = Physics::scaleDown(b2Vec2(jx, jy));
            this->body->ApplyLinearImpulse(impulse, this->body->GetWorldCenter(), wake);
        }

        void Body::applyLinearImpulse(float jx, float jy, float rx, float ry, bool wake)
        {
            auto impulse = Physics::scaleDown(b2Vec2(jx, jy));
            auto point   = Physics::scaleDown(b2Vec2(rx, ry));
            this->body->ApplyLinearImpulse(impulse, point, wake);
        }

        void Body::applyAngularImpulse(float impulse, bool wake)
        {
            auto _impulse = Physics::scaleDown(Physics::scaleDown(impulse));
            this->body->ApplyAngularImpulse(_impulse, wake);
        }

        void Body::applyTorque(float t, bool wake)
        {
            this->body->ApplyTorque(Physics::scaleDown(Physics::scaleDown(t)), wake);
        }

        void Body::applyForce(float fx, float fy, float rx, float ry, bool wake)
        {
            auto force = Physics::scaleDown(b2Vec2(fx, fy));
            auto point = Physics::scaleDown(b2Vec2(rx, ry));
            this->body->ApplyForce(force, point, wake);
        }

        void Body::applyForce(float fx, float fy, bool wake)
        {
            this->body->ApplyForceToCenter(Physics::scaleDown(b2Vec2(fx, fy)), wake);
        }

        void Body::setX(float x)
        {
            auto position = Physics::scaleDown(b2Vec2(x, this->getY()));
            this->body->SetTransform(position, this->getAngle());
        }

        void Body::setY(float y)
        {
            auto position = Physics::scaleDown(b2Vec2(this->getX(), y));
            this->body->SetTransform(position, this->getAngle());
        }

        void Body::setLinearVelocity(float x, float y)
        {
            this->body->SetLinearVelocity(Physics::scaleDown(b2Vec2(x, y)));
        }

        void Body::setAngle(float angle)
        {
            this->body->SetTransform(this->body->GetPosition(), angle);
        }

        void Body::setAngularVelocity(float rotation)
        {
            this->body->SetAngularVelocity(rotation);
        }

        void Body::setKinematicState(b2Vec2 pos, float a, b2Vec2 velocity, float angularVelocity)
        {
            this->body->SetTransform(Physics::scaleDown(pos), a);
            this->body->SetLinearVelocity(Physics::scaleDown(velocity));
            this->body->SetAngularVelocity(angularVelocity);
        }

        void Body::setPosition(float x, float y)
        {
            this->body->SetTransform(Physics::scaleDown(b2Vec2(x, y)), this->body->GetAngle());
        }

        void Body::setAngularDamping(float damping)
        {
            this->body->SetAngularDamping(damping);
        }

        void Body::setLinearDamping(float damping)
        {
            this->body->SetLinearDamping(damping);
        }

        void Body::resetMassData()
        {
            this->body->ResetMassData();
            this->hasCustomMass = false;
        }

        void Body::setMassData(float x, float y, float mass, float inertia)
        {
            b2MassData data {};
            data.center = Physics::scaleDown(b2Vec2(x, y));
            data.mass   = mass;
            data.I      = Physics::scaleDown(Physics::scaleDown(inertia));
            this->body->SetMassData(&data);
            this->hasCustomMass = true;
        }

        void Body::setMass(float mass)
        {
            b2MassData data {};
            this->body->GetMassData(&data);
            data.mass = mass;
            this->body->SetMassData(&data);
            this->hasCustomMass = true;
        }

        void Body::setInertia(float inertia)
        {
            b2MassData data {};
            data.center = this->body->GetLocalCenter();
            data.mass   = this->body->GetMass();
            data.I      = Physics::scaleDown(Physics::scaleDown(inertia));
            this->body->SetMassData(&data);
            this->hasCustomMass = true;
        }

        void Body::setGravityScale(float scale)
        {
            this->body->SetGravityScale(scale);
        }

        void Body::setType(Body::Type type)
        {
            switch (type)
            {
                case Body::BODY_STATIC:
                    this->body->SetType(b2_staticBody);
                    break;
                case Body::BODY_DYNAMIC:
                    this->body->SetType(b2_dynamicBody);
                    break;
                case Body::BODY_KINEMATIC:
                    this->body->SetType(b2_kinematicBody);
                    break;
                default:
                    break;
            }
        }

        void Body::getWorldPoint(float x, float y, float& x_o, float& y_o)
        {
            auto localPoint = Physics::scaleDown(b2Vec2(x, y));
            auto v          = Physics::scaleUp(this->body->GetWorldPoint(localPoint));
            x_o             = v.x;
            y_o             = v.y;
        }

        void Body::getWorldVector(float x, float y, float& x_o, float& y_o)
        {
            auto localPoint = Physics::scaleDown(b2Vec2(x, y));
            auto v          = Physics::scaleUp(this->body->GetWorldVector(localPoint));
            x_o             = v.x;
            y_o             = v.y;
        }

        int Body::getWorldPoints(lua_State* L)
        {
            int argc  = lua_gettop(L);
            int count = (int)argc / 2;

            luax_assert_argc(L, 2);

            for (int i = 0; i < count; i++)
            {
                float x = lua_tonumber(L, 1);
                float y = lua_tonumber(L, 2);

                lua_remove(L, 1);
                lua_remove(L, 1);

                auto local = Physics::scaleDown(b2Vec2(x, y));
                auto point = Physics::scaleUp(this->body->GetWorldPoint(local));

                lua_pushnumber(L, point.x);
                lua_pushnumber(L, point.y);
            }

            return argc;
        }

        void Body::getLocalPoint(float x, float y, float& x_o, float& y_o)
        {
            auto world = Physics::scaleDown(b2Vec2(x, y));
            auto v     = Physics::scaleUp(this->body->GetLocalPoint(world));
            x_o        = v.x;
            y_o        = v.y;
        }

        void Body::getLocalVector(float x, float y, float& x_o, float& y_o)
        {
            auto world = Physics::scaleDown(b2Vec2(x, y));
            auto v     = Physics::scaleUp(this->body->GetLocalVector(world));
            x_o        = v.x;
            y_o        = v.y;
        }

        int Body::getLocalPoints(lua_State* L)
        {
            int argc  = lua_gettop(L);
            int count = (int)argc / 2;

            luax_assert_argc(L, 2);

            for (int i = 0; i < count; i++)
            {
                float x = lua_tonumber(L, 1);
                float y = lua_tonumber(L, 2);

                lua_remove(L, 1);
                lua_remove(L, 2);

                auto world = Physics::scaleDown(b2Vec2(x, y));
                auto point = Physics::scaleUp(this->body->GetLocalPoint(world));

                lua_pushnumber(L, point.x);
                lua_pushnumber(L, point.y);
            }

            return argc;
        }

        void Body::getLinearVelocityFromWorldPoint(float x, float y, float& x_o, float& y_o)
        {
            auto world = Physics::scaleDown(b2Vec2(x, y));
            auto v     = Physics::scaleUp(this->body->GetLinearVelocityFromWorldPoint(world));
            x_o        = v.x;
            y_o        = v.y;
        }

        void Body::getLinearVelocityFromLocalPoint(float x, float y, float& x_o, float& y_o)
        {
            auto local = Physics::scaleDown(b2Vec2(x, y));
            auto v     = Physics::scaleUp(this->body->GetLinearVelocityFromLocalPoint(local));
            x_o        = v.x;
            y_o        = v.y;
        }

        bool Body::isBullet() const
        {
            return this->body->IsBullet();
        }

        void Body::setBullet(bool bullet)
        {
            this->body->SetBullet(bullet);
        }

        bool Body::isEnabled() const
        {
            return this->body->IsEnabled();
        }

        bool Body::isAwake() const
        {
            return this->body->IsAwake();
        }

        void Body::setSleepingAllowed(bool allow)
        {
            this->body->SetSleepingAllowed(allow);
        }

        bool Body::isSleepingAllowed() const
        {
            return this->body->IsSleepingAllowed();
        }

        void Body::setEnabled(bool enabled)
        {
            this->body->SetEnabled(enabled);
        }

        void Body::setAwake(bool awake)
        {
            this->body->SetAwake(awake);
        }

        void Body::setFixedRotation(bool fixed)
        {
            this->body->SetFixedRotation(fixed);
        }

        bool Body::isFixedRotation() const
        {
            return this->body->IsFixedRotation();
        }

        bool Body::isTouching(Body* other) const
        {
            const auto* contacts = this->body->GetContactList();
            auto* otherBody      = other->body;

            while (contacts != nullptr)
            {
                if (contacts->other == otherBody && contacts->contact != nullptr &&
                    contacts->contact->IsTouching())
                {
                    return true;
                }

                contacts = contacts->next;
            }

            return false;
        }

        World* Body::getWorld() const
        {
            return this->world;
        }

        Shape* Body::getShape() const
        {
            auto* fixtures = this->body->GetFixtureList();
            if (fixtures == nullptr)
                return nullptr;

            auto* shape = (Shape*)(fixtures->GetUserData().pointer);
            if (!shape)
                throw love::Exception("A Shape has escaped Memoizer!");

            return shape;
        }

        int Body::getShapes(lua_State* L) const
        {
            lua_newtable(L);
            auto* fixtures = this->body->GetFixtureList();
            int index      = 1;

            do
            {
                if (!fixtures)
                    break;

                auto* shape = (Shape*)(fixtures->GetUserData().pointer);
                if (!shape)
                    throw love::Exception("A Shape has escaped Memoizer!");

                luax_pushshape(L, shape);
                lua_rawseti(L, -2, index);
                index++;
            } while ((fixtures = fixtures->GetNext()));

            return 1;
        }

        int Body::getJoints(lua_State* L) const
        {
            lua_newtable(L);
            const auto* joints = body->GetJointList();
            int index          = 1;

            do
            {
                if (!joints)
                    break;

                auto* joint = (Joint*)(joints->joint->GetUserData().pointer);
                if (!joint)
                    throw love::Exception("A joint has escaped Memoizer!");

                luax_pushjoint(L, joint);
                lua_rawseti(L, -2, index);
                index++;
            } while ((joints = joints->next));

            return 1;
        }

        int Body::getContacts(lua_State* L) const
        {
            lua_newtable(L);
            const b2ContactEdge* contacts = body->GetContactList();
            int index                     = 1;

            do
            {
                if (!contacts)
                    break;

                auto* contact = (Contact*)world->findObject(contacts->contact);
                if (!contact)
                    contact = new Contact(world, contacts->contact);
                else
                    contact->retain();

                luax_pushtype(L, contact);
                contact->release();
                lua_rawseti(L, -2, index);
                index++;
            } while ((contacts = contacts->next));

            return 1;
        }

        void Body::destroy()
        {
            if (this->world->world->IsLocked())
            {
                this->retain();
                this->world->destructBodies.push_back(this);
                return;
            }

            this->world->world->DestroyBody(this->body);
            this->body = nullptr;

            if (this->ref)
                this->ref->unref();

            this->release();
        }

        int Body::setUserData(lua_State* L)
        {
            luax_assert_argc(L, 1, 1);

            if (!this->ref)
                this->ref = new Reference();

            this->ref->ref(L);
            return 0;
        }

        int Body::getUserData(lua_State* L)
        {
            if (this->ref != nullptr)
                this->ref->push(L);
            else
                lua_pushnil(L);

            return 1;
        }
    } // namespace box2d
} // namespace love
