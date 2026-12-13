cmake_minimum_required(VERSION 3.13)

project(lovepotion
    LANGUAGES C CXX
    VERSION 3.1.0
    DESCRIPTION "LÖVE For Nintendo Homebrew"
)

add_executable(${PROJECT_NAME})
dkp_target_generate_symbol_list(${PROJECT_NAME})

include(FetchContent)
find_package(Git QUIET)
find_package(Patch REQUIRED)
find_package(PkgConfig REQUIRED)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Wno-psabi
    $<$<CONFIG:Debug>:-Og>
    $<$<CONFIG:Release>:-O2>
    $<$<COMPILE_LANGUAGE:CXX>:-fexceptions -fno-rtti>
)
target_compile_definitions(${PROJECT_NAME} PRIVATE
    LOVE_POTION_VERSION_STRING="${PROJECT_VERSION}"
    LOVE_VERSION_STRING="12.0"
    $<$<CONFIG:Debug>:__DEBUG__>
)

set(APP_TITLE "LÖVE Potion")
if(GIT_FOUND AND EXISTS "${PROJECT_SOURCE_DIR}/.git")
    execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE COMMIT_HASH
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND COMMIT_HASH)
        set(APP_TITLE "${APP_TITLE} (${COMMIT_HASH})")
    endif()
endif()

pkg_check_modules(liblz4  REQUIRED IMPORTED_TARGET liblz4)
pkg_check_modules(lua51   REQUIRED IMPORTED_TARGET lua51)
pkg_check_modules(libcurl REQUIRED IMPORTED_TARGET libcurl)

# Static library that links against Lua 5.1
function(add_lua_library name)
    add_library(${name} ${ARGN})
    target_link_libraries(${name} PkgConfig::lua51)
endfunction()

function(add_library_from_dir name dir)
    file(GLOB_RECURSE sources  CONFIGURE_DEPENDS "${dir}/*.c" "${dir}/*.cpp")
    add_library(${name} ${sources})
    if(ARGN)
        target_include_directories(${name} PUBLIC ${ARGN})
    endif()
endfunction()

add_lua_library(luabit libraries/luabit/bit.c)

add_lua_library(lua53
    libraries/lua53/l53strlib.c
    libraries/lua53/lutf8lib.c
)

set(LUASOCKET_COPY_DIR ${CMAKE_CURRENT_BINARY_DIR})
file(COPY libraries/luasocket DESTINATION ${LUASOCKET_COPY_DIR})
add_library(luasocket
     ${LUASOCKET_COPY_DIR}/luasocket/luasocket.hpp
     ${LUASOCKET_COPY_DIR}/luasocket/luasocket.cpp
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/auxiliar.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/auxiliar.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/buffer.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/buffer.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/compat.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/compat.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/except.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/except.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/inet.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/inet.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/io.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/io.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/ltn12.lua
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/luasocket.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/luasocket.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/mime.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/mime.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/options.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/options.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/pierror.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/select.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/select.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/smtp.lua
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/socket.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/tcp.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/tcp.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/timeout.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/timeout.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/udp.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/udp.h
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/usocket.c
     ${LUASOCKET_COPY_DIR}/luasocket/libluasocket/usocket.h
)
target_link_libraries(luasocket PRIVATE PkgConfig::lua51)
target_include_directories(luasocket PRIVATE libraries/lua53)

add_library(luahttps
    libraries/luahttps/src/common/config.h
    libraries/luahttps/src/common/Connection.h
    libraries/luahttps/src/common/ConnectionClient.h
    libraries/luahttps/src/common/HTTPRequest.cpp
    libraries/luahttps/src/common/HTTPRequest.h
    libraries/luahttps/src/common/HTTPS.cpp
    libraries/luahttps/src/common/HTTPS.h
    libraries/luahttps/src/common/HTTPSClient.cpp
    libraries/luahttps/src/common/HTTPSClient.h
    libraries/luahttps/src/common/LibraryLoader.h
    libraries/luahttps/src/common/PlaintextConnection.cpp
    libraries/luahttps/src/common/PlaintextConnection.h
    libraries/luahttps/src/generic/CurlClient.cpp
    libraries/luahttps/src/generic/CurlClient.h
    libraries/luahttps/src/generic/LinktimeLibraryLoader.cpp
    libraries/luahttps/src/lua/main.cpp
)
target_compile_definitions(luahttps PRIVATE HTTPS_LIBRARY_LOADER_LINKTIME=1)
target_link_libraries(luahttps PRIVATE PkgConfig::lua51)

pkg_check_modules(libcurl REQUIRED IMPORTED_TARGET libcurl)

target_include_directories(${PROJECT_NAME} PRIVATE
    include
    platform
    libraries/box2d
    libraries/dr
    libraries/qoi
    libraries/stb
    libraries/lua53
    libraries/noise1234
    libraries/lodepng
    libraries/luasocket
    libraries/luahttps
    libraries/physfs
    libraries/wuff
    libraries/utf8
    libraries/ddsparse
    libraries/simplewebp
)

add_library_from_dir(love_physfs libraries/physfs)
add_library_from_dir(wuff        libraries/wuff)
add_library_from_dir(noise1234   libraries/noise1234)
add_library_from_dir(lodepng     libraries/lodepng)
add_library_from_dir(ddsparse    libraries/ddsparse)
add_library_from_dir(love_box2d  libraries/box2d include libraries)


# find source -type f -name \*.cpp | clip
target_sources(${PROJECT_NAME} PRIVATE
    source/main.cpp
    source/common/b64.cpp
    source/common/Data.cpp
    source/common/debug.cpp
    source/common/float.cpp
    source/common/luax.cpp
    source/common/memory.cpp
    source/common/Matrix.cpp
    source/common/Message.cpp
    source/common/Module.cpp
    source/common/Object.cpp
    source/common/pixelformat.cpp
    source/common/Reference.cpp
    source/common/screen.cpp
    source/common/delay.cpp
    source/common/Stream.cpp
    source/common/types.cpp
    source/common/Variant.cpp
    source/utility/guid.cpp
    source/modules/audio/Audio.cpp
    source/modules/audio/null/Audio.cpp
    source/modules/audio/null/Source.cpp
    source/modules/audio/null/RecordingDevice.cpp
    source/modules/audio/dsp/Pool.cpp
    source/modules/audio/dsp/Audio.cpp
    source/modules/audio/dsp/Source.cpp
    source/modules/audio/RecordingDevice.cpp
    source/modules/audio/Source.cpp
    source/modules/audio/wrap_Audio.cpp
    source/modules/audio/wrap_RecordingDevice.cpp
    source/modules/audio/wrap_Source.cpp
    source/modules/data/ByteData.cpp
    source/modules/data/CompressedData.cpp
    source/modules/data/DataModule.cpp
    source/modules/data/DataStream.cpp
    source/modules/data/DataView.cpp
    source/modules/data/wrap_ByteData.cpp
    source/modules/data/wrap_CompressedData.cpp
    source/modules/data/wrap_Data.cpp
    source/modules/data/wrap_DataModule.cpp
    source/modules/data/wrap_DataView.cpp
    source/modules/event/Event.cpp
    source/modules/event/wrap_Event.cpp
    source/modules/filesystem/FileData.cpp
    source/modules/filesystem/File.cpp
    source/modules/filesystem/Filesystem.cpp
    source/modules/filesystem/NativeFile.cpp
    source/modules/filesystem/physfs/PhysfsIO.cpp
    source/modules/filesystem/wrap_File.cpp
    source/modules/filesystem/wrap_FileData.cpp
    source/modules/filesystem/wrap_Filesystem.cpp
    source/modules/filesystem/wrap_NativeFile.cpp
    source/modules/font/Font.cpp
    source/modules/font/GlyphData.cpp
    source/modules/font/Rasterizer.cpp
    source/modules/font/TextShaper.cpp
    source/modules/font/GenericShaper.cpp
    source/modules/font/wrap_Font.cpp
    source/modules/font/wrap_Rasterizer.cpp
    source/modules/font/wrap_GlyphData.cpp
    source/modules/graphics/ShaderStage.cpp
    source/modules/graphics/Buffer.cpp
    source/modules/graphics/Graphics.cpp
    source/modules/graphics/FontBase.cpp
    source/modules/graphics/Mesh.cpp
    source/modules/graphics/ParticleSystem.cpp
    source/modules/graphics/Polyline.cpp
    source/modules/graphics/TextBatch.cpp
    source/modules/graphics/renderstate.cpp
    source/modules/graphics/samplerstate.cpp
    source/modules/graphics/Shader.cpp
    source/modules/graphics/SpriteBatch.cpp
    source/modules/graphics/wrap_SpriteBatch.cpp
    source/modules/graphics/Quad.cpp
    source/modules/graphics/Volatile.cpp
    source/modules/graphics/vertex.cpp
    source/modules/graphics/wrap_Buffer.cpp
    source/modules/graphics/wrap_Graphics.cpp
    source/modules/graphics/wrap_Mesh.cpp
    source/modules/graphics/wrap_ParticleSystem.cpp
    source/modules/graphics/wrap_Texture.cpp
    source/modules/graphics/wrap_TextBatch.cpp
    source/modules/graphics/wrap_Font.cpp
    source/modules/graphics/wrap_Quad.cpp
    source/modules/graphics/Texture.cpp
    source/modules/image/CompressedImageData.cpp
    source/modules/image/CompressedSlice.cpp
    source/modules/image/FormatHandler.cpp
    source/modules/image/Image.cpp
    source/modules/image/ImageData.cpp
    source/modules/image/ImageDataBase.cpp
    source/modules/image/wrap_CompressedImageData.cpp
    source/modules/image/wrap_Image.cpp
    source/modules/image/wrap_ImageData.cpp
    source/modules/joystick/JoystickModule.cpp
    source/modules/joystick/wrap_Joystick.cpp
    source/modules/joystick/wrap_JoystickModule.cpp
    source/modules/keyboard/wrap_Keyboard.cpp
    source/modules/love/love.cpp
    source/modules/math/BezierCurve.cpp
    source/modules/math/MathModule.cpp
    source/modules/math/RandomGenerator.cpp
    source/modules/math/Transform.cpp
    source/modules/math/wrap_BezierCurve.cpp
    source/modules/math/wrap_MathModule.cpp
    source/modules/math/wrap_RandomGenerator.cpp
    source/modules/math/wrap_Transform.cpp
    source/modules/physics/Body.cpp
    source/modules/physics/Joint.cpp
    source/modules/physics/Shape.cpp
    source/modules/physics/box2d/World.cpp
    source/modules/physics/box2d/Contact.cpp
    source/modules/physics/box2d/Body.cpp
    source/modules/physics/box2d/Joint.cpp
    source/modules/physics/box2d/Shape.cpp
    source/modules/physics/box2d/Physics.cpp
    source/modules/physics/box2d/wrap_Body.cpp
    source/modules/physics/box2d/wrap_Contact.cpp
    source/modules/physics/box2d/wrap_Joint.cpp
    source/modules/physics/box2d/wrap_Shape.cpp
    source/modules/physics/box2d/wrap_Physics.cpp
    source/modules/physics/box2d/wrap_World.cpp
    source/modules/physics/box2d/shape/CircleShape.cpp
    source/modules/physics/box2d/shape/wrap_CircleShape.cpp
    source/modules/physics/box2d/shape/ChainShape.cpp
    source/modules/physics/box2d/shape/wrap_ChainShape.cpp
    source/modules/physics/box2d/shape/EdgeShape.cpp
    source/modules/physics/box2d/shape/wrap_EdgeShape.cpp
    source/modules/physics/box2d/shape/PolygonShape.cpp
    source/modules/physics/box2d/shape/wrap_PolygonShape.cpp
    source/modules/physics/box2d/joint/DistanceJoint.cpp
    source/modules/physics/box2d/joint/FrictionJoint.cpp
    source/modules/physics/box2d/joint/GearJoint.cpp
    source/modules/physics/box2d/joint/MotorJoint.cpp
    source/modules/physics/box2d/joint/MouseJoint.cpp
    source/modules/physics/box2d/joint/PrismaticJoint.cpp
    source/modules/physics/box2d/joint/PulleyJoint.cpp
    source/modules/physics/box2d/joint/RevoluteJoint.cpp
    source/modules/physics/box2d/joint/RopeJoint.cpp
    source/modules/physics/box2d/joint/WeldJoint.cpp
    source/modules/physics/box2d/joint/WheelJoint.cpp
    source/modules/physics/box2d/joint/wrap_DistanceJoint.cpp
    source/modules/physics/box2d/joint/wrap_FrictionJoint.cpp
    source/modules/physics/box2d/joint/wrap_GearJoint.cpp
    source/modules/physics/box2d/joint/wrap_MotorJoint.cpp
    source/modules/physics/box2d/joint/wrap_MouseJoint.cpp
    source/modules/physics/box2d/joint/wrap_PrismaticJoint.cpp
    source/modules/physics/box2d/joint/wrap_PulleyJoint.cpp
    source/modules/physics/box2d/joint/wrap_RevoluteJoint.cpp
    source/modules/physics/box2d/joint/wrap_RopeJoint.cpp
    source/modules/physics/box2d/joint/wrap_WeldJoint.cpp
    source/modules/physics/box2d/joint/wrap_WheelJoint.cpp
    source/modules/sensor/Sensor.cpp
    source/modules/sensor/wrap_Sensor.cpp
    source/modules/sound/Decoder.cpp
    source/modules/sound/Sound.cpp
    source/modules/sound/SoundData.cpp
    source/modules/sound/wrap_Decoder.cpp
    source/modules/sound/wrap_Sound.cpp
    source/modules/sound/wrap_SoundData.cpp
    source/modules/system/wrap_System.cpp
    source/modules/thread/Channel.cpp
    source/modules/thread/LuaThread.cpp
    source/modules/thread/Thread.cpp
    source/modules/thread/Threadable.cpp
    source/modules/thread/ThreadModule.cpp
    source/modules/thread/wrap_Channel.cpp
    source/modules/thread/wrap_LuaThread.cpp
    source/modules/thread/wrap_Thread.cpp
    source/modules/timer/wrap_Timer.cpp
    source/modules/touch/Touch.cpp
    source/modules/touch/wrap_Touch.cpp
    source/modules/window/wrap_Window.cpp
    source/modules/window/Window.cpp
    source/modules/data/misc/Compressor.cpp
    source/modules/data/misc/HashFunction.cpp
    source/modules/filesystem/physfs/File.cpp
    source/modules/filesystem/physfs/Filesystem.cpp
    source/modules/sound/lullaby/FLACDecoder.cpp
    source/modules/sound/lullaby/ModPlugDecoder.cpp
    source/modules/sound/lullaby/MP3Decoder.cpp
    source/modules/sound/lullaby/VorbisDecoder.cpp
    source/modules/sound/lullaby/WaveDecoder.cpp
)

if(NINTENDO_3DS)
    add_subdirectory(platform/ctr)

    target_sources(${PROJECT_NAME} PRIVATE
        source/modules/image/magpie/PNGHandler.cpp
        source/modules/image/magpie/STBHandler.cpp
        source/modules/image/magpie/DDSHandler.cpp
        source/modules/image/magpie/WEBPHandler.cpp
        source/modules/image/magpie/QOIHandler.cpp
        source/modules/image/magpie/TileImage.cpp
        source/modules/image/magpie/T3XHandler.cpp
    )
endif()

if (NINTENDO_SWITCH OR NINTENDO_WIIU)
    find_package(Freetype REQUIRED)

    if (NINTENDO_SWITCH)
        add_subdirectory(platform/hac)
    else()
        wut_create_rpx(${PROJECT_NAME})
        add_subdirectory(platform/cafe)
    endif()

    target_sources(${PROJECT_NAME} PRIVATE
        source/modules/image/magpie/ASTCHandler.cpp
        source/modules/image/magpie/DDSHandler.cpp
        source/modules/image/magpie/KTXHandler.cpp
        source/modules/image/magpie/PKMHandler.cpp
        source/modules/image/magpie/PNGHandler.cpp
        source/modules/image/magpie/WEBPHandler.cpp
        source/modules/image/magpie/QOIHandler.cpp
        source/modules/image/magpie/STBHandler.cpp
        source/modules/font/freetype/Font.cpp
        source/modules/font/freetype/TrueTypeRasterizer.cpp
        source/modules/graphics/freetype/Font.cpp
    )
endif()

if (NINTENDO_WIIU)
    target_link_libraries(${PROJECT_NAME} PRIVATE vorbisfile vorbis)
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE vorbisidec)
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${APP_LIBS} z luabit lua53 ogg modplug luahttps PkgConfig::libcurl luasocket
    love_physfs wuff noise1234 lodepng PkgConfig::lua51 PkgConfig::liblz4
    love_box2d
)
