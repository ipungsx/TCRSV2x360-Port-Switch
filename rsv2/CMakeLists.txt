# rsv2 - Tom Clancy's Rainbow Six: Vegas 2 (Xbox 360) on the Nintendo Switch, as a homebrew NRO.
#
# Configure (Switch; rsv2/tools/build_linux.sh does all of this):
#   cmake -S rsv2 -B rsv2/out/sw -G Ninja -DCMAKE_BUILD_TYPE=Release \
#     -DCMAKE_TOOLCHAIN_FILE=tools/switch/cmake/switch-devkitA64.cmake \
#     -DREXSDK_DIR=$PWD/sdk -DRSV2_GEN_DIR=$PWD/rsv2/recomp/generated/default -DREXGLUE_SWITCH_DEKO3D=ON
#   cmake --build rsv2/out/sw

cmake_minimum_required(VERSION 3.25)
project(rsv2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(cmake/rsv2_switch.cmake)

set(RSV2_SOURCES
    src/main.cpp
    src/rsv2_achievements.cpp
    src/rsv2_cpu.cpp
    src/rsv2_digimask_stubs.cpp
    src/rsv2_shader_dump.cpp
    src/rsv2_shaders.cpp
    src/rsv2_menu.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../shaders/ds_shader_library.cpp
)
if(REXGLUE_SWITCH_DEKO3D)
    list(APPEND RSV2_SOURCES src/rsv2_gpu.cpp)
endif()

add_executable(rsv2 ${RSV2_SOURCES})

if(REXGLUE_SWITCH_DEKO3D)
    rsv2_setup_target(rsv2)
    rexglue_switch_add_deko3d(rsv2)
    target_compile_definitions(rsv2 PRIVATE RSV2_DEKO3D=1)
else()
    rsv2_setup_target(rsv2 GPU_PLUGINS xenos)
endif()

target_include_directories(rsv2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../shaders
                           ${REXSDK_DIR}/thirdparty/xxHash)

set(RSV2_VERSION "0.1.16")
execute_process(COMMAND git rev-parse --short=10 HEAD WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
                OUTPUT_VARIABLE RSV2_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
if(NOT RSV2_COMMIT)
    set(RSV2_COMMIT "unknown")
endif()
target_compile_definitions(rsv2 PRIVATE RSV2_VERSION="${RSV2_VERSION}" RSV2_COMMIT="${RSV2_COMMIT}")

option(RSV2_DEPURACION "Debug modes: ZL + ZR shortcuts, telemetria.flag" OFF)
target_compile_definitions(rsv2 PRIVATE RSV2_DEPURACION=$<BOOL:${RSV2_DEPURACION}>)

if(REXGLUE_PLATFORM_SWITCH)
    option(RSV2_ICON_DEL_DISCO "Homebrew menu icon from your own disc (assets/icon.jpg)" ON)
    set(RSV2_ICON "${CMAKE_CURRENT_SOURCE_DIR}/res/icon.jpg")
    if(RSV2_ICON_DEL_DISCO AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.jpg")
        set(RSV2_ICON "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.jpg")
    endif()
    message(STATUS "rsv2: icon ${RSV2_ICON}")
    rexglue_switch_add_nro(rsv2
        NAME "Rainbow Six: Vegas 2"
        AUTHOR "Ipungsx"
        VERSION "${RSV2_VERSION}"
        ICON "${RSV2_ICON}")
endif()
