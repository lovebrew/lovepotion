#include "modules/physics/box2d/wrap_Physics.hpp"
#include "modules/physics/box2d/joint/wrap_DistanceJoint.hpp"
#include "modules/physics/box2d/joint/wrap_FrictionJoint.hpp"
#include "modules/physics/box2d/joint/wrap_PulleyJoint.hpp"
#include "modules/physics/box2d/shape/wrap_ChainShape.hpp"
#include "modules/physics/box2d/shape/wrap_CircleShape.hpp"
#include "modules/physics/box2d/shape/wrap_EdgeShape.hpp"
#include "modules/physics/box2d/shape/wrap_PolygonShape.hpp"
#include "modules/physics/box2d/wrap_Body.hpp"
#include "modules/physics/box2d/wrap_Contact.hpp"
#include "modules/physics/box2d/wrap_Joint.hpp"
#include "modules/physics/box2d/wrap_Shape.hpp"
#include "modules/physics/box2d/wrap_World.hpp"

using namespace love;

#define instance() (Module::getInstance<box2d::Physics>(Module::M_PHYSICS))

int Wrap_Physics::newWorld(lua_State* L)
{
    float gx   = luaL_optnumber(L, 1, 0);
    float gy   = luaL_optnumber(L, 1, 0);
    bool sleep = luax_optboolean(L, 3, true);

    box2d::World* world = nullptr;
    luax_catchexcept(L, [&]() { world = instance()->newWorld(gx, gy, sleep); });

    luax_pushtype(L, world);
    world->release();
    return 1;
}

int Wrap_Physics::newBody(lua_State* L)
{
    auto* world = luax_checkworld(L, 1);
    float x     = luaL_optnumber(L, 2, 0.0f);
    float y     = luaL_optnumber(L, 3, 0.0f);

    auto type              = Body::BODY_STATIC;
    const char* typeString = lua_isnoneornil(L, 4) ? 0 : lua_tostring(L, 4);
    if (typeString && !Body::getConstant(typeString, type))
        return luax_enumerror(L, "Body type", Body::BodyTypes, typeString);

    box2d::Body* body = nullptr;
    luax_catchexcept(L, [&]() { body = instance()->newBody(world, x, y, type); });

    luax_pushtype(L, body);
    body->release();
    return 1;
}

// clang-format off
static constexpr luaL_Reg functions[] =
{
    { "newWorld", Wrap_Physics::newWorld },
    { "newBody",  Wrap_Physics::newBody  }
};

static constexpr lua_CFunction types[] =
{
    love::open_world,
    love::open_contact,
    love::open_body,
    love::open_shape,
    love::open_circleshape,
    love::open_polygonshape,
    love::open_edgeshape,
    love::open_chainshape,
    love::open_joint,
    love::open_distancejoint,
    love::open_pulleyjoint,
    love::open_frictionjoint
};
// clang-format on

int Wrap_Physics::open(lua_State* L)
{
    auto* instance = instance();
    if (instance == nullptr)
        luax_catchexcept(L, [&]() { instance = new box2d::Physics(); });
    else
        instance->retain();

    WrappedModule module {};
    module.instance  = instance;
    module.name      = "physics";
    module.type      = &Module::type;
    module.functions = functions;
    module.types     = types;

    return luax_register_module(L, module);
}
