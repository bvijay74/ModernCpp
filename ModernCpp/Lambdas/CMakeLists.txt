# =============================================================================
# CMakeLists.txt  --  build the lambdas tutorial with Clang (or GCC, MSVC)
# =============================================================================
# Pick a preset from CMakePresets.json, e.g.
#   cmake --preset windows-clang-cpp20
#   cmake --build --preset windows-clang-cpp20
# The lesson to work on is chosen in CurrentLesson.h, not here.
# =============================================================================
cmake_minimum_required(VERSION 3.21)

project(Lambdas LANGUAGES CXX)

set(LAMBDAS_CXX_STANDARD 20 CACHE STRING "C++ standard: 11, 14, 17, 20 or 23")
set_property(CACHE LAMBDAS_CXX_STANDARD PROPERTY STRINGS 11 14 17 20 23)

file(GLOB LESSON_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/lessons/*.h")

add_executable(Lambdas
    Lambdas.cpp
    CurrentLesson.h
    Tutorial.h
    ${LESSON_HEADERS}
)

set_target_properties(Lambdas PROPERTIES
    CXX_STANDARD ${LAMBDAS_CXX_STANDARD}
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Same warning level as a default Visual Studio project.
if(MSVC)
    target_compile_options(Lambdas PRIVATE /W3)
else()
    target_compile_options(Lambdas PRIVATE -Wall)
endif()
