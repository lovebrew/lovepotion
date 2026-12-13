#pragma once

#include "common/Object.hpp"
#include "common/luax.hpp"
#include "common/math.hpp"
#include "modules/physics/Body.hpp"

#include "box2d/Box2D.h"

namespace love
{
    namespace box2d
    {
        class World;
        class Shape;

        class Body : public love::Body
        {
          public:
            friend class Joint;
            friend class DistanceJoint;
            friend class MouseJoint;
            friend class CircleShape;
            friend class PolygonShape;
            friend class Shape;

            b2Body* body;

            Body(World* world, b2Vec2 position, Type type);

            virtual ~Body();

            float getX();

            float getY();

            float getAngle();

            void getPosition(float& x, float& y);

            void getLinearVelocity(float& x, float& y);

            void getWorldCenter(float& x, float& y);

            void getLocalCenter(float& x, float& y);

            float getAngularVelocity() const;

            void getKinematicState(b2Vec2& pos, float& angle, b2Vec2& velocity, float& angleVeloctiy) const;

            float getMass() const;

            float getInertia() const;

            int getMassData(lua_State* L);

            bool hasCustomMassData() const
            {
                return this->hasCustomMass;
            }

            float getAngularDamping() const;

            float getLinearDamping() const;

            float getGravityScale() const;

            Type getType() const;

            void applyLinearImpulse(float jx, float jy, bool wake);

            void applyLinearImpulse(float jx, float jy, float rx, float ry, bool wake);

            void applyAngularImpulse(float impulse, bool wake);

            void applyTorque(float t, bool wake);

            void applyForce(float fx, float fy, float rx, float ry, bool wake);

            void applyForce(float fx, float fy, bool wake);

            void setX(float x);

            void setY(float y);

            void setLinearVelocity(float x, float y);

            void setAngle(float angle);

            void setAngularVelocity(float rotation);

            void setKinematicState(b2Vec2 pos, float a, b2Vec2 velocity, float angularVelocity);

            void setPosition(float x, float y);

            void resetMassData();

            void setMassData(float x, float y, float mass, float inertia);

            void setMass(float mass);

            void setInertia(float inertia);

            void setAngularDamping(float damping);

            void setLinearDamping(float damping);

            void setGravityScale(float scale);

            void setType(Type type);

            void getWorldPoint(float x, float y, float& x_o, float& y_o);

            void getWorldVector(float x, float y, float& x_o, float& y_o);

            int getWorldPoints(lua_State* L);

            void getLocalPoint(float x, float y, float& x_o, float& y_o);

            void getLocalVector(float x, float y, float& x_o, float& y_o);

            int getLocalPoints(lua_State* L);

            void getLinearVelocityFromWorldPoint(float x, float y, float& x_o, float& y_o);

            void getLinearVelocityFromLocalPoint(float x, float y, float& x_o, float& y_o);

            bool isBullet() const;

            void setBullet(bool bullet);

            bool isEnabled() const;

            bool isAwake() const;

            void setSleepingAllowed(bool allow);

            bool isSleepingAllowed() const;

            void setEnabled(bool enabled);

            void setAwake(bool awake);

            void setFixedRotation(bool fixed);

            bool isFixedRotation() const;

            bool isTouching(Body* other) const;

            World* getWorld() const;

            Shape* getShape() const;

            int getShapes(lua_State* L) const;

            int getJoints(lua_State* L) const;

            int getContacts(lua_State* L) const;

            void destroy();

            int setUserData(lua_State* L);

            int getUserData(lua_State* L);

          private:
            World* world;
            bool hasCustomMass;
            Reference* ref;
        };
    } // namespace box2d
} // namespace love
