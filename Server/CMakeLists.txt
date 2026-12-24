cmake_minimum_required(VERSION 3.20)
project(GameServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ---------- zlib (built from source) ----------
set(ZLIB_BUILD_SHARED  OFF CACHE BOOL "" FORCE)
set(ZLIB_BUILD_STATIC  ON  CACHE BOOL "" FORCE)
set(ZLIB_BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(ZLIB_INSTALL       OFF CACHE BOOL "" FORCE)
FetchContent_Declare(ZLIB
    GIT_REPOSITORY https://github.com/madler/zlib.git
    GIT_TAG        v1.3.2
    OVERRIDE_FIND_PACKAGE)   # makes IXWebSocket's find_package(ZLIB) use this one
FetchContent_MakeAvailable(ZLIB)
if(NOT TARGET ZLIB::ZLIB)
    add_library(ZLIB::ZLIB ALIAS zlibstatic)
endif()

# ---------- Mbed TLS (built from source) ----------
set(ENABLE_PROGRAMS OFF CACHE BOOL "" FORCE)
set(ENABLE_TESTING  OFF CACHE BOOL "" FORCE)
FetchContent_Declare(mbedtls
    URL https://github.com/Mbed-TLS/mbedtls/releases/download/mbedtls-3.6.8/mbedtls-3.6.8.tar.bz2)
FetchContent_MakeAvailable(mbedtls)

# Point IXWebSocket's FindMbedTLS at the targets built above
set(MBEDTLS_INCLUDE_DIRS "${mbedtls_SOURCE_DIR}/include" CACHE PATH "" FORCE)
set(MBEDTLS_VERSION_GREATER_THAN_3 "${mbedtls_SOURCE_DIR}/include" CACHE PATH "" FORCE)
set(MBEDTLS_LIBRARY  mbedtls    CACHE STRING "" FORCE)
set(MBEDX509_LIBRARY mbedx509   CACHE STRING "" FORCE)
set(MBEDCRYPTO_LIBRARY mbedcrypto CACHE STRING "" FORCE)

# ---------- IXWebSocket ----------
set(USE_TLS      ON CACHE BOOL "" FORCE)
set(USE_MBED_TLS ON CACHE BOOL "" FORCE)
set(USE_ZLIB     ON CACHE BOOL "" FORCE)
set(IXWEBSOCKET_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(ixwebsocket
    GIT_REPOSITORY https://github.com/machinezone/IXWebSocket.git
    GIT_TAG        v13.0.0)
FetchContent_MakeAvailable(ixwebsocket)

# ---------- RapidJSON (header only) ----------
# SOURCE_SUBDIR points nowhere on purpose: download only, skip its CMakeLists
FetchContent_Declare(rapidjson
    GIT_REPOSITORY https://github.com/Tencent/rapidjson.git
    GIT_TAG        297637bc0a0f00dc504dbc1a47ebdaa577f8ae19
    SOURCE_SUBDIR  none)
FetchContent_MakeAvailable(rapidjson)

# ---------- Server ----------
file(GLOB_RECURSE SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)
add_executable(GameServer ${SOURCES})

# Mirror the src/ folder tree in the IDE (Visual Studio filters, Xcode/CLion groups)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src"
             PREFIX "src"
             FILES ${SOURCES})

target_include_directories(GameServer PRIVATE src "${rapidjson_SOURCE_DIR}/include")
target_link_libraries(GameServer PRIVATE ixwebsocket)

if(MSVC)
    target_compile_options(GameServer PRIVATE /utf-8)
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT GameServer)
    set_target_properties(GameServer PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endif()

# COMMAND
#cmake -S . -B build
#cmake --build build --config Debug
#build\Debug\GameServer.exe