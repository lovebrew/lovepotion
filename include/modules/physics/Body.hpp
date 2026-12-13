#pragma once

#include "common/Map.hpp"
#include "common/Object.hpp"

namespace love
{
    class Body : public Object
    {
      public:
        static love::Type type;

        enum Type
        {
            BODY_INVALID,
            BODY_STATIC,
            BODY_DYNAMIC,
            BODY_KINEMATIC,
            BODY_MAX_ENUM
        };

        virtual ~Body();

        // clang-format off
        STRINGMAP_DECLARE(BodyTypes, Type,
            { "static",    BODY_STATIC    },
            { "dynamic",   BODY_DYNAMIC   },
            { "kinematic", BODY_KINEMATIC }
        );
        // clang-format on
    };
} // namespace love
