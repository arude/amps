cmake_minimum_required(VERSION 4.2)

# ---- Project ----

project(
  amps
  VERSION 0.1
  LANGUAGES CXX
)

if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
  message(
    FATAL_ERROR
      "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there."
  )
endif()

# clang-tidy and editors use the compilation database.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---- Language standard ----

# Ask the toolchain for C++26 support rather than guessing from its version.
if("cxx_std_26" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
  set(amps_default_standard 26)
else()
  set(amps_default_standard 23)
endif()

set(AMPS_CXX_STANDARD ${amps_default_standard} CACHE STRING "C++ standard to build with")
set_property(CACHE AMPS_CXX_STANDARD PROPERTY STRINGS 23 26)
message(STATUS "amps: building as C++${AMPS_CXX_STANDARD}")

# ---- Add dependencies via CPM ----

include(cmake/CPM.cmake)

# libarude has no releases yet; use master and build at the same standard.
CPMAddPackage(
  NAME libarude
  GITHUB_REPOSITORY arude/libarude
  GIT_TAG master
  OPTIONS "ARUDE_BUILD_BENCHMARKS OFF" "BUILD_TESTING OFF" "ARUDE_CXX_STANDARD ${AMPS_CXX_STANDARD}")

# Command-line parsing, consumed as CLI11's C++20 module (import cli11) rather
# than its headers. The module is compiled once, so main.cpp does not parse
# CLI11's headers on every build. Its docs target is off because it is of no
# use to a consumer; tests and examples are already off for a subproject.
CPMAddPackage(
  NAME CLI11
  GITHUB_REPOSITORY CLIUtils/CLI11
  VERSION 2.7.2
  OPTIONS "CLI11_MODULES ON" "CLI11_BUILD_DOCS OFF")

# CLI11 asks only for cxx_std_20, but a compiled module interface is accepted
# only by a translation unit built at the same standard: clang refuses the
# import outright when they differ. Build it at ours.
set_target_properties(CLI11_Module PROPERTIES CXX_STANDARD ${AMPS_CXX_STANDARD}
                                              CXX_STANDARD_REQUIRED ON
                                              CXX_EXTENSIONS OFF)

# ---- Create executable ----

add_executable(amps src/main.cpp)
set_target_properties(amps PROPERTIES CXX_STANDARD ${AMPS_CXX_STANDARD}
                                      CXX_STANDARD_REQUIRED ON
                                      CXX_EXTENSIONS OFF)
target_compile_options(amps PRIVATE "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive->")
target_compile_definitions(amps PRIVATE AMPS_VERSION="${PROJECT_VERSION}")
target_link_libraries(amps PRIVATE libarude CLI11::Module)
