# CMakeList.txt : CMake project for BestshaftSparseSolver, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.16)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project(BestshaftSparseSolver
    VERSION 1.0.0
    LANGUAGES C CXX
)

# C17 & CPP20 use
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# define _CRT_SECURE_NO_WARNING
add_compile_definitions(_CRT_SECURE_NO_WARNINGS)

# control where the static and shared libraries are built so that on windows
# we don't need to tinker with the path to run the executable
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

# Add custom targets
add_custom_target(PrecompiledHeaders SOURCES
    src/Stable.h
)
add_custom_target(AStyle SOURCES
    .astylerc
)

# Find external libs
set(Boost_NO_WARN_NEW_VERSIONS ON)
find_package(Boost 1.80.0 COMPONENTS program_options filesystem REQUIRED)
find_package(Eigen3 CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(PThreads4W REQUIRED)

# Include directories
include_directories(${Boost_INCLUDE_DIR})
include_directories(${PThreads4W_INCLUDE_DIR})

# Add my own libs
add_library(bbs_static STATIC
    src/bestshaft_sparse_solver.h
    src/bestshaft_sparse_solver.cpp
)
target_precompile_headers(bbs_static PRIVATE
    src/Stable.h
)
target_link_libraries(bbs_static PRIVATE
    spdlog::spdlog
    spdlog::spdlog_header_only
    Eigen3::Eigen
    ${Boost_LIBRARIES}
)

# Add source to this project's executable.
add_executable(bbs
    src/main.cpp
)
target_link_libraries(bbs PRIVATE
    bbs_static
)
target_precompile_headers(bbs REUSE_FROM
    bbs_static
)

# Tests
add_executable(bbs_tests
    src/tests.cpp
)
target_link_libraries(bbs_tests PRIVATE
    bbs_static
    GTest::gmock
    GTest::gtest 
    GTest::gmock_main
    GTest::gtest_main
)
target_precompile_headers(bbs_tests REUSE_FROM
    bbs_static
)

# TODO: Add tests and install targets if needed.
