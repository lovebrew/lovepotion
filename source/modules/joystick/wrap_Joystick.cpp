#include "modules/joystick/wrap_Joystick.hpp"
#include "modules/joystick/wrap_JoystickModule.hpp"

#include "modules/sensor/Sensor.hpp"

using namespace love;

int Wrap_Joystick::isConected(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    lua_pushboolean(L, self->isConnected());

    return 1;
}

int Wrap_Joystick::getName(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    luax_pushstring(L, self->getName());

    return 1;
}

int Wrap_Joystick::getID(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    lua_pushinteger(L, self->getID() + 1);

    int instanceID = self->getInstanceID();

    if (instanceID >= 0)
        lua_pushinteger(L, instanceID + 1);
    else
        lua_pushnil(L);

    return 2;
}

int Wrap_Joystick::getGUID(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    luax_pushstring(L, self->getGUID());

    return 1;
}

int Wrap_Joystick::getDeviceInfo(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    int vendor = 0, product = 0, version = 0;
    self->getDeviceInfo(vendor, product, version);

    lua_pushinteger(L, vendor);
    lua_pushinteger(L, product);
    lua_pushinteger(L, version);

    return 3;
}

int Wrap_Joystick::getJoystickType(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    std::string_view type = "Unknown";
    JoystickBase::getConstant(self->getJoystickType(), type);

    luax_pushstring(L, type);

    return 1;
}

int Wrap_Joystick::getAxisCount(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    lua_pushinteger(L, self->getAxisCount());

    return 1;
}

int Wrap_Joystick::getButtonCount(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    lua_pushinteger(L, self->getButtonCount());

    return 1;
}

int Wrap_Joystick::getHatCount(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    lua_pushinteger(L, self->getHatCount());

    return 1;
}

int Wrap_Joystick::getAxis(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);
    int axis   = luaL_checkinteger(L, 2) - 1;

    auto current = (JoystickBase::GamepadAxis)axis;
    lua_pushnumber(L, self->getAxis(current));

    return 1;
}

int Wrap_Joystick::getAxes(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    std::vector<float> axes = self->getAxes();

    for (float value : axes)
        lua_pushnumber(L, value);

    return (int)axes.size();
}

int Wrap_Joystick::getHat(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);
    int hat    = luaL_checkinteger(L, 2) - 1;

    lua_pushnumber(L, 0);

    return 1;
}

int Wrap_Joystick::isDown(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    bool isTable = lua_istable(L, 2);
    int argc     = isTable ? luax_objlen(L, 2) : lua_gettop(L) - 1;

    if (!isTable && argc == 0)
        luaL_argerror(L, 2, "number or table expected");

    std::vector<JoystickBase::GamepadButton> buttons {};
    buttons.reserve(argc);

    if (isTable)
    {
        for (int index = 0; index < argc; index++)
        {
            lua_rawgeti(L, 2, index + 1);

            int button = luaL_checkinteger(L, -1) - 1;
            buttons.push_back(JoystickBase::GamepadButton(button));
            lua_pop(L, 1);
        }
    }
    else
    {
        for (int index = 0; index < argc; index++)
        {
            int button = luaL_checkinteger(L, index + 2) - 1;
            buttons.push_back(JoystickBase::GamepadButton(button));
        }
    }

    luax_pushboolean(L, self->isHeld(buttons));

    return 1;
}

int Wrap_Joystick::setPlayerIndex(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);
    int index  = luaL_checkinteger(L, 2);

    self->setPlayerIndex(index);

    return 0;
}

int Wrap_Joystick::getPlayerIndex(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    lua_pushinteger(L, self->getPlayerIndex());

    return 1;
}

int Wrap_Joystick::isGamepad(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    luax_pushboolean(L, self->isGamepad());

    return 1;
}

int Wrap_Joystick::getGamepadType(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    std::string_view type = "Unknown";
    JoystickBase::getConstant(self->getGamepadType(), type);

    luax_pushstring(L, type);

    return 1;
}

int Wrap_Joystick::getGamepadAxis(lua_State* L)
{
    auto* self       = luax_checkjoystick(L, 1);
    const char* name = luaL_checkstring(L, 2);

    JoystickBase::GamepadAxis axis;
    if (!JoystickBase::getConstant(name, axis))
        return luax_enumerror(L, "gamepad axis", JoystickBase::GamepadButtons, name);

    lua_pushnumber(L, self->getAxis(axis));

    return 1;
}

int Wrap_Joystick::isGamepadDown(lua_State* L)
{
    auto* self   = luax_checkjoystick(L, 1);
    bool isTable = lua_istable(L, 2);

    int argc = isTable ? luax_objlen(L, 2) : lua_gettop(L) - 1;

    if (!isTable && argc == 0)
        luaL_argerror(L, 2, "string or table expected");

    std::vector<JoystickBase::GamepadButton> buttons {};
    buttons.reserve(argc);

    JoystickBase::GamepadButton button;

    if (isTable)
    {
        for (int index = 0; index < argc; index++)
        {
            lua_rawgeti(L, 2, index + 1);
            const char* string = luaL_checkstring(L, -1);

            if (!JoystickBase::getConstant(string, button))
                return luax_enumerror(L, "gamepad button", string);

            buttons.push_back(button);
            lua_pop(L, 1);
        }
    }
    else
    {
        for (int index = 0; index < argc; index++)
        {
            const char* string = luaL_checkstring(L, index + 2);

            if (!JoystickBase::getConstant(string, button))
                return luax_enumerror(L, "gamepad button", string);

            buttons.push_back(button);
        }
    }

    luax_pushboolean(L, self->isHeld(buttons));

    return 1;
}

int Wrap_Joystick::getDevicePowerInfo(lua_State* L)
{
    auto* self  = luax_checkjoystick(L, 1);
    int percent = 0;

    const auto state = self->getPowerInfo(percent);
    std::string_view str {};

    if (!JoystickBase::getConstant(state, str))
        str = "unknown";

    luax_pushstring(L, str);

    if (percent >= 0)
        lua_pushnumber(L, percent);
    else
        lua_pushnil(L);

    return 2;
}

int Wrap_Joystick::getDeviceConnectionState(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    const auto state = self->getConnectionState();

    std::string_view str {};
    if (!JoystickBase::getConstant(state, str))
        str = "unknown";

    luax_pushstring(L, str);

    return 1;
}

int Wrap_Joystick::getGamepadMapping(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    const char* bindingName = luaL_checkstring(L, 2);
    JoystickBase::GamepadInput gamepadInput {};

    if (JoystickBase::getConstant(bindingName, gamepadInput.axis))
        gamepadInput.type = JoystickBase::INPUT_TYPE_AXIS;
    else if (JoystickBase::getConstant(bindingName, gamepadInput.button))
        gamepadInput.type = JoystickBase::INPUT_TYPE_BUTTON;
    else
        return luax_enumerror(L, "gamepad axis/button", bindingName);

    JoystickBase::JoystickInput joystickInput {};
    joystickInput.type = JoystickBase::INPUT_TYPE_MAX_ENUM;

    luax_catchexcept(L, [&]() { joystickInput = self->getGamepadMapping(gamepadInput); });

    if (joystickInput.type == JoystickBase::INPUT_TYPE_MAX_ENUM)
        return 0;

    std::string_view inputTypeString {};
    if (!JoystickBase::getConstant(joystickInput.type, inputTypeString))
        return luaL_error(L, "Unknown joystick input type.");

    luax_pushstring(L, inputTypeString);

    switch (joystickInput.type)
    {
        case JoystickBase::INPUT_TYPE_AXIS:
        {
            lua_pushinteger(L, joystickInput.axis);
            return 2;
        }
        case JoystickBase::INPUT_TYPE_BUTTON:
        {
            lua_pushinteger(L, joystickInput.button);
            return 2;
        }
        default:
            return luaL_error(L, "Unknown joystick input type.");
    }

    return 1;
}

int Wrap_Joystick::getGamepadMappingString(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    const auto mapping = self->getGamepadMappingString();

    if (mapping.empty())
        lua_pushnil(L);
    else
        luax_pushstring(L, mapping);

    return 1;
}

int Wrap_Joystick::isVibrationSupported(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    luax_pushboolean(L, self->isVibrationSupported());

    return 1;
}

int Wrap_Joystick::setVibration(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    bool success = false;

    if (lua_isnoneornil(L, 2))
        success = self->setVibration();
    else
    {
        float left     = luaL_checknumber(L, 2);
        float right    = luaL_optnumber(L, 3, left);
        float duration = luaL_optnumber(L, 4, -1.0f);

        success = self->setVibration(left, right, duration);
    }

    luax_pushboolean(L, success);

    return 1;
}

int Wrap_Joystick::getVibration(lua_State* L)
{
    auto* self = luax_checkjoystick(L, 1);

    float left = 0, right = 0;
    self->getVibration(left, right);

    lua_pushnumber(L, left);
    lua_pushnumber(L, right);

    return 2;
}

int Wrap_Joystick::hasSensor(lua_State* L)
{
    auto* self       = luax_checkjoystick(L, 1);
    const char* name = luaL_checkstring(L, 2);

    auto sensorType = Sensor::SENSOR_MAX_ENUM;
    if (!Sensor::getConstant(name, sensorType))
        return luax_enumerror(L, "sensor type", Sensor::SensorTypes, name);

    luax_pushboolean(L, self->hasSensor(sensorType));

    return 1;
}

int Wrap_Joystick::isSensorEnabled(lua_State* L)
{
    auto* self       = luax_checkjoystick(L, 1);
    const char* name = luaL_checkstring(L, 2);

    auto sensorType = Sensor::SENSOR_MAX_ENUM;
    if (!Sensor::getConstant(name, sensorType))
        return luax_enumerror(L, "sensor type", Sensor::SensorTypes, name);

    luax_pushboolean(L, self->isSensorEnabled(sensorType));

    return 1;
}

int Wrap_Joystick::setSensorEnabled(lua_State* L)
{
    auto* self       = luax_checkjoystick(L, 1);
    const char* name = luaL_checkstring(L, 2);

    auto sensorType = Sensor::SENSOR_MAX_ENUM;
    if (!Sensor::getConstant(name, sensorType))
        return luax_enumerror(L, "sensor type", Sensor::SensorTypes, name);

    bool enabled = luax_checkboolean(L, 3);

    luax_catchexcept(L, [&] { self->setSensorEnabled(sensorType, enabled); });

    return 0;
}

int Wrap_Joystick::getSensorData(lua_State* L)
{
    auto* self       = luax_checkjoystick(L, 1);
    const char* name = luaL_checkstring(L, 2);

    auto sensorType = Sensor::SENSOR_MAX_ENUM;
    if (!Sensor::getConstant(name, sensorType))
        return luax_enumerror(L, "sensor type", Sensor::SensorTypes, name);

    std::vector<float> data {};

    luax_catchexcept(L, [&] { data = self->getSensorData(sensorType); });

    for (float value : data)
        lua_pushnumber(L, value);

    return (int)data.size();
}

// clang-format off
static constexpr luaL_Reg functions[] = {
    { "isConected",               Wrap_Joystick::isConected               },
    { "getName",                  Wrap_Joystick::getName                  },
    { "getID",                    Wrap_Joystick::getID                    },
    { "getGUID",                  Wrap_Joystick::getGUID                  },
    { "getDeviceInfo",            Wrap_Joystick::getDeviceInfo            },
    { "getJoystickType",          Wrap_Joystick::getJoystickType          },
    { "getAxisCount",             Wrap_Joystick::getAxisCount             },
    { "getButtonCount",           Wrap_Joystick::getButtonCount           },
    { "getHatCount",              Wrap_Joystick::getHatCount              },
    { "getAxis",                  Wrap_Joystick::getAxis                  } ,
    { "getAxes",                 Wrap_Joystick::getAxes                  },
    { "getHat",                  Wrap_Joystick::getHat                   },
    { "isDown",                  Wrap_Joystick::isDown                   },
    { "setPlayerIndex",          Wrap_Joystick::setPlayerIndex           },
    { "getPlayerIndex",          Wrap_Joystick::getPlayerIndex           },
    { "isGamepad",               Wrap_Joystick::isGamepad                },
    { "getGamepadType",          Wrap_Joystick::getGamepadType           },
    { "getGamepadAxis",          Wrap_Joystick::getGamepadAxis           },
    { "isGamepadDown",           Wrap_Joystick::isGamepadDown            },
    { "getDevicePowerInfo",      Wrap_Joystick::getDevicePowerInfo       },
    { "getDeviceConnectionState",Wrap_Joystick::getDeviceConnectionState },
    { "getGamepadMapping",       Wrap_Joystick::getGamepadMapping        },
    { "getGamepadMappingString", Wrap_Joystick::getGamepadMappingString  },
    { "isVibrationSupported",    Wrap_Joystick::isVibrationSupported     },
    { "setVibration",            Wrap_Joystick::setVibration             },
    { "getVibration",            Wrap_Joystick::getVibration             },
    { "hasSensor",               Wrap_Joystick::hasSensor                },
    { "isSensorEnabled",         Wrap_Joystick::isSensorEnabled          },
    { "setSensorEnabled",        Wrap_Joystick::setSensorEnabled         },
    { "getSensorData",           Wrap_Joystick::getSensorData            },
    { "getConnectedIndex",       Wrap_JoystickModule::getIndex           }
};

#if !defined(__WIIU__)
static constexpr std::span<luaL_Reg> extFunctions = {};
#else
#include "modules/joystick/kpad/Joystick.hpp"

int Wrap_Joystick::getPosition(lua_State*L)
{
    auto* base = luax_checkjoystick(L, 1);
    const auto type = base->getGamepadType();

    if (type != GAMEPAD_TYPE_NINTENDO_WII_REMOTE && type != GAMEPAD_TYPE_NINTENDO_WII_REMOTE_NUNCHUK)
        return luaL_error(L, "Invalid controller! Must be of type Wii Remote.");

    auto position = ((kpad::Joystick*)base)->getPosition();

    lua_pushnumber(L, position.x);
    lua_pushnumber(L, position.y);

    return 2;
}

int Wrap_Joystick::getAngle(lua_State*L)
{
    auto* base = luax_checkjoystick(L, 1);
    const auto type = base->getGamepadType();

    if (type != GAMEPAD_TYPE_NINTENDO_WII_REMOTE && type != GAMEPAD_TYPE_NINTENDO_WII_REMOTE_NUNCHUK)
        return luaL_error(L, "Invalid controller! Must be of type Wii Remote.");

    auto angle = ((kpad::Joystick*)base)->getAngle();

    lua_pushnumber(L, angle.x);
    lua_pushnumber(L, angle.y);

    return 2;
}

static constexpr luaL_Reg extFunctions[] = {
    { "getPosition", Wrap_Joystick::getPosition },
    { "getAngle",    Wrap_Joystick::getAngle    }
};
#endif
// clang-format on

namespace love
{
    JoystickBase* luax_checkjoystick(lua_State* L, int index)
    {
        return luax_checktype<JoystickBase>(L, index);
    }

    int open_joystick(lua_State* L)
    {
        return luax_register_type(L, &JoystickBase::type, functions, extFunctions);
    }
} // namespace love
