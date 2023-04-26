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
add_compile_options(/openmp)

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
#find_package(spdlog CONFIG REQUIRED)
#find_package(PThreads4W REQUIRED)
find_package(OpenMP 2.0 REQUIRED)
find_package(VTK REQUIRED)

if (OpenMP_FOUND)
    message("-- Setting OpenMP compile flags")

    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
    set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
endif()

# Include directories
include_directories(${Boost_INCLUDE_DIRS})
#include_directories(${PThreads4W_INCLUDE_DIR})

# Include the VTK headers
include(${VTK_USE_FILE})

# Add my own libs
add_library(bss_static STATIC
    src/bestshaft_sparse_solver.h
    src/bestshaft_sparse_solver.cpp
)
target_precompile_headers(bss_static PRIVATE
    src/Stable.h
)
target_link_libraries(bss_static PRIVATE
    #spdlog::spdlog
    #spdlog::spdlog_header_only
    Eigen3::Eigen
    ${VTK_LIBRARIES}
    ${Boost_LIBRARIES}
)

# Add source to this project's executable.
add_executable(bss
    src/main.cpp
)
target_link_libraries(bss PRIVATE
    bss_static
)
target_precompile_headers(bss REUSE_FROM
    bss_static
)

# Tests
add_executable(bss_tests
    src/tests.cpp
)
target_link_libraries(bss_tests PRIVATE
    bss_static
    GTest::gmock
    GTest::gtest 
    GTest::gmock_main
    GTest::gtest_main
)
target_precompile_headers(bss_tests REUSE_FROM
    bss_static
)