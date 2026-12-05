cmake_minimum_required(VERSION 4.2)

# ---- Project ----

# Three components, because the Windows installer requires them: MSI product
# versions are major.minor.build. The release tag is v followed by this.
project(
  amps
  VERSION 0.1.0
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

# Command-line parsing. CLI11 is imported as its C++20 module (import cli11)
# where the toolchain can build one, so main.cpp does not parse CLI11's headers
# on every build, and included as headers where it cannot.
#
# A module needs its imports scanned before anything is compiled. CMake defines
# a scanning rule, CMAKE_CXX_SCANDEP_SOURCE, for GCC 14+, Clang 16+ and MSVC,
# and refuses to configure a module target without one. It never defines one
# for AppleClang, because Xcode does not ship clang-scan-deps. Clang gets the
# rule even when clang-scan-deps is missing, as it is from some distributions,
# so that is checked separately. The variable is undocumented, but it is what
# CMake itself checks, and keying on it rather than on a compiler's name means
# AppleClang gets the module as soon as CMake can scan with it.
if(CMAKE_GENERATOR MATCHES "Ninja|Visual Studio"
   AND CMAKE_CXX_SCANDEP_SOURCE
   AND NOT CMAKE_CXX_COMPILER_CLANG_SCAN_DEPS MATCHES "-NOTFOUND$")
  set(amps_cli11_module ON)
else()
  set(amps_cli11_module OFF)
endif()
message(STATUS "amps: CLI11 as a C++20 module: ${amps_cli11_module}")

# The docs target is off because it is of no use to a consumer; tests and
# examples are already off for a subproject.
CPMAddPackage(
  NAME CLI11
  GITHUB_REPOSITORY CLIUtils/CLI11
  VERSION 2.7.2
  OPTIONS "CLI11_MODULES ${amps_cli11_module}" "CLI11_BUILD_DOCS OFF")

if(amps_cli11_module)
  # CLI11 asks only for cxx_std_20, but a compiled module interface is accepted
  # only by a translation unit built at the same standard: clang refuses the
  # import outright when they differ. Build it at ours.
  set_target_properties(CLI11_Module PROPERTIES CXX_STANDARD ${AMPS_CXX_STANDARD}
                                                CXX_STANDARD_REQUIRED ON
                                                CXX_EXTENSIONS OFF)
  set(amps_cli11_target CLI11::Module)
else()
  set(amps_cli11_target CLI11::CLI11)
endif()

# ---- Create executable ----

add_executable(amps src/main.cpp)
set_target_properties(amps PROPERTIES CXX_STANDARD ${AMPS_CXX_STANDARD}
                                      CXX_STANDARD_REQUIRED ON
                                      CXX_EXTENSIONS OFF)
target_compile_options(amps PRIVATE "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive->")
target_compile_definitions(amps PRIVATE AMPS_VERSION="${PROJECT_VERSION}"
                                         $<$<BOOL:${amps_cli11_module}>:AMPS_CLI11_MODULE>)
target_link_libraries(amps PRIVATE libarude ${amps_cli11_target})

# ---- Install ----

include(GNUInstallDirs)

# Everything amps installs is in the amps component. The dependencies come in
# through CPM as subprojects, and some of them, pugixml and jsoncpp among them,
# install their headers and static libraries whatever the parent project wants.
# The packages take the amps component alone, so none of that reaches them. An
# install run by hand should name it too: cmake --install build --component amps
install(TARGETS amps RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR} COMPONENT amps)

# On Windows the documents go at the top of the install directory, beside bin,
# where someone browsing Program Files would look. Elsewhere they go where the
# distribution keeps them, /usr/share/doc/amps.
if(WIN32)
  set(amps_doc_dir .)
else()
  set(amps_doc_dir ${CMAKE_INSTALL_DOCDIR})
endif()
install(FILES LICENSE LICENSING.md README.md DESTINATION ${amps_doc_dir} COMPONENT amps)

# The MSVC runtime DLLs go beside amps.exe, so the installed program runs on a
# machine without the Visual C++ Redistributable. Elsewhere this installs
# nothing: the Linux packages depend on the distribution's runtime instead.
set(CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION ${CMAKE_INSTALL_BINDIR})
set(CMAKE_INSTALL_SYSTEM_RUNTIME_COMPONENT amps)
include(InstallRequiredSystemLibraries)

# ---- Packaging ----

include(cmake/packaging.cmake)
