#pragma once

#include "common/Map.hpp"
#include "common/Object.hpp"

namespace love
{
    class Shape : public Object
    {
      public:
        static love::Type type;

        enum Type
        {
            SHAPE_INVALID,
            SHAPE_CIRCLE,
            SHAPE_POLYGON,
            SHAPE_EDGE,
            SHAPE_CHAIN,
            SHAPE_MAX_ENUM
        };

        virtual ~Shape();

        // clang-format off
        STRINGMAP_DECLARE(ShapeTypes, Type,
            { "circle",  SHAPE_CIRCLE  },
            { "polygon", SHAPE_POLYGON },
            { "edge",    SHAPE_EDGE    },
            { "chain",   SHAPE_CHAIN   }
        );
        // clang-format on
    };
} // namespace love
