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

target_include_directories(StrategyGame PRIVATE
    ${bgfx_cmake_SOURCE_DIR}/bgfx/include
    ${bgfx_cmake_SOURCE_DIR}/bx/include
    ${bgfx_cmake_SOURCE_DIR}/bimg/include
)

# تشخيص: يظهر في سجل البناء
message(STATUS "SRC = ${bgfx_cmake_SOURCE_DIR}")
if(EXISTS "${bgfx_cmake_SOURCE_DIR}/bgfx/include/bgfx/platform.h")
    message(STATUS "FOUND platform.h")
else()
    message(STATUS "MISSING platform.h")
endif()
