cmake_minimum_required(VERSION 3.16)
project(StrategyGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# bgfx
set(BGFX_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BGFX_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    bgfx_cmake
    GIT_REPOSITORY https://github.com/bkaradzic/bgfx.cmake.git
    GIT_TAG master
    GIT_SHALLOW TRUE
    GIT_SUBMODULES_RECURSE TRUE
)

# SDL2
set(SDL_TEST OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-2.30.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(bgfx_cmake SDL2)

add_executable(StrategyGame src/main.cpp)
target_link_libraries(StrategyGame PRIVATE bgfx bx bimg SDL2::SDL2)

# البحث في كل مجلد _deps (حيث تُنزَّل المكتبات)
set(DEPS_DIR "${CMAKE_BINARY_DIR}/_deps")
file(GLOB DEPS_CHILDREN LIST_DIRECTORIES true "${DEPS_DIR}/*")
message(STATUS "DEPS_CHILDREN = ${DEPS_CHILDREN}")

file(GLOB_RECURSE BGFX_PLATFORM_H "${DEPS_DIR}/platform.h")
file(GLOB_RECURSE BX_BX_H "${DEPS_DIR}/bx.h")
file(GLOB_RECURSE BIMG_BIMG_H "${DEPS_DIR}/bimg.h")

list(FILTER BGFX_PLATFORM_H INCLUDE REGEX "/bgfx/platform\\.h$")
list(FILTER BX_BX_H INCLUDE REGEX "/bx/bx\\.h$")
list(FILTER BIMG_BIMG_H INCLUDE REGEX "/bimg/bimg\\.h$")

message(STATUS "BGFX_PLATFORM_H = ${BGFX_PLATFORM_H}")
message(STATUS "BX_BX_H = ${BX_BX_H}")
message(STATUS "BIMG_BIMG_H = ${BIMG_BIMG_H}")

foreach(H ${BGFX_PLATFORM_H} ${BX_BX_H} ${BIMG_BIMG_H})
    get_filename_component(D1 "${H}" DIRECTORY)
    get_filename_component(D2 "${D1}" DIRECTORY)
    target_include_directories(StrategyGame PRIVATE "${D2}")
endforeach()
