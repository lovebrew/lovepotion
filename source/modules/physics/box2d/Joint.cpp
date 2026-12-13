#include "common/Exception.hpp"
#include "common/Reference.hpp"

#include "modules/physics/Joint.hpp"
#include "modules/physics/box2d/Body.hpp"
#include "modules/physics/box2d/Joint.hpp"
#include "modules/physics/box2d/Physics.hpp"
#include "modules/physics/box2d/World.hpp"

namespace love
{
    namespace box2d
    {
        Joint::Joint(Body* body) : world(body->world), body1(body), body2(nullptr)
        {}

        Joint::Joint(Body* a, Body* b) : world(a->world), body1(a), body2(b)
        {}

        Joint::~Joint()
        {
            if (this->ref)
                delete this->ref;
        }

        Joint::Type Joint::getType() const
        {
            Joint::Type type;
            if (!Joint::getConstant(this->joint->GetType(), type))
                return JOINT_INVALID;

            return type;
        }

        Body* Joint::getBodyA() const
        {
            auto* b2Body = this->joint->GetBodyA();
            if (b2Body == nullptr)
                return nullptr;

            auto* body = (Body*)(b2Body->GetUserData().pointer);
            if (body == nullptr)
                throw love::Exception("A body has escaped Memoizer!");

            return body;
        }

        Body* Joint::getBodyB() const
        {
            auto* b2Body = this->joint->GetBodyB();
            if (b2Body == nullptr)
                return nullptr;

            auto* body = (Body*)(b2Body->GetUserData().pointer);
            if (body == nullptr)
                throw love::Exception("A body has escaped Memoizer!");

            return body;
        }

        bool Joint::isValid() const
        {
            return this->joint != nullptr;
        }

        int Joint::getAnchors(lua_State* L)
        {
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetAnchorA().x));
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetAnchorA().y));
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetAnchorB().x));
            lua_pushnumber(L, Physics::scaleUp(this->joint->GetAnchorB().y));

            return 4;
        }

        int Joint::getReactionForce(lua_State* L)
        {
            float dt = (float)luaL_checknumber(L, 1);
            b2Vec2 v = Physics::scaleUp(this->joint->GetReactionForce(dt));

            lua_pushnumber(L, v.x);
            lua_pushnumber(L, v.y);
            return 2;
        }

        float Joint::getReactionTorque(float dt)
        {
            return Physics::scaleUp(Physics::scaleUp(this->joint->GetReactionTorque(dt)));
        }

        b2Joint* Joint::createJoint(b2JointDef* definition)
        {
            definition->userData.pointer = (uintptr_t)this;
            this->joint                  = this->world->world->CreateJoint(definition);
            this->retain();

            return this->joint;
        }

        void Joint::destroyJoint(bool implicit)
        {
            if (this->world->world->IsLocked())
            {
                this->retain();
                this->world->destructJoints.push_back(this);
                return;
            }

            if (!implicit && this->joint != nullptr)
                this->world->world->DestroyJoint(this->joint);

            this->joint = nullptr;

            if (this->ref)
                this->ref->unref();

            this->release();
        }

        bool Joint::isEnabled() const
        {
            return this->joint->IsEnabled();
        }

        bool Joint::getCollideConnected() const
        {
            return this->joint->GetCollideConnected();
        }

        int Joint::setUserData(lua_State* L)
        {
            luax_assert_argc(L, 1, 1);

            if (!this->ref)
                this->ref = new Reference();

            this->ref->ref(L);

            return 0;
        }

        int Joint::getUserData(lua_State* L)
        {
            if (this->ref != nullptr)
                this->ref->push(L);
            else
                lua_pushnil(L);

            return 1;
        }
    } // namespace box2d
} // namespace love
