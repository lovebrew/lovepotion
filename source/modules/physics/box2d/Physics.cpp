#include "common/StrongRef.hpp"

#include "modules/physics/box2d/Physics.hpp"

namespace love
{
    namespace box2d
    {
        // TODO: Make this not static.
        float Physics::meter = Physics::DEFAULT_METER;

        Physics::Physics() : Module(M_PHYSICS, "love.physics.box2d"), blockAllocator()
        {
            Physics::meter = Physics::DEFAULT_METER;
        }

        Physics::~Physics()
        {}

        World* Physics::newWorld(float gravityX, float gravityY, bool sleep)
        {
            return new World(b2Vec2(gravityX, gravityY), sleep);
        }

        Body* Physics::newBody(World* world, float x, float y, Body::Type type)
        {
            return new Body(world, b2Vec2(x, y), type);
        }

        Body* Physics::newBody(World* world, Body::Type type)
        {
            return new Body(world, b2Vec2(0, 0), type);
        }

        Body* Physics::newCircleBody(World* world, Body::Type type, float x, float y, float radius,
                                     CircleShape*& shape)
        {
            StrongRef<Body> body(this->newBody(world, x, y, type), Acquire::NO_RETAIN);
            shape = this->newCircleShape(body, 0, 0, radius);
            body->retain();
            return body.get();
        }

        Body* Physics::newRectangleBody(World* world, Body::Type type, float x, float y, float width,
                                        float height, float angle, PolygonShape*& shape)
        {
            StrongRef<Body> body(this->newBody(world, x, y, type), Acquire::NO_RETAIN);
            shape = this->newRectangleShape(body, 0, 0, width, height, angle);
            body->retain();
            return body.get();
        }

        Body* Physics::newPolygonBody(World* world, Body::Type type, const Vector2* coordinates, int count,
                                      PolygonShape*& shape)
        {
            Vector2 origin(0, 0);

            for (int i = 0; i < count; i++)
                origin += coordinates[i] / count;

            std::vector<Vector2> localCoordinates;
            for (int i = 0; i < count; i++)
                localCoordinates.push_back(coordinates[i] - origin);

            StrongRef<Body> body(this->newBody(world, origin.x, origin.y, type), Acquire::NO_RETAIN);
            shape = this->newPolygonShape(body, localCoordinates.data(), count);
            body->retain();
            return body.get();
        }

        Body* Physics::newEdgeBody(World* world, Body::Type type, float x1, float y1, float x2, float y2,
                                   EdgeShape*& shape)
        {
            float worldX = (x2 - x1) / 2.0f;
            float worldY = (y2 - y1) / 2.0f;
            StrongRef<Body> body(this->newBody(world, worldX, worldY, type), Acquire::NO_RETAIN);
            shape = this->newEdgeShape(body, x1 - worldX, y1 - worldY, x2 - worldX, y2 - worldY);
            body->retain();
            return body.get();
        }

        Body* Physics::newEdgeBody(World* world, Body::Type type, float x1, float y1, float x2, float y2,
                                   float previousX, float previousY, float nextX, float nextY,
                                   EdgeShape*& shape)
        {
            float worldX = (x2 - x1) / 2.0f;
            float worldY = (y2 - y1) / 2.0f;
            StrongRef<Body> body(this->newBody(world, worldX, worldY, type), Acquire::NO_RETAIN);
            shape =
                this->newEdgeShape(body, x1 - worldX, y1 - worldY, x2 - worldX, y2 - worldY,
                                   previousX - worldX, previousY - worldY, nextX - worldX, nextY - worldY);
            body->retain();
            return body.get();
        }

        Body* Physics::newChainBody(World* world, Body::Type type, bool loop, const Vector2* coordinates,
                                    int count, ChainShape*& shape)
        {
            Vector2 origin(0, 0);

            for (int i = 0; i < count; i++)
                origin += coordinates[i] / count;

            std::vector<Vector2> localCoordinates;
            for (int i = 0; i < count; i++)
                localCoordinates.push_back(coordinates[i] - origin);

            StrongRef<Body> body(this->newBody(world, origin.x, origin.y, type), Acquire::NO_RETAIN);
            shape = this->newChainShape(body, loop, localCoordinates.data(), count);
            body->retain();
            return body.get();
        }

        Shape* Physics::newAttachedShape(Body* body, Shape* prototype, float density)
        {
            if (prototype->isValid())
                throw Exception("The given Shape must not be part of the World.");

            Shape* shape = nullptr;

            switch (prototype->getType())
            {
                case Shape::SHAPE_CIRCLE:
                    shape = new CircleShape(body, *(b2CircleShape*)prototype->shape);
                    break;
                case Shape::SHAPE_POLYGON:
                    shape = new PolygonShape(body, *(b2PolygonShape*)prototype->shape);
                    break;
                case Shape::SHAPE_EDGE:
                    shape = new EdgeShape(body, *(b2EdgeShape*)prototype->shape);
                    break;
                case Shape::SHAPE_CHAIN:
                    shape = new ChainShape(body, *(b2ChainShape*)prototype->shape);
                    break;
                default:
                    throw Exception("Unknown shape type.");
                    break;
            }

            shape->setDensity(density);
            body->resetMassData();

            return shape;
        }

        CircleShape* Physics::newCircleShape(Body* body, float x, float y, float radius)
        {
            b2CircleShape shape {};
            shape.m_p      = Physics::scaleDown(b2Vec2(x, y));
            shape.m_radius = Physics::scaleDown(radius);
            return new CircleShape(body, shape);
        }

        PolygonShape* Physics::newRectangleShape(Body* body, float x, float y, float width, float height,
                                                 float angle)
        {
            b2PolygonShape shape {};
            shape.SetAsBox(Physics::scaleDown(width / 2.0f), Physics::scaleDown(height / 2.0f),
                           Physics::scaleDown(b2Vec2(x, y)), angle);
            return new PolygonShape(body, shape);
        }

        EdgeShape* Physics::newEdgeShape(Body* body, float x1, float y1, float x2, float y2)
        {
            b2EdgeShape shape {};
            shape.SetTwoSided(Physics::scaleDown(b2Vec2(x1, y1)), Physics::scaleDown(b2Vec2(x2, y2)));
            return new EdgeShape(body, shape);
        }

        EdgeShape* Physics::newEdgeShape(Body* body, float x1, float y1, float x2, float y2, float previousX,
                                         float previousY, float nextX, float nextY)
        {
            b2EdgeShape shape {};
            b2Vec2 previousVertex = Physics::scaleDown(b2Vec2(previousX, previousY));
            b2Vec2 vertex1        = Physics::scaleDown(b2Vec2(x1, y1));
            b2Vec2 vertex2        = Physics::scaleDown(b2Vec2(x2, y2));
            b2Vec2 nextVertex     = Physics::scaleDown(b2Vec2(nextX, nextY));
            shape.SetOneSided(previousVertex, vertex1, vertex2, nextVertex);
            return new EdgeShape(body, shape);
        }

        PolygonShape* Physics::newPolygonShape(Body* body, const Vector2* coordinates, int count)
        {
            // 3 to 8 (b2_maxPolygonVertices) vertices
            if (count < 3)
                throw Exception("Expected a minimum of 3 vertices, got %d.", count);
            else if (count > b2_maxPolygonVertices)
                throw Exception("Expected a maximum of %d vertices, got %d.", b2_maxPolygonVertices, count);

            b2Vec2 vertices[b2_maxPolygonVertices] {};

            for (int i = 0; i < count; i++)
                vertices[i] = Physics::scaleDown(b2Vec2(coordinates[i].x, coordinates[i].y));

            b2PolygonShape shape {};

            shape.Set(vertices, count);

            return new PolygonShape(body, shape);
        }

        ChainShape* Physics::newChainShape(Body* body, bool loop, const Vector2* coordinates, int count)
        {
            std::vector<b2Vec2> vertices;

            for (int i = 0; i < count; i++)
                vertices.push_back(Physics::scaleDown(b2Vec2(coordinates[i].x, coordinates[i].y)));

            b2ChainShape shape {};

            if (loop)
                shape.CreateLoop(vertices.data(), count);
            else
                shape.CreateChain(vertices.data(), count, vertices[0], vertices[count - 1]);

            return new ChainShape(body, shape);
        }

        DistanceJoint* Physics::newDistanceJoint(Body* body1, Body* body2, float x1, float y1, float x2,
                                                 float y2, bool collideConnected)
        {
            return new DistanceJoint(body1, body2, x1, y1, x2, y2, collideConnected);
        }

        MouseJoint* Physics::newMouseJoint(Body* body, float x, float y)
        {
            return new MouseJoint(body, x, y);
        }

        RevoluteJoint* Physics::newRevoluteJoint(Body* body1, Body* body2, float xA, float yA, float xB,
                                                 float yB, bool collideConnected)
        {
            return new RevoluteJoint(body1, body2, xA, yA, xB, yB, collideConnected);
        }

        RevoluteJoint* Physics::newRevoluteJoint(Body* body1, Body* body2, float xA, float yA, float xB,
                                                 float yB, bool collideConnected, float referenceAngle)
        {
            return new RevoluteJoint(body1, body2, xA, yA, xB, yB, collideConnected, referenceAngle);
        }

        PrismaticJoint* Physics::newPrismaticJoint(Body* body1, Body* body2, float xA, float yA, float xB,
                                                   float yB, float axisX, float axisY, bool collideConnected)
        {
            return new PrismaticJoint(body1, body2, xA, yA, xB, yB, axisX, axisY, collideConnected);
        }

        PrismaticJoint* Physics::newPrismaticJoint(Body* body1, Body* body2, float xA, float yA, float xB,
                                                   float yB, float axisX, float axisY, bool collideConnected,
                                                   float referenceAngle)
        {
            return new PrismaticJoint(body1, body2, xA, yA, xB, yB, axisX, axisY, collideConnected,
                                      referenceAngle);
        }

        PulleyJoint* Physics::newPulleyJoint(Body* body1, Body* body2, b2Vec2 groundAnchor1,
                                             b2Vec2 groundAnchor2, b2Vec2 anchor1, b2Vec2 anchor2,
                                             float ratio, bool collideConnected)
        {
            return new PulleyJoint(body1, body2, groundAnchor1, groundAnchor2, anchor1, anchor2, ratio,
                                   collideConnected);
        }

        GearJoint* Physics::newGearJoint(Joint* joint1, Joint* joint2, float ratio, bool collideConnected)
        {
            return new GearJoint(joint1, joint2, ratio, collideConnected);
        }

        FrictionJoint* Physics::newFrictionJoint(Body* body1, Body* body2, float xA, float yA, float xB,
                                                 float yB, bool collideConnected)
        {
            return new FrictionJoint(body1, body2, xA, yA, xB, yB, collideConnected);
        }

        WeldJoint* Physics::newWeldJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                         bool collideConnected)
        {
            return new WeldJoint(body1, body2, xA, yA, xB, yB, collideConnected);
        }

        WeldJoint* Physics::newWeldJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                         bool collideConnected, float referenceAngle)
        {
            return new WeldJoint(body1, body2, xA, yA, xB, yB, collideConnected, referenceAngle);
        }

        WheelJoint* Physics::newWheelJoint(Body* body1, Body* body2, float xA, float yA, float xB, float yB,
                                           float axisX, float axisY, bool collideConnected)
        {
            return new WheelJoint(body1, body2, xA, yA, xB, yB, axisX, axisY, collideConnected);
        }

        RopeJoint* Physics::newRopeJoint(Body* body1, Body* body2, float x1, float y1, float x2, float y2,
                                         float maxLength, bool collideConnected)
        {
            return new RopeJoint(body1, body2, x1, y1, x2, y2, maxLength, collideConnected);
        }

        MotorJoint* Physics::newMotorJoint(Body* body1, Body* body2)
        {
            return new MotorJoint(body1, body2);
        }

        MotorJoint* Physics::newMotorJoint(Body* body1, Body* body2, float correctionFactor,
                                           bool collideConnected)
        {
            return new MotorJoint(body1, body2, correctionFactor, collideConnected);
        }

        int Physics::getDistance(lua_State* L)
        {
            Shape* shapeA = luax_checktype<Shape>(L, 1);
            Shape* shapeB = luax_checktype<Shape>(L, 2);
            b2DistanceProxy proxyA {};
            b2DistanceProxy proxyB {};
            b2DistanceInput input {};
            b2DistanceOutput output {};
            b2SimplexCache cache {};
            cache.count = 0;

            luax_catchexcept(L, [&]() {
                if (!shapeA->isValid() || !shapeB->isValid())
                    throw Exception("The given Shape is not active in the physics World.");

                proxyA.Set(shapeA->fixture->GetShape(), 0);
                proxyB.Set(shapeB->fixture->GetShape(), 0);
                input.proxyA     = proxyA;
                input.proxyB     = proxyB;
                input.transformA = shapeA->fixture->GetBody()->GetTransform();
                input.transformB = shapeB->fixture->GetBody()->GetTransform();
                input.useRadii   = true;
                b2Distance(&output, &cache, &input);
            });

            lua_pushnumber(L, Physics::scaleUp(output.distance));
            lua_pushnumber(L, Physics::scaleUp(output.pointA.x));
            lua_pushnumber(L, Physics::scaleUp(output.pointA.y));
            lua_pushnumber(L, Physics::scaleUp(output.pointB.x));
            lua_pushnumber(L, Physics::scaleUp(output.pointB.y));
            return 5;
        }

        void Physics::setMeter(float scale)
        {
            if (scale < 1)
                throw Exception("Physics error: invalid meter");
            Physics::meter = scale;
        }

        float Physics::getMeter()
        {
            return Physics::meter;
        }

        void Physics::scaleDown(float& x, float& y)
        {
            x /= Physics::meter;
            y /= Physics::meter;
        }

        void Physics::scaleUp(float& x, float& y)
        {
            x *= Physics::meter;
            y *= Physics::meter;
        }

        float Physics::scaleDown(float value)
        {
            return value / Physics::meter;
        }

        float Physics::scaleUp(float value)
        {
            return value * Physics::meter;
        }

        b2Vec2 Physics::scaleDown(const b2Vec2& vector)
        {
            b2Vec2 scaled = vector;
            Physics::scaleDown(scaled.x, scaled.y);
            return scaled;
        }

        b2Vec2 Physics::scaleUp(const b2Vec2& vector)
        {
            b2Vec2 scaled = vector;
            Physics::scaleUp(scaled.x, scaled.y);
            return scaled;
        }

        b2AABB Physics::scaleDown(const b2AABB& aabb)
        {
            b2AABB scaled {};
            scaled.lowerBound = Physics::scaleDown(aabb.lowerBound);
            scaled.upperBound = Physics::scaleDown(aabb.upperBound);
            return scaled;
        }

        b2AABB Physics::scaleUp(const b2AABB& aabb)
        {
            b2AABB scaled {};
            scaled.lowerBound = Physics::scaleUp(aabb.lowerBound);
            scaled.upperBound = Physics::scaleUp(aabb.upperBound);
            return scaled;
        }

        void Physics::computeLinearStiffness(float& stiffness, float& damping, float frequency,
                                             float dampingRatio, b2Body* bodyA, b2Body* bodyB)
        {
            b2LinearStiffness(stiffness, damping, frequency, dampingRatio, bodyA, bodyB);
        }

        void Physics::computeLinearFrequency(float& frequency, float& ratio, float stiffness, float damping,
                                             b2Body* bodyA, b2Body* bodyB)
        {
            float massA = bodyA->GetMass();
            float massB = bodyB->GetMass();
            float mass;
            if (massA > 0.0f && massB > 0.0f)
                mass = massA * massB / (massA + massB);
            else if (massA > 0.0f)
                mass = massA;
            else
                mass = massB;

            if (mass == 0.0f || stiffness <= 0.0f)
            {
                frequency = 0.0f;
                ratio     = 0.0f;
                return;
            };

            float omega = b2Sqrt(stiffness / mass);
            frequency   = omega / (2.0f * b2_pi);
            ratio       = damping / (mass * 2.0f * omega);
        }

        void Physics::computeAngularStiffness(float& stiffness, float& damping, float frequency,
                                              float dampingRatio, b2Body* bodyA, b2Body* bodyB)
        {
            b2AngularStiffness(stiffness, damping, frequency, dampingRatio, bodyA, bodyB);
        }

        void Physics::computeAngularFrequency(float& frequency, float& ratio, float stiffness, float damping,
                                              b2Body* bodyA, b2Body* bodyB)
        {
            float inertiaA = bodyA->GetInertia();
            float inertiaB = bodyB->GetInertia();
            float inertia;
            if (inertiaA > 0.0f && inertiaB > 0.0f)
                inertia = inertiaA * inertiaB / (inertiaA + inertiaB);
            else if (inertiaA > 0.0f)
                inertia = inertiaA;
            else
                inertia = inertiaB;

            if (inertia == 0.0f || stiffness <= 0.0f)
            {
                frequency = 0.0f;
                ratio     = 0.0f;
                return;
            };

            float omega = b2Sqrt(stiffness / inertia);
            frequency   = omega / (2.0f * b2_pi);
            ratio       = damping / (inertia * 2.0f * omega);
        }
    } // namespace box2d
} // namespace love
