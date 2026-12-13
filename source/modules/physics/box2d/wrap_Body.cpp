#include "modules/physics/box2d/wrap_Body.hpp"
#include "modules/physics/box2d/World.hpp"
#include "modules/physics/box2d/wrap_Shape.hpp"


using namespace love;

int Wrap_Body::getX(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getX());

    return 1;
}

int Wrap_Body::getY(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getY());

    return 1;
}

int Wrap_Body::getAngle(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getAngle());

    return 1;
}

int Wrap_Body::getPosition(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);

    float x, y;
    self->getPosition(x, y);

    lua_pushnumber(L, x);
    lua_pushnumber(L, y);

    return 2;
}

int Wrap_Body::getTransform(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);

    float x, y;
    self->getPosition(x, y);

    lua_pushnumber(L, x);
    lua_pushnumber(L, y);
    lua_pushnumber(L, self->getAngle());

    return 3;
}

int Wrap_Body::getLinearVelocity(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);

    float x, y;
    self->getLinearVelocity(x, y);

    lua_pushnumber(L, x);
    lua_pushnumber(L, y);

    return 2;
}

int Wrap_Body::getWorldCenter(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);

    float x, y;
    self->getWorldCenter(x, y);

    lua_pushnumber(L, x);
    lua_pushnumber(L, y);

    return 2;
}

int Wrap_Body::getLocalCenter(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);

    float x, y;
    self->getLocalCenter(x, y);

    lua_pushnumber(L, x);
    lua_pushnumber(L, y);

    return 2;
}

int Wrap_Body::getAngularVelocity(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getAngularVelocity());

    return 1;
}

int Wrap_Body::getKinematicState(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);

    b2Vec2 position, velocity;
    float angle, angularVelocity;
    self->getKinematicState(position, angle, velocity, angularVelocity);

    lua_pushnumber(L, position.x);
    lua_pushnumber(L, position.y);
    lua_pushnumber(L, angle);
    lua_pushnumber(L, velocity.x);
    lua_pushnumber(L, velocity.y);
    lua_pushnumber(L, angularVelocity);

    return 6;
}

int Wrap_Body::getMass(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getMass());

    return 1;
}

int Wrap_Body::getInertia(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getInertia());

    return 1;
}

int Wrap_Body::getMassData(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_remove(L, 1);

    return self->getMassData(L);
}

int Wrap_Body::hasCustomMassData(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    luax_pushboolean(L, self->hasCustomMassData());

    return 1;
}

int Wrap_Body::getAngularDamping(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getAngularDamping());

    return 1;
}

int Wrap_Body::getLinearDamping(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getLinearDamping());

    return 1;
}

int Wrap_Body::getGravityScale(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_pushnumber(L, self->getGravityScale());

    return 1;
}

int Wrap_Body::getType(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);

    std::string_view type {};
    box2d::Body::getConstant(self->getType(), type);

    luax_pushstring(L, type);

    return 1;
}

int Wrap_Body::applyLinearImpulse(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float jx   = luaL_checknumber(L, 2);
    float jy   = luaL_checknumber(L, 3);

    int argc = lua_gettop(L);

    if (argc <= 3 || (argc == 4 && lua_type(L, 4) == LUA_TBOOLEAN))
    {
        bool awake = luax_optboolean(L, 4, true);
        self->applyLinearImpulse(jx, jy, awake);
    }
    else if (argc >= 5)
    {
        float rx   = luaL_checknumber(L, 4);
        float ry   = luaL_checknumber(L, 5);
        bool awake = luax_optboolean(L, 6, true);
        self->applyLinearImpulse(jx, jy, rx, ry, awake);
    }
    else
        return luaL_error(L, "Wrong number of parameters.");

    return 0;
}

int Wrap_Body::applyAngularImpulse(lua_State* L)
{
    auto* self    = luax_checkbody(L, 1);
    float impulse = luaL_checknumber(L, 2);
    bool awake    = luax_optboolean(L, 3, true);

    self->applyAngularImpulse(impulse, awake);

    return 0;
}

int Wrap_Body::applyTorque(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float arg  = luaL_checknumber(L, 2);
    bool awake = luax_optboolean(L, 3, true);

    self->applyTorque(arg, awake);
    return 0;
}

int Wrap_Body::applyForce(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float fx   = luaL_checknumber(L, 2);
    float fy   = luaL_checknumber(L, 3);

    int argc = lua_gettop(L);

    if (argc <= 3 || (argc == 4 && lua_type(L, 4) == LUA_TBOOLEAN))
    {
        bool awake = luax_optboolean(L, 4, true);
        self->applyForce(fx, fy, awake);
    }
    else if (argc >= 5)
    {
        float rx   = luaL_checknumber(L, 4);
        float ry   = luaL_checknumber(L, 5);
        bool awake = luax_optboolean(L, 6, true);
        self->applyForce(fx, fy, rx, ry, awake);
    }
    else
        return luaL_error(L, "Wrong number of parameters.");

    return 0;
}

int Wrap_Body::setX(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setX(x); });
    return 0;
}

int Wrap_Body::setY(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float y    = luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setY(y); });
    return 0;
}

int Wrap_Body::setTransform(lua_State* L)
{
    auto* self  = luax_checkbody(L, 1);
    float x     = luaL_checknumber(L, 2);
    float y     = luaL_checknumber(L, 3);
    float angle = luaL_checknumber(L, 4);

    luax_catchexcept(L, [&]() {
        self->setPosition(x, y);
        self->setAngle(angle);
    });
    return 0;
}

int Wrap_Body::setLinearVelocity(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);

    self->setLinearVelocity(x, y);
    return 0;
}

int Wrap_Body::setAngle(lua_State* L)
{
    auto* self  = luax_checkbody(L, 1);
    float angle = luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setAngle(angle); });
    return 0;
}

int Wrap_Body::setAngularVelocity(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float r    = luaL_checknumber(L, 2);

    self->setAngularVelocity(r);
    return 0;
}

int Wrap_Body::setPosition(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);

    luax_catchexcept(L, [&]() { self->setPosition(x, y); });
    return 0;
}

int Wrap_Body::setKinematicState(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);
    float a    = luaL_checknumber(L, 4);
    float dx   = luaL_checknumber(L, 5);
    float dy   = luaL_checknumber(L, 6);
    float da   = luaL_checknumber(L, 7);

    luax_catchexcept(L, [&]() { self->setKinematicState(b2Vec2(x, y), a, b2Vec2(dx, dy), da); });
    return 0;
}

int Wrap_Body::resetMassData(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);

    luax_catchexcept(L, [&]() { self->resetMassData(); });
    return 0;
}

int Wrap_Body::setMassData(lua_State* L)
{
    auto* self    = luax_checkbody(L, 1);
    float x       = luaL_checknumber(L, 2);
    float y       = luaL_checknumber(L, 3);
    float mass    = luaL_checknumber(L, 4);
    float inertia = luaL_checknumber(L, 5);

    luax_catchexcept(L, [&]() { self->setMassData(x, y, mass, inertia); });
    return 0;
}

int Wrap_Body::setMass(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float mass = luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setMass(mass); });
    return 0;
}

int Wrap_Body::setInertia(lua_State* L)
{
    auto* self    = luax_checkbody(L, 1);
    float inertia = luaL_checknumber(L, 2);

    luax_catchexcept(L, [&]() { self->setInertia(inertia); });
    return 0;
}

int Wrap_Body::setAngularDamping(lua_State* L)
{
    auto* self    = luax_checkbody(L, 1);
    float damping = luaL_checknumber(L, 2);

    self->setAngularDamping(damping);
    return 0;
}

int Wrap_Body::setLinearDamping(lua_State* L)
{
    auto* self    = luax_checkbody(L, 1);
    float damping = luaL_checknumber(L, 2);

    self->setLinearDamping(damping);
    return 0;
}

int Wrap_Body::setGravityScale(lua_State* L)
{
    auto* self  = luax_checkbody(L, 1);
    float scale = luaL_checknumber(L, 2);

    self->setGravityScale(scale);
    return 0;
}

int Wrap_Body::setType(lua_State* L)
{
    auto* self             = luax_checkbody(L, 1);
    const char* typeString = luaL_checkstring(L, 2);

    auto type = Body::BODY_INVALID;
    Body::getConstant(typeString, type);

    luax_catchexcept(L, [&]() { self->setType(type); });
    return 0;
}

int Wrap_Body::getWorldPoint(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);

    float x_o, y_o;
    self->getWorldPoint(x, y, x_o, y_o);

    lua_pushnumber(L, x_o);
    lua_pushnumber(L, y_o);

    return 2;
}

int Wrap_Body::getWorldVector(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);

    float x_o, y_o;
    self->getWorldVector(x, y, x_o, y_o);

    lua_pushnumber(L, x_o);
    lua_pushnumber(L, y_o);

    return 2;
}

int Wrap_Body::getWorldPoints(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_remove(L, 1);

    return self->getWorldPoints(L);
}

int Wrap_Body::getLocalPoint(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);

    float x_o, y_o;
    self->getLocalPoint(x, y, x_o, y_o);

    lua_pushnumber(L, x_o);
    lua_pushnumber(L, y_o);

    return 2;
}

int Wrap_Body::getLocalVector(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);

    float x_o, y_o;
    self->getLocalVector(x, y, x_o, y_o);

    lua_pushnumber(L, x_o);
    lua_pushnumber(L, y_o);

    return 2;
}

int Wrap_Body::getLocalPoints(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_remove(L, 1);

    return self->getLocalPoints(L);
}

int Wrap_Body::getLinearVelocityFromWorldPoint(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);

    float x_o, y_o;
    self->getLinearVelocityFromWorldPoint(x, y, x_o, y_o);

    lua_pushnumber(L, x_o);
    lua_pushnumber(L, y_o);

    return 2;
}

int Wrap_Body::getLinearVelocityFromLocalPoint(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    float x    = luaL_checknumber(L, 2);
    float y    = luaL_checknumber(L, 3);

    float x_o, y_o;
    self->getLinearVelocityFromLocalPoint(x, y, x_o, y_o);

    lua_pushnumber(L, x_o);
    lua_pushnumber(L, y_o);

    return 2;
}

int Wrap_Body::isBullet(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    luax_pushboolean(L, self->isBullet());

    return 1;
}

int Wrap_Body::setBullet(lua_State* L)
{
    auto* self  = luax_checkbody(L, 1);
    bool bullet = luax_checkboolean(L, 2);

    self->setBullet(bullet);
    return 0;
}

int Wrap_Body::isActive(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    luax_pushboolean(L, self->isEnabled());

    return 1;
}

int Wrap_Body::isAwake(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    luax_pushboolean(L, self->isAwake());

    return 1;
}

int Wrap_Body::setSleepingAllowed(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    bool allow = luax_checkboolean(L, 2);

    self->setSleepingAllowed(allow);
    return 0;
}

int Wrap_Body::isSleepingAllowed(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    luax_pushboolean(L, self->isSleepingAllowed());

    return 1;
}

int Wrap_Body::setActive(lua_State* L)
{
    auto* self   = luax_checkbody(L, 1);
    bool enabled = luax_checkboolean(L, 2);

    luax_catchexcept(L, [&]() { self->setEnabled(enabled); });
    return 0;
}

int Wrap_Body::setAwake(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    bool awake = luax_checkboolean(L, 2);

    self->setAwake(awake);
    return 0;
}

int Wrap_Body::setFixedRotation(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    bool fixed = luax_checkboolean(L, 2);

    luax_catchexcept(L, [&]() { self->setFixedRotation(fixed); });
    return 0;
}

int Wrap_Body::isFixedRotation(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    luax_pushboolean(L, self->isFixedRotation());

    return 1;
}

int Wrap_Body::isTouching(lua_State* L)
{
    auto* self  = luax_checkbody(L, 1);
    auto* other = luax_checkbody(L, 2);

    luax_pushboolean(L, self->isTouching(other));
    return 1;
}

int Wrap_Body::getWorld(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    luax_pushtype(L, self->getWorld());

    return 1;
}

int Wrap_Body::getShape(lua_State* L)
{
    auto* self  = luax_checkbody(L, 1);
    auto* shape = self->getShape();

    if (shape)
        luax_pushshape(L, shape);
    else
        lua_pushnil(L);

    return 1;
}

int Wrap_Body::getShapes(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_remove(L, 1);

    int n = 0;
    luax_catchexcept(L, [&]() { n = self->getShapes(L); });
    return n;
}

int Wrap_Body::getJoints(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_remove(L, 1);

    int n = 0;
    luax_catchexcept(L, [&]() { n = self->getJoints(L); });
    return n;
}

int Wrap_Body::getContacts(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_remove(L, 1);

    int n = 0;
    luax_catchexcept(L, [&]() { n = self->getContacts(L); });
    return n;
}

int Wrap_Body::destroy(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    luax_catchexcept(L, [&]() { self->destroy(); });

    return 0;
}

int Wrap_Body::isDestroyed(lua_State* L)
{
    auto* self = luax_checktype<box2d::Body>(L, 1);
    luax_pushboolean(L, self->body == nullptr);

    return 1;
}

int Wrap_Body::setUserData(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_remove(L, 1);

    return self->setUserData(L);
}

int Wrap_Body::getUserData(lua_State* L)
{
    auto* self = luax_checkbody(L, 1);
    lua_remove(L, 1);

    return self->getUserData(L);
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "getX",                            Wrap_Body::getX                            },
    { "getY",                            Wrap_Body::getY                            },
    { "getAngle",                        Wrap_Body::getAngle                        },
    { "getPosition",                     Wrap_Body::getPosition                     },
    { "getTransform",                    Wrap_Body::getTransform                    },
    { "getLinearVelocity",               Wrap_Body::getLinearVelocity               },
    { "getWorldCenter",                  Wrap_Body::getWorldCenter                  },
    { "getLocalCenter",                  Wrap_Body::getLocalCenter                  },
    { "getAngularVelocity",              Wrap_Body::getAngularVelocity              },
    { "getKinematicState",               Wrap_Body::getKinematicState               },
    { "getMass",                         Wrap_Body::getMass                         },
    { "getInertia",                      Wrap_Body::getInertia                      },
    { "getMassData",                     Wrap_Body::getMassData                     },
    { "hasCustomMassData",               Wrap_Body::hasCustomMassData               },
    { "getAngularDamping",               Wrap_Body::getAngularDamping               },
    { "getLinearDamping",                Wrap_Body::getLinearDamping                },
    { "getGravityScale",                 Wrap_Body::getGravityScale                 },
    { "getType",                         Wrap_Body::getType                         },
    { "applyLinearImpulse",              Wrap_Body::applyLinearImpulse              },
    { "applyAngularImpulse",             Wrap_Body::applyAngularImpulse             },
    { "applyTorque",                     Wrap_Body::applyTorque                     },
    { "applyForce",                      Wrap_Body::applyForce                      },
    { "setX",                            Wrap_Body::setX                            },
    { "setY",                            Wrap_Body::setY                            },
    { "setTransform",                    Wrap_Body::setTransform                    },
    { "setLinearVelocity",               Wrap_Body::setLinearVelocity               },
    { "setAngle",                        Wrap_Body::setAngle                        },
    { "setAngularVelocity",              Wrap_Body::setAngularVelocity              },
    { "setPosition",                     Wrap_Body::setPosition                     },
    { "setKinematicState",               Wrap_Body::setKinematicState               },
    { "resetMassData",                   Wrap_Body::resetMassData                   },
    { "setMassData",                     Wrap_Body::setMassData                     },
    { "setMass",                         Wrap_Body::setMass                         },
    { "setInertia",                      Wrap_Body::setInertia                      },
    { "setAngularDamping",               Wrap_Body::setAngularDamping               },
    { "setLinearDamping",                Wrap_Body::setLinearDamping                },
    { "setGravityScale",                 Wrap_Body::setGravityScale                 },
    { "setType",                         Wrap_Body::setType                         },
    { "getWorldPoint",                   Wrap_Body::getWorldPoint                   },
    { "getWorldVector",                  Wrap_Body::getWorldVector                  },
    { "getWorldPoints",                  Wrap_Body::getWorldPoints                  },
    { "getLocalPoint",                   Wrap_Body::getLocalPoint                   },
    { "getLocalVector",                  Wrap_Body::getLocalVector                  },
    { "getLocalPoints",                  Wrap_Body::getLocalPoints                  },
    { "getLinearVelocityFromWorldPoint", Wrap_Body::getLinearVelocityFromWorldPoint },
    { "getLinearVelocityFromLocalPoint", Wrap_Body::getLinearVelocityFromLocalPoint },
    { "isBullet",                        Wrap_Body::isBullet                        },
    { "setBullet",                       Wrap_Body::setBullet                       },
    { "isActive",                        Wrap_Body::isActive                        },
    { "isAwake",                         Wrap_Body::isAwake                         },
    { "setSleepingAllowed",              Wrap_Body::setSleepingAllowed              },
    { "isSleepingAllowed",               Wrap_Body::isSleepingAllowed               },
    { "setActive",                       Wrap_Body::setActive                       },
    { "setAwake",                        Wrap_Body::setAwake                        },
    { "setFixedRotation",                Wrap_Body::setFixedRotation                },
    { "isFixedRotation",                 Wrap_Body::isFixedRotation                 },
    { "isTouching",                      Wrap_Body::isTouching                      },
    { "getWorld",                        Wrap_Body::getWorld                        },
    { "getShape",                        Wrap_Body::getShape                        },
    { "getShapes",                       Wrap_Body::getShapes                       },
    { "getJoints",                       Wrap_Body::getJoints                       },
    { "getContacts",                     Wrap_Body::getContacts                     },
    { "destroy",                         Wrap_Body::destroy                         },
    { "isDestroyed",                     Wrap_Body::isDestroyed                     },
    { "setUserData",                     Wrap_Body::setUserData                     },
    { "getUserData",                     Wrap_Body::getUserData                     }
};
// clang-format on

namespace love
{
    box2d::Body* luax_checkbody(lua_State* L, int index)
    {
        auto* body = luax_checktype<box2d::Body>(L, index);
        if (body->body == 0)
            luaL_error(L, "Attempt to use destroyed body.");
        return body;
    }

    int open_body(lua_State* L)
    {
        return luax_register_type(L, &box2d::Body::type, functions);
    }
} // namespace love
