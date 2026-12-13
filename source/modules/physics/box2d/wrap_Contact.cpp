#include "modules/physics/box2d/wrap_Contact.hpp"
#include "modules/physics/box2d/wrap_Shape.hpp"

using namespace love;

int Wrap_Contact::getPositions(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    return self->getPositions(L);
}

int Wrap_Contact::getNormal(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    return self->getNormal(L);
}

int Wrap_Contact::getFriction(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    lua_pushnumber(L, self->getFriction());
    return 1;
}

int Wrap_Contact::getRestitution(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    lua_pushnumber(L, self->getRestitution());
    return 1;
}

int Wrap_Contact::isEnabled(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    lua_pushboolean(L, self->isEnabled());
    return 1;
}

int Wrap_Contact::isTouching(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    lua_pushboolean(L, self->isTouching());
    return 1;
}

int Wrap_Contact::setFriction(lua_State* L)
{
    auto* self     = luax_checkcontact(L, 1);
    float friction = (float)luaL_checknumber(L, 2);

    self->setFriction(friction);

    return 0;
}

int Wrap_Contact::setRestitution(lua_State* L)
{
    auto* self        = luax_checkcontact(L, 1);
    float restitution = (float)luaL_checknumber(L, 2);

    self->setRestitution(restitution);

    return 0;
}

int Wrap_Contact::setEnabled(lua_State* L)
{
    auto* self   = luax_checkcontact(L, 1);
    bool enabled = luax_checkboolean(L, 2);

    self->setEnabled(enabled);

    return 0;
}

int Wrap_Contact::resetFriction(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    self->resetFriction();
    return 0;
}

int Wrap_Contact::resetRestitution(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    self->resetRestitution();
    return 0;
}

int Wrap_Contact::setTangentSpeed(lua_State* L)
{
    auto* self  = luax_checkcontact(L, 1);
    float speed = (float)luaL_checknumber(L, 2);

    self->setTangentSpeed(speed);

    return 0;
}

int Wrap_Contact::getTangentSpeed(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);
    lua_pushnumber(L, self->getTangentSpeed());
    return 1;
}

int Wrap_Contact::getChildren(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);

    int childA = 0;
    int childB = 0;
    self->getChildren(childA, childB);

    lua_pushnumber(L, childA + 1);
    lua_pushnumber(L, childB + 1);

    return 2;
}

int Wrap_Contact::getShapes(lua_State* L)
{
    auto* self = luax_checkcontact(L, 1);

    box2d::Shape* shapeA = nullptr;
    box2d::Shape* shapeB = nullptr;
    luax_catchexcept(L, [&]() { self->getShapes(shapeA, shapeB); });

    luax_pushshape(L, shapeA);
    luax_pushshape(L, shapeB);

    return 2;
}

int Wrap_Contact::isDestroyed(lua_State* L)
{
    auto* self = luax_checktype<box2d::Contact>(L, 1);
    luax_pushboolean(L, !self->isValid());
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
	{ "getPositions",     Wrap_Contact::getPositions     },
	{ "getNormal",        Wrap_Contact::getNormal        },
	{ "getFriction",      Wrap_Contact::getFriction      },
	{ "getRestitution",   Wrap_Contact::getRestitution   },
	{ "isEnabled",        Wrap_Contact::isEnabled        },
	{ "isTouching",       Wrap_Contact::isTouching       },
	{ "setFriction",      Wrap_Contact::setFriction      },
	{ "setRestitution",   Wrap_Contact::setRestitution   },
	{ "setEnabled",       Wrap_Contact::setEnabled       },
	{ "resetFriction",    Wrap_Contact::resetFriction    },
	{ "resetRestitution", Wrap_Contact::resetRestitution },
	{ "setTangentSpeed",  Wrap_Contact::setTangentSpeed  },
	{ "getTangentSpeed",  Wrap_Contact::getTangentSpeed  },
	{ "getChildren",      Wrap_Contact::getChildren      },
	{ "getShapes",        Wrap_Contact::getShapes        },
	{ "isDestroyed",      Wrap_Contact::isDestroyed      }
};
// clang-format on

namespace love
{
    box2d::Contact* luax_checkcontact(lua_State* L, int index)
    {
        box2d::Contact* contact = luax_checktype<box2d::Contact>(L, index);
        if (!contact->isValid())
            luaL_error(L, "Attempt to use destroyed contact.");

        return contact;
    }

    int open_contact(lua_State* L)
    {
        return luax_register_type(L, &box2d::Contact::type, functions);
    }
} // namespace love
