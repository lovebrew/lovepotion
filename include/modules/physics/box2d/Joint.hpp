#pragma once

#include "common/Map.hpp"
#include "common/luax.hpp"
#include "modules/physics/Joint.hpp"

#include <box2d/Box2D.h>
#include <box2d/b2_joint.h>

namespace love
{
    namespace box2d
    {
        class Body;
        class World;

        class Joint : public love::Joint
        {
          public:
            friend class GearJoint;

            Joint(Body* body);

            Joint(Body* a, Body* b);

            virtual ~Joint();

            bool isValid() const;

            Type getType() const;

            virtual Body* getBodyA() const;

            virtual Body* getBodyB() const;

            int getAnchors(lua_State* L);

            int getReactionForce(lua_State* L);

            float getReactionTorque(float dt);

            bool isEnabled() const;

            bool getCollideConnected() const;

            int setUserData(lua_State* L);

            int getUserData(lua_State* L);

            void destroyJoint(bool implicit = false);

            // clang-format off
            ENUMMAP_DECLARE(b2JointTypes, Joint::Type, b2JointType,
                { JOINT_REVOLUTE,  e_revoluteJoint  },
                { JOINT_PRISMATIC, e_prismaticJoint },
                { JOINT_DISTANCE,  e_distanceJoint  },
                { JOINT_PULLEY,    e_pulleyJoint    },
                { JOINT_MOUSE,     e_mouseJoint     },
                { JOINT_GEAR,      e_gearJoint      },
                { JOINT_FRICTION,  e_frictionJoint  },
                { JOINT_WELD,      e_weldJoint      },
                { JOINT_WHEEL,     e_wheelJoint     },
                { JOINT_ROPE,       e_ropeJoint     }
            );
            // clang-format on
            //
          protected:
            b2Joint* createJoint(b2JointDef* definition);
            World* world;

            Reference* ref = nullptr;

          private:
            Body *body1, *body2;
            b2Joint* joint;
        };
    } // namespace box2d
} // namespace love
