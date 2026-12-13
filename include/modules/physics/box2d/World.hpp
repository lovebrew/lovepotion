#pragma once

#include "common/Object.hpp"
#include "common/Reference.hpp"
#include "common/luax.hpp"

#include <unordered_map>
#include <vector>

#include <box2d/Box2D.h>

namespace love
{
    namespace box2d
    {
        class Contact;
        class Body;
        class Shape;
        class Joint;

        class World : public Object,
                      public b2ContactListener,
                      public b2ContactFilter,
                      public b2DestructionListener
        {
          public:
            friend class Joint;
            friend class DistanceJoint;
            friend class MouseJoint;
            friend class Body;
            friend class Shape;

            static Type type;

            class ContactCallback
            {
              public:
                Reference* ref;
                lua_State* L;
                World* world;

                ContactCallback(World* world);
                ~ContactCallback();

                void process(b2Contact* contact, const b2ContactImpulse* impulse = NULL);
            };

            class ContactFilter
            {
              public:
                Reference* ref;
                lua_State* L;

                ContactFilter();
                ~ContactFilter();

                bool process(Shape* a, Shape* b);
            };

            class QueryCallback : public b2QueryCallback
            {
              public:
                QueryCallback(lua_State* L, int index);
                virtual ~QueryCallback();
                bool ReportFixture(b2Fixture* fixture) override;

              private:
                lua_State* L;
                int funcIndex;
                int userArgs;
            };

            class CollectCallback : public b2QueryCallback
            {
              public:
                CollectCallback(uint16_t mask, lua_State* L);
                virtual ~CollectCallback();
                bool ReportFixture(b2Fixture* fixture) override;

              private:
                uint16_t mask;
                lua_State* L;
                int i = 1;
            };

            class RayCastCallback : public b2RayCastCallback
            {
              public:
                RayCastCallback(lua_State* L, int index);
                virtual ~RayCastCallback();
                float ReportFixture(b2Fixture* fixture, const b2Vec2& point, const b2Vec2& normal,
                                    float fraction) override;

              private:
                lua_State* L;
                int funcIndex;
                int userArgs;
            };

            class RayCastOneCallback : public b2RayCastCallback
            {
              public:
                RayCastOneCallback(uint16_t mask, bool any);
                virtual ~RayCastOneCallback() {};
                float ReportFixture(b2Fixture* fixture, const b2Vec2& point, const b2Vec2& normal,
                                    float fraction) override;

                b2Fixture* hitFixture;
                b2Vec2 hitPoint;
                b2Vec2 hitNormal;
                float hitFraction;

              private:
                uint16_t mask;
                bool any;
            };

            World();
            World(b2Vec2 gravity, bool sleep);

            virtual ~World();

            void update(float dt);
            void update(float dt, int velocityIterations, int positionIterations);

            void BeginContact(b2Contact* contact);
            void EndContact(b2Contact* contact);
            void PreSolve(b2Contact* contact, const b2Manifold* oldManifold);
            void PostSolve(b2Contact* contact, const b2ContactImpulse* impulse);

            bool ShouldCollide(b2Fixture* first, b2Fixture* second);

            void SayGoodbye(b2Fixture* fixture);
            void SayGoodbye(b2Joint* joint);

            bool isValid() const;

            int setCallbacks(lua_State* L);
            int getCallbacks(lua_State* L);

            void setCallbacksL(lua_State* L);

            int setContactFilter(lua_State* L);
            int getContactFilter(lua_State* L);

            void setGravity(float x, float y);

            int getGravity(lua_State* L);

            void translateOrigin(float x, float y);

            void setSleepingAllowed(bool allow);

            bool isSleepingAllowed() const;

            bool isLocked() const;

            int getBodyCount() const;

            int getJointCount() const;

            int getContactCount() const;

            int getBodies(lua_State* L) const;

            int getJoints(lua_State* L) const;

            int getContacts(lua_State* L);

            b2Body* getGroundBody() const;

            int queryShapesInArea(lua_State* L);

            int getShapesInArea(lua_State* L);

            int rayCast(lua_State* L);

            int rayCastAny(lua_State* L);

            int rayCastClosest(lua_State* L);

            void destroy();

            void registerObject(void* b2Object, Object* object);
            void unregisterObject(void* b2Object);
            Object* findObject(void* b2Object) const;

          private:
            b2World* world;
            b2Body* groundBody;

            std::vector<Body*> destructBodies;
            std::vector<Shape*> destructShapes;
            std::vector<Joint*> destructJoints;
            bool destructWorld;

            ContactCallback begin, end, presolve, postsolve;
            ContactFilter filter;
            std::unordered_map<void*, Object*> box2dObjectMap;
        };
    } // namespace box2d
} // namespace love
