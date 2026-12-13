#include "modules/physics/box2d/World.hpp"

#include "common/Exception.hpp"
#include "common/Reference.hpp"

#include "common/luax.hpp"
#include "modules/physics/box2d/Contact.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/Shape.hpp"
#include "modules/physics/box2d/wrap_Joint.hpp"
#include "modules/physics/box2d/wrap_Shape.hpp"

namespace love
{
    namespace box2d
    {
        Type World::type("World", &Object::type);

        World::ContactCallback::ContactCallback(World* world) : ref(nullptr), L(nullptr), world(world)
        {}

        World::ContactCallback::~ContactCallback()
        {
            if (this->ref != nullptr)
                delete this->ref;
        }

        void World::ContactCallback::process(b2Contact* contact, const b2ContactImpulse* impulse)
        {
            if (this->ref != nullptr && this->L != nullptr)
            {
                this->ref->push(L);

                {
                    Shape* a = (Shape*)(contact->GetFixtureA()->GetUserData().pointer);
                    if (a != nullptr)
                        luax_pushshape(L, a);
                    else
                        throw love::Exception("A Shape has escaped Memoizer!");
                }

                {
                    Shape* b = (Shape*)(contact->GetFixtureB()->GetUserData().pointer);
                    if (b != nullptr)
                        luax_pushshape(L, b);
                    else
                        throw love::Exception("A Shape has escaped Memoizer!");
                }

                auto* contactObject = (Contact*)this->world->findObject(contact);
                if (!contactObject)
                    contactObject = new Contact(this->world, contact);
                else
                    contactObject->retain();

                luax_pushtype(L, contactObject);
                contactObject->release();

                int args = 3;
                if (impulse)
                {
                    for (int c = 0; c < impulse->count; c++)
                    {
                        lua_pushnumber(L, Physics::scaleUp(impulse->normalImpulses[c]));
                        lua_pushnumber(L, Physics::scaleUp(impulse->tangentImpulses[c]));
                        args += 2;
                    }
                }
                lua_call(L, args, 0);
            }
        }

        World::ContactFilter::ContactFilter() : ref(nullptr), L(nullptr)
        {}

        World::ContactFilter::~ContactFilter()
        {
            if (this->ref != nullptr)
                delete this->ref;
        }

        bool World::ContactFilter::process(Shape* a, Shape* b)
        {
            if (this->ref != nullptr && L != nullptr)
            {
                this->ref->push(L);
                luax_pushshape(L, a);
                luax_pushshape(L, b);
                lua_call(L, 2, 1);
                return luax_toboolean(L, -1);
            }

            return true;
        }

        World::QueryCallback::QueryCallback(lua_State* L, int index) : L(L), funcIndex(index)
        {
            luaL_checktype(L, funcIndex, LUA_TFUNCTION);
            this->userArgs = lua_gettop(L) - funcIndex;
        }

        World::QueryCallback::~QueryCallback()
        {}

        bool World::QueryCallback::ReportFixture(b2Fixture* fixture)
        {
            if (L != nullptr)
            {
                lua_pushvalue(L, this->funcIndex);

                auto* shape = (Shape*)(fixture->GetUserData().pointer);
                if (!shape)
                    throw love::Exception("A Shape has escaped Memoizer");

                luax_pushshape(L, shape);
                for (int index = 1; index <= this->userArgs; index++)
                    lua_pushvalue(L, this->funcIndex + index);
                lua_call(L, 1 + this->userArgs, 1);
                bool cont = luax_toboolean(L, -1);
                lua_pop(L, 1);
                return cont;
            }

            return true;
        }

        World::CollectCallback::CollectCallback(uint16_t mask, lua_State* L) : mask(mask), L(L)
        {
            lua_newtable(L);
        }

        World::CollectCallback::~CollectCallback()
        {}

        bool World::CollectCallback::ReportFixture(b2Fixture* fixture)
        {
            if (this->mask != 0xFFFF && (this->mask & fixture->GetFilterData().categoryBits) == 0)
                return true;

            Shape* shape = (Shape*)(fixture->GetUserData().pointer);
            if (!shape)
                throw love::Exception("A Shape has escaped Memoizer!");

            luax_pushshape(L, shape);
            lua_rawseti(L, -2, i);
            i++;
            return true;
        }

        World::RayCastCallback::RayCastCallback(lua_State* L, int idx) : L(L), funcIndex(idx)
        {
            luaL_checktype(L, this->funcIndex, LUA_TFUNCTION);
            this->userArgs = lua_gettop(L) - this->funcIndex;
        }

        World::RayCastCallback::~RayCastCallback()
        {}

        float World::RayCastCallback::ReportFixture(b2Fixture* fixture, const b2Vec2& point,
                                                    const b2Vec2& normal, float fraction)
        {
            if (L != nullptr)
            {
                lua_pushvalue(L, this->funcIndex);

                Shape* shape = (Shape*)(fixture->GetUserData().pointer);
                if (!shape)
                    throw love::Exception("A Shape has escaped Memoizer!");
                luax_pushshape(L, shape);

                b2Vec2 scaledPoint = Physics::scaleUp(point);
                lua_pushnumber(L, scaledPoint.x);
                lua_pushnumber(L, scaledPoint.y);
                lua_pushnumber(L, normal.x);
                lua_pushnumber(L, normal.y);
                lua_pushnumber(L, fraction);

                for (int i = 1; i <= this->userArgs; i++)
                    lua_pushvalue(L, this->funcIndex + i);
                lua_call(L, 6 + this->userArgs, 1);

                if (!lua_isnumber(L, -1))
                    luaL_error(L, "Raycast callback didn't return a number!");

                float fraction = (float)lua_tonumber(L, -1);
                lua_pop(L, 1);

                return fraction;
            }

            return 0;
        }

        World::RayCastOneCallback::RayCastOneCallback(uint16_t mask, bool any) :
            hitFixture(nullptr),
            hitPoint(),
            hitNormal(),
            hitFraction(1.0f),
            mask(mask),
            any(any)
        {}

        float World::RayCastOneCallback::ReportFixture(b2Fixture* fixture, const b2Vec2& point,
                                                       const b2Vec2& normal, float fraction)
        {
            if (this->mask != 0xFFFF && (this->mask & fixture->GetFilterData().categoryBits) == 0)
                return -1;

            hitFixture  = fixture;
            hitPoint    = point;
            hitNormal   = normal;
            hitFraction = fraction;

            return any ? 0 : fraction;
        }

        void World::SayGoodbye(b2Fixture* fixture)
        {
            auto* shape = (Shape*)(fixture->GetUserData().pointer);
            if (shape)
                shape->destroy(true);
        }

        void World::SayGoodbye(b2Joint* joint)
        {
            auto* _joint = (Joint*)(joint->GetUserData().pointer);
            if (_joint)
                _joint->destroyJoint(true);
        }

        World::World() :
            world(nullptr),
            destructWorld(false),
            begin(this),
            end(this),
            presolve(this),
            postsolve(this)
        {
            this->world = new b2World(b2Vec2(0, 0));
            this->world->SetAllowSleeping(true);
            this->world->SetContactListener(this);
            this->world->SetContactFilter(this);
            this->world->SetDestructionListener(this);

            b2BodyDef definition {};
            this->groundBody = this->world->CreateBody(&definition);
            this->registerObject(this->world, this);
        }

        World::World(b2Vec2 gravity, bool sleep) :
            world(nullptr),
            destructWorld(false),
            begin(this),
            end(this),
            presolve(this),
            postsolve(this)
        {
            this->world = new b2World(Physics::scaleDown(gravity));
            this->world->SetAllowSleeping(sleep);

            this->world->SetContactListener(this);
            this->world->SetContactFilter(this);
            this->world->SetDestructionListener(this);

            b2BodyDef definition {};
            this->groundBody = this->world->CreateBody(&definition);
            this->registerObject(this->world, this);
        }

        World::~World()
        {
            this->destroy();
        }

        void World::update(float dt)
        {
            this->update(dt, 8, 3);
        }

        void World::update(float dt, int velocityIterations, int positionIterations)
        {
            this->world->Step(dt, velocityIterations, positionIterations);

            for (Body* b : this->destructBodies)
            {
                if (b->body != nullptr)
                    b->destroy();
                b->release();
            }

            for (Shape* s : this->destructShapes)
            {
                if (s->isValid())
                    s->destroy();
                s->release();
            }

            for (Joint* j : this->destructJoints)
            {
                if (j->isValid())
                    j->destroyJoint();
                j->release();
            }
            destructBodies.clear();
            destructShapes.clear();
            destructJoints.clear();

            if (this->destructWorld)
                this->destroy();
        }

        void World::BeginContact(b2Contact* contact)
        {
            this->begin.process(contact);
        }

        void World::EndContact(b2Contact* contact)
        {
            this->end.process(contact);

            auto* c = (Contact*)this->findObject(contact);
            if (c != nullptr)
                c->invalidate();
        }

        void World::PreSolve(b2Contact* contact, const b2Manifold* oldManifold)
        {
            B2_NOT_USED(oldManifold);
            this->presolve.process(contact);
        }

        void World::PostSolve(b2Contact* contact, const b2ContactImpulse* impulse)
        {
            this->postsolve.process(contact, impulse);
        }

        bool World::ShouldCollide(b2Fixture* first, b2Fixture* second)
        {
            const b2Filter& filterA = first->GetFilterData();
            const b2Filter& filterB = second->GetFilterData();

            if (filterA.groupIndex != 0 && filterA.groupIndex == filterB.groupIndex)
                return filterA.groupIndex > 0;

            if ((filterA.maskBits & filterB.categoryBits) == 0 ||
                (filterA.categoryBits & filterB.maskBits) == 0)
                return false;

            // Shapes should be memoized, if we created them
            Shape* a = (Shape*)(first->GetUserData().pointer);
            Shape* b = (Shape*)(second->GetUserData().pointer);
            if (!a || !b)
                throw love::Exception("A Shape has escaped Memoizer!");

            return filter.process(a, b);
        }

        bool World::isValid() const
        {
            return this->world != nullptr;
        }

        int World::setCallbacks(lua_State* L)
        {
            int argc = lua_gettop(L);

            for (int index = 1; index <= 4; index++)
            {
                if (!lua_isnoneornil(L, index))
                    luaL_checktype(L, index, LUA_TFUNCTION);
            }

            delete this->begin.ref;
            this->begin.ref = nullptr;

            delete this->end.ref;
            this->end.ref = nullptr;

            delete this->presolve.ref;
            this->presolve.ref = nullptr;

            delete this->postsolve.ref;
            this->postsolve.ref = nullptr;

            if (argc >= 1)
            {
                lua_pushvalue(L, 1);
                this->begin.ref = luax_refif(L, LUA_TFUNCTION);
                this->begin.L   = L;
            }

            if (argc >= 2)
            {
                lua_pushvalue(L, 2);
                this->end.ref = luax_refif(L, LUA_TFUNCTION);
                this->end.L   = L;
            }

            if (argc >= 3)
            {
                lua_pushvalue(L, 3);
                this->presolve.ref = luax_refif(L, LUA_TFUNCTION);
                this->presolve.L   = L;
            }

            if (argc >= 4)
            {
                lua_pushvalue(L, 4);
                this->postsolve.ref = luax_refif(L, LUA_TFUNCTION);
                this->postsolve.L   = L;
            }

            return 0;
        }

        int World::getCallbacks(lua_State* L)
        {
            this->begin.ref ? this->begin.ref->push(L) : lua_pushnil(L);
            this->end.ref ? this->end.ref->push(L) : lua_pushnil(L);
            this->presolve.ref ? this->presolve.ref->push(L) : lua_pushnil(L);
            this->postsolve.ref ? this->postsolve.ref->push(L) : lua_pushnil(L);
            return 4;
        }

        void World::setCallbacksL(lua_State* L)
        {
            this->begin.L = this->end.L = this->presolve.L = this->postsolve.L = this->filter.L = L;
        }

        int World::setContactFilter(lua_State* L)
        {
            if (!lua_isnoneornil(L, 1))
                luaL_checktype(L, 1, LUA_TFUNCTION);

            if (this->filter.ref)
                delete this->filter.ref;

            this->filter.ref = luax_refif(L, LUA_TFUNCTION);
            this->filter.L   = L;
            return 0;
        }

        int World::getContactFilter(lua_State* L)
        {
            this->filter.ref ? this->filter.ref->push(L) : lua_pushnil(L);
            return 1;
        }

        void World::setGravity(float x, float y)
        {
            this->world->SetGravity(Physics::scaleDown(b2Vec2(x, y)));
        }

        int World::getGravity(lua_State* L)
        {
            b2Vec2 v = Physics::scaleUp(this->world->GetGravity());
            lua_pushnumber(L, v.x);
            lua_pushnumber(L, v.y);
            return 2;
        }

        void World::translateOrigin(float x, float y)
        {
            this->world->ShiftOrigin(Physics::scaleDown(b2Vec2(x, y)));
        }

        void World::setSleepingAllowed(bool allow)
        {
            this->world->SetAllowSleeping(allow);
        }

        bool World::isSleepingAllowed() const
        {
            return this->world->GetAllowSleeping();
        }

        bool World::isLocked() const
        {
            return this->world->IsLocked();
        }

        int World::getBodyCount() const
        {
            return this->world->GetBodyCount() - 1; // ignore the ground body
        }

        int World::getJointCount() const
        {
            return this->world->GetJointCount();
        }

        int World::getContactCount() const
        {
            return this->world->GetContactCount();
        }

        int World::getBodies(lua_State* L) const
        {
            lua_newtable(L);
            b2Body* bodies = this->world->GetBodyList();
            int index      = 1;

            do
            {
                if (!bodies)
                    break;

                if (bodies == groundBody)
                    continue;

                auto* body = (Body*)(bodies->GetUserData().pointer);
                if (!body)
                    throw love::Exception("A body has escaped Memoizer!");
                luax_pushtype(L, body);
                lua_rawseti(L, -2, index);
                index++;
            } while ((bodies = bodies->GetNext()));
            return 1;
        }

        int World::getJoints(lua_State* L) const
        {
            lua_newtable(L);
            b2Joint* joints = this->world->GetJointList();
            int index       = 1;

            do
            {
                if (!joints)
                    break;

                Joint* joint = (Joint*)(joints->GetUserData().pointer);
                if (!joint)
                    throw love::Exception("A joint has escaped Memoizer!");

                luax_pushjoint(L, joint);
                lua_rawseti(L, -2, index);
                index++;
            } while ((joints = joints->GetNext()));

            return 1;
        }

        int World::getContacts(lua_State* L)
        {
            lua_newtable(L);
            b2Contact* contacts = this->world->GetContactList();
            int index           = 1;

            do
            {
                if (!contacts)
                    break;

                Contact* contact = (Contact*)findObject(contacts);
                if (!contact)
                    contact = new Contact(this, contacts);
                else
                    contact->retain();
                luax_pushtype(L, contact);
                contact->release();
                lua_rawseti(L, -2, index);
                index++;
            } while ((contacts = contacts->GetNext()));

            return 1;
        }

        b2Body* World::getGroundBody() const
        {
            return this->groundBody;
        }

        int World::queryShapesInArea(lua_State* L)
        {
            b2AABB box {};
            float lx = (float)luaL_checknumber(L, 1);
            float ly = (float)luaL_checknumber(L, 2);
            float ux = (float)luaL_checknumber(L, 3);
            float uy = (float)luaL_checknumber(L, 4);

            box.lowerBound = Physics::scaleDown(b2Vec2(lx, ly));
            box.upperBound = Physics::scaleDown(b2Vec2(ux, uy));

            luaL_checktype(L, 5, LUA_TFUNCTION);
            QueryCallback query(L, 5);
            this->world->QueryAABB(&query, box);

            return 0;
        }

        int World::getShapesInArea(lua_State* L)
        {
            float lx                  = (float)luaL_checknumber(L, 1);
            float ly                  = (float)luaL_checknumber(L, 2);
            float ux                  = (float)luaL_checknumber(L, 3);
            float uy                  = (float)luaL_checknumber(L, 4);
            uint16_t categoryMaskBits = (uint16_t)luaL_optinteger(L, 5, 0xFFFF);

            b2AABB box {};
            box.lowerBound = Physics::scaleDown(b2Vec2(lx, ly));
            box.upperBound = Physics::scaleDown(b2Vec2(ux, uy));

            CollectCallback query(categoryMaskBits, L);
            this->world->QueryAABB(&query, box);

            return 1;
        }

        int World::rayCast(lua_State* L)
        {
            float x1 = (float)luaL_checknumber(L, 1);
            float y1 = (float)luaL_checknumber(L, 2);
            float x2 = (float)luaL_checknumber(L, 3);
            float y2 = (float)luaL_checknumber(L, 4);

            b2Vec2 v1 = Physics::scaleDown(b2Vec2(x1, y1));
            b2Vec2 v2 = Physics::scaleDown(b2Vec2(x2, y2));

            luaL_checktype(L, 5, LUA_TFUNCTION);
            RayCastCallback raycast(L, 5);
            this->world->RayCast(&raycast, v1, v2);

            return 0;
        }

        int World::rayCastAny(lua_State* L)
        {
            float x1                  = (float)luaL_checknumber(L, 1);
            float y1                  = (float)luaL_checknumber(L, 2);
            float x2                  = (float)luaL_checknumber(L, 3);
            float y2                  = (float)luaL_checknumber(L, 4);
            uint16_t categoryMaskBits = (uint16_t)luaL_optinteger(L, 5, 0xFFFF);

            b2Vec2 v1 = Physics::scaleDown(b2Vec2(x1, y1));
            b2Vec2 v2 = Physics::scaleDown(b2Vec2(x2, y2));

            RayCastOneCallback raycast(categoryMaskBits, true);
            this->world->RayCast(&raycast, v1, v2);

            if (raycast.hitFixture)
            {
                auto* shape = (Shape*)(raycast.hitFixture->GetUserData().pointer);
                if (shape == nullptr)
                    return luaL_error(L, "A Shape has escaped Memoizer!");
                luax_pushshape(L, shape);

                b2Vec2 hitPoint = Physics::scaleUp(raycast.hitPoint);
                lua_pushnumber(L, hitPoint.x);
                lua_pushnumber(L, hitPoint.y);
                lua_pushnumber(L, raycast.hitNormal.x);
                lua_pushnumber(L, raycast.hitNormal.y);
                lua_pushnumber(L, raycast.hitFraction);
                return 6;
            }

            return 0;
        }

        int World::rayCastClosest(lua_State* L)
        {
            float x1                = (float)luaL_checknumber(L, 1);
            float y1                = (float)luaL_checknumber(L, 2);
            float x2                = (float)luaL_checknumber(L, 3);
            float y2                = (float)luaL_checknumber(L, 4);
            uint16 categoryMaskBits = (uint16)luaL_optinteger(L, 5, 0xFFFF);

            b2Vec2 v1 = Physics::scaleDown(b2Vec2(x1, y1));
            b2Vec2 v2 = Physics::scaleDown(b2Vec2(x2, y2));

            RayCastOneCallback raycast(categoryMaskBits, false);
            this->world->RayCast(&raycast, v1, v2);

            if (raycast.hitFixture)
            {
                auto* shape = (Shape*)(raycast.hitFixture->GetUserData().pointer);
                if (shape == nullptr)
                    return luaL_error(L, "A Shape has escaped Memoizer!");
                luax_pushshape(L, shape);

                b2Vec2 hitPoint = Physics::scaleUp(raycast.hitPoint);
                lua_pushnumber(L, hitPoint.x);
                lua_pushnumber(L, hitPoint.y);
                lua_pushnumber(L, raycast.hitNormal.x);
                lua_pushnumber(L, raycast.hitNormal.y);
                lua_pushnumber(L, raycast.hitFraction);
                return 6;
            }

            return 0;
        }

        void World::destroy()
        {
            if (this->world == nullptr)
                return;

            if (this->world->IsLocked())
            {
                this->destructWorld = true;
                return;
            }

            if (this->begin.ref)
                this->begin.ref->unref();

            if (this->end.ref)
                this->end.ref->unref();

            if (this->presolve.ref)
                this->presolve.ref->unref();

            if (this->postsolve.ref)
                this->postsolve.ref->unref();

            if (this->filter.ref)
                this->filter.ref->unref();

            this->begin.ref = this->end.ref = this->presolve.ref = this->postsolve.ref = this->filter.ref =
                nullptr;

            // Cleaning up the world.
            b2Body* bodies = this->world->GetBodyList();

            while (bodies)
            {
                b2Body* t = bodies;
                bodies    = bodies->GetNext();

                if (t == this->groundBody)
                    continue;

                auto* body = (Body*)(t->GetUserData().pointer);
                if (!body)
                    throw love::Exception("A body has escaped Memoizer!");
                body->destroy();
            }

            this->world->DestroyBody(this->groundBody);
            this->unregisterObject(this->world);

            delete this->world;
            this->world = nullptr;
        }

        void World::registerObject(void* b2object, Object* object)
        {
            this->box2dObjectMap[b2object] = object;
        }

        void World::unregisterObject(void* b2object)
        {
            this->box2dObjectMap.erase(b2object);
        }

        Object* World::findObject(void* b2object) const
        {
            auto it = this->box2dObjectMap.find(b2object);
            if (it != this->box2dObjectMap.end())
                return it->second;
            else
                return nullptr;
        }
    } // namespace box2d
} // namespace love
