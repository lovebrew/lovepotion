#pragma once

#include "modules/physics/box2d/Joint.hpp"

namespace love
{
    namespace box2d
    {
        class PulleyJoint : public Joint
        {
          public:
            static love::Type type;

            PulleyJoint(Body* bodyA, Body* bodyB, b2Vec2 groundAnchorA, b2Vec2 groundAnchorB, b2Vec2 anchorA,
                        b2Vec2 anchorB, float ratio, bool collideConnected);

            virtual ~PulleyJoint();

            int getGroundAnchors(lua_State* L);

            float getLengthA() const;

            float getLengthB() const;

            float getRatio() const;

          private:
            b2PulleyJoint* joint;
        };
    } // namespace box2d
} // namespace love
