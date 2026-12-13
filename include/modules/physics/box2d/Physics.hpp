#pragma once

#include "common/Module.hpp"
#include "common/Vector.hpp"

#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Contact.hpp"
#include "modules/physics/box2d/Joint.hpp"
#include "modules/physics/box2d/Shape.hpp"
#include "modules/physics/box2d/World.hpp"
#include "modules/physics/box2d/joint/DistanceJoint.hpp"
#include "modules/physics/box2d/joint/FrictionJoint.hpp"
#include "modules/physics/box2d/joint/GearJoint.hpp"
#include "modules/physics/box2d/joint/MotorJoint.hpp"
#include "modules/physics/box2d/joint/MouseJoint.hpp"
#include "modules/physics/box2d/joint/PrismaticJoint.hpp"
#include "modules/physics/box2d/joint/PulleyJoint.hpp"
#include "modules/physics/box2d/joint/RevoluteJoint.hpp"
#include "modules/physics/box2d/joint/RopeJoint.hpp"
#include "modules/physics/box2d/joint/WeldJoint.hpp"
#include "modules/physics/box2d/joint/WheelJoint.hpp"
#include "modules/physics/box2d/shape/ChainShape.hpp"
#include "modules/physics/box2d/shape/CircleShape.hpp"
#include "modules/physics/box2d/shape/EdgeShape.hpp"
#include "modules/physics/box2d/shape/PolygonShape.hpp"

namespace love
{
    namespace box2d
    {
        class Physics : public Module
        {
          public:
            /**
             * 30 pixels in one meter by default.
             **/
            static const int DEFAULT_METER = 30;

            Physics();

            virtual ~Physics();

            World* newWorld(float gravityX, float gravityY, bool sleep);

            Body* newBody(World* world, float x, float y, Body::Type type);

            Body* newBody(World* world, Body::Type type);

            Body* newCircleBody(World* world, Body::Type type, float x, float y, float radius,
                                CircleShape*& shape);

            Body* newRectangleBody(World* world, Body::Type type, float x, float y, float width, float height,
                                   float angle, PolygonShape*& shape);

            Body* newPolygonBody(World* world, Body::Type type, const Vector2* coordinates, int count,
                                 PolygonShape*& shape);

            Body* newEdgeBody(World* world, Body::Type type, float x1, float y1, float x2, float y2,
                              EdgeShape*& shape);

            Body* newEdgeBody(World* world, Body::Type type, float x1, float y1, float x2, float y2,
                              float previousX, float previousY, float nextX, float nextY, EdgeShape*& shape);

            Body* newChainBody(World* world, Body::Type type, bool loop, const Vector2* coordinates,
                               int count, ChainShape*& shape);

            Shape* newAttachedShape(Body* body, Shape* prototype, float density);

            CircleShape* newCircleShape(Body* body, float x, float y, float radius);

            PolygonShape* newRectangleShape(Body* body, float x, float y, float width, float height,
                                            float angle);

            EdgeShape* newEdgeShape(Body* body, float x1, float y1, float x2, float y2);

            EdgeShape* newEdgeShape(Body* body, float x1, float y1, float x2, float y2, float previousX,
                                    float previousY, float nextX, float nextY);

            PolygonShape* newPolygonShape(Body* body, const Vector2* coordinates, int count);

            ChainShape* newChainShape(Body* body, bool loop, const Vector2* coordinates, int count);

            DistanceJoint* newDistanceJoint(Body* body1, Body* body2, float x1, float y1, float x2, float y2,
                                            bool collideConnected);

            MouseJoint* newMouseJoint(Body* body, float x, float y);

            RevoluteJoint* newRevoluteJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                            bool collideConnected);

            RevoluteJoint* newRevoluteJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                            bool collideConnected, float referenceAngle);

            PrismaticJoint* newPrismaticJoint(Body* body1, Body* body2, float xA, float yA, float xB,
                                              float yB, float axisX, float axisY, bool collideConnected);

            PrismaticJoint* newPrismaticJoint(Body* body1, Body* body2, float xA, float yA, float xB,
                                              float yB, float axisX, float axisY, bool collideConnected,
                                              float referenceAngle);

            PulleyJoint* newPulleyJoint(Body* body1, Body* body2, b2Vec2 groundAnchor1, b2Vec2 groundAnchor2,
                                        b2Vec2 anchor1, b2Vec2 anchor2, float ratio, bool collideConnected);

            GearJoint* newGearJoint(Joint* joint1, Joint* joint2, float ratio, bool collideConnected);

            FrictionJoint* newFrictionJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                            bool collideConnected);

            WeldJoint* newWeldJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                    bool collideConnected);

            WeldJoint* newWeldJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                    bool collideConnected, float referenceAngle);

            WheelJoint* newWheelJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                      float axisX, float axisY, bool collideConnected);

            RopeJoint* newRopeJoint(Body* body1, Body* body2, float x1, float y1, float x2, float y2,
                                    float maxLength, bool collideConnected);

            MotorJoint* newMotorJoint(Body* body1, Body* body2);

            MotorJoint* newMotorJoint(Body* body1, Body* body2, float correctionFactor,
                                      bool collideConnected);

            int getDistance(lua_State* L);

            static void setMeter(float scale);

            static float getMeter();

            static float scaleDown(float value);

            static float scaleUp(float value);

            static void scaleDown(float& x, float& y);

            static void scaleUp(float& x, float& y);

            static b2Vec2 scaleDown(const b2Vec2& vector);

            static b2Vec2 scaleUp(const b2Vec2& vector);

            static b2AABB scaleDown(const b2AABB& aabb);

            static b2AABB scaleUp(const b2AABB& aabb);

            static void computeLinearStiffness(float& stiffness, float& damping, float frequency,
                                               float dampingRatio, b2Body* bodyA, b2Body* bodyB);

            static void computeLinearFrequency(float& frequency, float& ratio, float stiffness, float damping,
                                               b2Body* bodyA, b2Body* bodyB);

            static void computeAngularStiffness(float& stiffness, float& damping, float frequency,
                                                float dampingRatio, b2Body* bodyA, b2Body* bodyB);

            static void computeAngularFrequency(float& frequency, float& ratio, float stiffness,
                                                float damping, b2Body* bodyA, b2Body* bodyB);

            b2BlockAllocator* getBlockAllocator()
            {
                return &this->blockAllocator;
            }

          private:
            // The length of one meter in pixels.
            static float meter;

            b2BlockAllocator blockAllocator;
        };
    } // namespace box2d
} // namespace love
