# =============================================================================
# CMakeLists.txt  --  build the containers tutorial with Clang (or GCC, MSVC)
# =============================================================================
# Pick a preset from CMakePresets.json, e.g.
#   cmake --preset windows-clang-cpp20
#   cmake --build --preset windows-clang-cpp20
# The lesson to work on is chosen in CurrentLesson.h, not here.
# =============================================================================
cmake_minimum_required(VERSION 3.21)

project(Containers LANGUAGES CXX)

set(CONTAINERS_CXX_STANDARD 20 CACHE STRING "C++ standard: 11, 14, 17, 20 or 23")
set_property(CACHE CONTAINERS_CXX_STANDARD PROPERTY STRINGS 11 14 17 20 23)

file(GLOB LESSON_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/lessons/*.h")

add_executable(Containers
    Containers.cpp
    CurrentLesson.h
    Tutorial.h
    ${LESSON_HEADERS}
)

set_target_properties(Containers PROPERTIES
    CXX_STANDARD ${CONTAINERS_CXX_STANDARD}
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Same warning level as a default Visual Studio project.
if(MSVC)
    target_compile_options(Containers PRIVATE /W3)
else()
    target_compile_options(Containers PRIVATE -Wall)
endif()
