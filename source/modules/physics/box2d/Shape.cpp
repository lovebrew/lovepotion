#include "modules/physics/box2d/Shape.hpp"

#include "common/Module.hpp"
#include "modules/physics/Shape.hpp"
#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

#include <bitset>

namespace love
{
    namespace box2d
    {
        Shape::Shape(Body* body, const b2Shape& shape) :
            shape(nullptr),
            own(false),
            shapeType(SHAPE_INVALID),
            body(body),
            fixture(nullptr)
        {
            if (body)
            {
                b2FixtureDef definition {};
                definition.shape            = &shape;
                definition.userData.pointer = (uintptr_t)this;
                definition.density          = body->hasCustomMassData() ? 0.0f : 1.0f;

                this->fixture = body->body->CreateFixture(&definition);
                this->shape   = this->fixture->GetShape();

                if (body->hasCustomMassData())
                    this->setDensity(1.0f);

                this->retain();
            }
            else
            {
                auto* physics = Module::getInstance<Physics>(Module::M_PHYSICS);
                this->shape   = shape.Clone(physics->getBlockAllocator());
                this->own     = true;
            }

            if (!getConstant(this->shape->GetType(), this->shapeType))
                this->shapeType = SHAPE_INVALID;
        }

        Shape::~Shape()
        {
            if (this->shape && this->own)
            {
                auto* physics  = Module::getInstance<Physics>(Module::M_PHYSICS);
                auto allocator = physics->getBlockAllocator();

                switch (this->shapeType)
                {
                    case SHAPE_CIRCLE:
                    {
                        b2CircleShape* s = (b2CircleShape*)shape;
                        s->~b2CircleShape();
                        allocator->Free(s, sizeof(b2CircleShape));
                        break;
                    }
                    case SHAPE_EDGE:
                    {
                        b2EdgeShape* s = (b2EdgeShape*)shape;
                        s->~b2EdgeShape();
                        allocator->Free(s, sizeof(b2EdgeShape));
                        break;
                    }
                    case SHAPE_POLYGON:
                    {
                        b2PolygonShape* s = (b2PolygonShape*)shape;
                        s->~b2PolygonShape();
                        allocator->Free(s, sizeof(b2PolygonShape));
                        break;
                    }
                    case SHAPE_CHAIN:
                    {
                        b2ChainShape* s = (b2ChainShape*)shape;
                        s->~b2ChainShape();
                        allocator->Free(s, sizeof(b2ChainShape));
                        break;
                    }
                    default:
                        break;
                }
            }

            if (this->ref)
                delete this->ref;
        }

        void Shape::destroy(bool implicit)
        {
            if (this->fixture == nullptr)
                return;

            if (this->body->world->world->IsLocked())
            {
                this->retain();
                this->body->world->destructShapes.push_back(this);
                return;
            }

            if (!implicit && this->fixture != nullptr)
                this->body->body->DestroyFixture(this->fixture);

            this->fixture = nullptr;
            this->shape   = nullptr;
            this->body    = nullptr;

            if (this->ref)
                this->ref->unref();

            this->release();
        }

        void Shape::throwIfFixtureNotValid() const
        {
            if (this->fixture == nullptr)
                throw love::Exception("Shape must be active in the physics World to use this method.");
        }

        void Shape::throwIfShapeNotValid() const
        {
            if (this->shape == nullptr)
                throw love::Exception("Cannot call this method on a destroyed Shape.");
        }

        Shape::Type Shape::getType() const
        {
            return this->shapeType;
        }

        void Shape::setFriction(float friction)
        {
            this->throwIfFixtureNotValid();
            this->fixture->SetFriction(friction);
        }

        void Shape::setRestitution(float restitution)
        {
            this->throwIfFixtureNotValid();
            this->fixture->SetRestitution(restitution);
        }

        void Shape::setDensity(float density)
        {
            this->throwIfFixtureNotValid();
            this->fixture->SetDensity(density);
            if (!this->body->hasCustomMassData())
                this->body->resetMassData();
        }

        void Shape::setSensor(bool sensor)
        {
            this->throwIfFixtureNotValid();
            this->fixture->SetSensor(sensor);
        }

        float Shape::getFriction() const
        {
            this->throwIfFixtureNotValid();
            return this->fixture->GetFriction();
        }

        float Shape::getRestitution() const
        {
            this->throwIfFixtureNotValid();
            return this->fixture->GetRestitution();
        }

        float Shape::getDensity() const
        {
            this->throwIfFixtureNotValid();
            return this->fixture->GetDensity();
        }

        bool Shape::isSensor() const
        {
            this->throwIfFixtureNotValid();
            return this->fixture->IsSensor();
        }

        Body* Shape::getBody() const
        {
            return this->body;
        }

        float Shape::getRadius() const
        {
            this->throwIfShapeNotValid();
            return Physics::scaleUp(this->shape->m_radius);
        }

        int Shape::getChildCount() const
        {
            this->throwIfShapeNotValid();
            return this->shape->GetChildCount();
        }

        void Shape::setFilterData(int* v)
        {
            this->throwIfFixtureNotValid();

            b2Filter filter {};
            filter.categoryBits = (uint16_t)v[0];
            filter.maskBits     = (uint16_t)v[1];
            filter.groupIndex   = (int16_t)v[2];
            this->fixture->SetFilterData(filter);
        }

        void Shape::getFilterData(int* v)
        {
            this->throwIfFixtureNotValid();
            b2Filter filter = this->fixture->GetFilterData();
            v[0]            = (int)filter.categoryBits;
            v[1]            = (int)filter.maskBits;
            v[2]            = (int)filter.groupIndex;
        }

        int Shape::setCategory(lua_State* L)
        {
            this->throwIfFixtureNotValid();
            b2Filter filter     = this->fixture->GetFilterData();
            filter.categoryBits = (uint16_t)this->getBits(L);
            this->fixture->SetFilterData(filter);
            return 0;
        }

        int Shape::setMask(lua_State* L)
        {
            this->throwIfFixtureNotValid();
            b2Filter filter = this->fixture->GetFilterData();
            filter.maskBits = ~(uint16_t)this->getBits(L);
            this->fixture->SetFilterData(filter);
            return 0;
        }

        void Shape::setGroupIndex(int index)
        {
            this->throwIfFixtureNotValid();
            b2Filter filter   = this->fixture->GetFilterData();
            filter.groupIndex = (uint16_t)index;
            this->fixture->SetFilterData(filter);
        }

        int Shape::getGroupIndex() const
        {
            this->throwIfFixtureNotValid();
            b2Filter filter = this->fixture->GetFilterData();
            return filter.groupIndex;
        }

        int Shape::getCategory(lua_State* L)
        {
            this->throwIfFixtureNotValid();
            return this->pushBits(L, this->fixture->GetFilterData().categoryBits);
        }

        int Shape::getMask(lua_State* L)
        {
            this->throwIfFixtureNotValid();
            return this->pushBits(L, ~(this->fixture->GetFilterData().maskBits));
        }

        uint16_t Shape::getBits(lua_State* L)
        {
            bool istable = lua_istable(L, 1);
            int argc     = istable ? (int)luax_objlen(L, 1) : lua_gettop(L);

            std::bitset<16> b;

            for (int i = 1; i <= argc; i++)
            {
                size_t bpos = 0;

                if (istable)
                {
                    lua_rawgeti(L, 1, i);
                    bpos = (size_t)(lua_tointeger(L, -1) - 1);
                    lua_pop(L, 1);
                }
                else
                    bpos = (size_t)(lua_tointeger(L, i) - 1);

                if (bpos >= 16)
                    luaL_error(L, "Values must be in range 1-16.");

                b.set(bpos, true);
            }

            return (uint16_t)b.to_ulong();
        }

        int Shape::pushBits(lua_State* L, uint16 bits)
        {
            std::bitset<16> b((int)bits);

            for (int i = 0; i < 16; i++)
            {
                if (b.test(i))
                    lua_pushinteger(L, i + 1);
            }

            return (int)b.count();
        }

        int Shape::setUserData(lua_State* L)
        {
            luax_assert_argc(L, 1, 1);

            if (!this->ref)
                this->ref = new Reference();

            this->ref->ref(L);

            return 0;
        }

        int Shape::getUserData(lua_State* L)
        {
            if (this->ref != nullptr)
                this->ref->push(L);
            else
                lua_pushnil(L);

            return 1;
        }

        bool Shape::testPoint(float x, float y) const
        {
            this->throwIfFixtureNotValid();
            return this->fixture->TestPoint(Physics::scaleDown(b2Vec2(x, y)));
        }

        bool Shape::testPoint(float x, float y, float r, float px, float py) const
        {
            this->throwIfShapeNotValid();
            b2Vec2 point(px, py);
            b2Transform transform(Physics::scaleDown(b2Vec2(x, y)), b2Rot(r));
            return this->shape->TestPoint(transform, Physics::scaleDown(point));
        }

        int Shape::rayCast(lua_State* L) const
        {
            float p1x         = Physics::scaleDown((float)luaL_checknumber(L, 1));
            float p1y         = Physics::scaleDown((float)luaL_checknumber(L, 2));
            float p2x         = Physics::scaleDown((float)luaL_checknumber(L, 3));
            float p2y         = Physics::scaleDown((float)luaL_checknumber(L, 4));
            float maxFraction = (float)luaL_checknumber(L, 5);

            b2RayCastInput input {};
            b2RayCastOutput output {};
            input.p1.Set(p1x, p1y);
            input.p2.Set(p2x, p2y);
            input.maxFraction = maxFraction;

            if (lua_isnoneornil(L, 7))
            {
                this->throwIfFixtureNotValid();

                int childIndex = (int)luaL_optinteger(L, 6, 1) - 1; // Convert from 1-based index
                if (!this->fixture->RayCast(&output, input, childIndex))
                    return 0; // Nothing hit.
            }
            else
            {
                this->throwIfShapeNotValid();

                float x        = Physics::scaleDown((float)luaL_checknumber(L, 6));
                float y        = Physics::scaleDown((float)luaL_checknumber(L, 7));
                float r        = (float)luaL_checknumber(L, 8);
                int childIndex = (int)luaL_optinteger(L, 9, 1) - 1; // Convert from 1-based index

                b2Transform transform(b2Vec2(x, y), b2Rot(r));

                if (!this->shape->RayCast(&output, input, transform, childIndex))
                    return 0; // No hit.
            }

            lua_pushnumber(L, output.normal.x);
            lua_pushnumber(L, output.normal.y);
            lua_pushnumber(L, output.fraction);

            return 3;
        }

        int Shape::computeAABB(lua_State* L) const
        {
            this->throwIfShapeNotValid();

            float x        = Physics::scaleDown((float)luaL_checknumber(L, 1));
            float y        = Physics::scaleDown((float)luaL_checknumber(L, 2));
            float r        = (float)luaL_checknumber(L, 3);
            int childIndex = (int)luaL_optinteger(L, 4, 1) - 1; // Convert from 1-based index

            b2Transform transform(b2Vec2(x, y), b2Rot(r));
            b2AABB box {};
            this->shape->ComputeAABB(&box, transform, childIndex);
            box = Physics::scaleUp(box);

            lua_pushnumber(L, box.lowerBound.x);
            lua_pushnumber(L, box.lowerBound.y);
            lua_pushnumber(L, box.upperBound.x);
            lua_pushnumber(L, box.upperBound.y);

            return 4;
        }

        int Shape::computeMass(lua_State* L) const
        {
            this->throwIfShapeNotValid();

            float density = (float)luaL_checknumber(L, 1);

            b2MassData data {};
            shape->ComputeMass(&data, density);
            b2Vec2 center = Physics::scaleUp(data.center);

            lua_pushnumber(L, center.x);
            lua_pushnumber(L, center.y);
            lua_pushnumber(L, data.mass);
            lua_pushnumber(L, Physics::scaleUp(Physics::scaleUp(data.I)));

            return 4;
        }

        int Shape::getBoundingBox(lua_State* L) const
        {
            this->throwIfFixtureNotValid();

            int childIndex = (int)luaL_optinteger(L, 1, 1) - 1; // Convert from 1-based index
            b2AABB box {};
            luax_catchexcept(L, [&]() { box = fixture->GetAABB(childIndex); });
            box = Physics::scaleUp(box);

            lua_pushnumber(L, box.lowerBound.x);
            lua_pushnumber(L, box.lowerBound.y);
            lua_pushnumber(L, box.upperBound.x);
            lua_pushnumber(L, box.upperBound.y);

            return 4;
        }

        int Shape::getMassData(lua_State* L) const
        {
            this->throwIfFixtureNotValid();

            b2MassData data {};
            fixture->GetMassData(&data);
            b2Vec2 center = Physics::scaleUp(data.center);

            lua_pushnumber(L, center.x);
            lua_pushnumber(L, center.y);
            lua_pushnumber(L, data.mass);
            lua_pushnumber(L, data.I);

            return 4;
        }
    } // namespace box2d
} // namespace love
