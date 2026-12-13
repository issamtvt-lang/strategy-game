cmake_minimum_required(VERSION 3.16)
project(StrategyGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# المكتبات تأتي من vcpkg (مدير حزم رسمي) بدل بنائها يدوياً
find_package(SDL2 CONFIG REQUIRED)
find_package(bgfx CONFIG REQUIRED)

# أداة ترجمة الـ shaders (shaderc) التي توفّرها ميزة tools في vcpkg
file(GLOB SHADERC_CANDIDATES "${CMAKE_BINARY_DIR}/vcpkg_installed/*/tools/bgfx/shaderc*")
if(SHADERC_CANDIDATES)
    list(GET SHADERC_CANDIDATES 0 SHADERC_PATH)
    message(STATUS "SHADERC_PATH = ${SHADERC_PATH}")
else()
    message(WARNING "SHADERC_PATH not found")
endif()

add_executable(StrategyGame src/main.cpp)

target_link_libraries(StrategyGame PRIVATE SDL2::SDL2)
target_link_libraries(StrategyGame PRIVATE bgfx::bgfx)
if(TARGET bgfx::bx)
    target_link_libraries(StrategyGame PRIVATE bgfx::bx)
endif()
if(TARGET bgfx::bimg)
    target_link_libraries(StrategyGame PRIVATE bgfx::bimg)
endif()
