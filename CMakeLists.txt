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

# البحث التلقائي عن مجلدات ملفات الرأس (مع طباعة النتائج للتشخيص)
file(GLOB_RECURSE BGFX_PLATFORM_H "${bgfx_cmake_SOURCE_DIR}/*/bgfx/platform.h")
file(GLOB_RECURSE BX_BX_H "${bgfx_cmake_SOURCE_DIR}/*/bx/bx.h")
file(GLOB_RECURSE BIMG_BIMG_H "${bgfx_cmake_SOURCE_DIR}/*/bimg/bimg.h")

message(STATUS "bgfx_cmake_SOURCE_DIR = ${bgfx_cmake_SOURCE_DIR}")
message(STATUS "BGFX_PLATFORM_H = ${BGFX_PLATFORM_H}")
message(STATUS "BX_BX_H = ${BX_BX_H}")
message(STATUS "BIMG_BIMG_H = ${BIMG_BIMG_H}")

foreach(H ${BGFX_PLATFORM_H} ${BX_BX_H} ${BIMG_BIMG_H})
    get_filename_component(D1 "${H}" DIRECTORY)
    get_filename_component(D2 "${D1}" DIRECTORY)
    target_include_directories(StrategyGame PRIVATE "${D2}")
endforeach()
