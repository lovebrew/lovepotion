#pragma once

#include "common/Map.hpp"
#include "common/Object.hpp"

namespace love
{
    class Joint : public Object
    {
      public:
        static love::Type type;

        enum Type
        {
            JOINT_INVALID,
            JOINT_DISTANCE,
            JOINT_REVOLUTE,
            JOINT_PRISMATIC,
            JOINT_MOUSE,
            JOINT_PULLEY,
            JOINT_GEAR,
            JOINT_FRICTION,
            JOINT_WELD,
            JOINT_WHEEL,
            JOINT_ROPE,
            JOINT_MOTOR,
            JOINT_MAX_ENUM
        };

        virtual ~Joint();

        // clang-format off
        STRINGMAP_DECLARE(JointTypes, Type,
            { "distance",  JOINT_DISTANCE  },
            { "revolute",  JOINT_REVOLUTE  },
            { "prismatic", JOINT_PRISMATIC },
            { "mouse",     JOINT_MOUSE     },
            { "pulley",    JOINT_PULLEY    },
            { "gear",      JOINT_GEAR      },
            { "friction",  JOINT_FRICTION  },
            { "weld",      JOINT_WELD      },
            { "wheel",     JOINT_WHEEL     },
            { "rope",      JOINT_ROPE      },
            { "motor",     JOINT_MOTOR     },
        );
        // clang-format on
    };
} // namespace love
