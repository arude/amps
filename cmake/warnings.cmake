# Compiler warnings for amps' own targets: as many as each compiler offers
# that report something worth changing the code for, and every one an error.
#
# Not clang's -Weverything or MSVC's /Wall. Both include warnings that only
# describe the code, such as padding added to a struct or a function not
# inlined, and both grow with every compiler release, which with warnings as
# errors would break the build on each new compiler for no fault in amps.
#
# The errors come from COMPILE_WARNING_AS_ERROR, which CMake turns into
# -Werror or /WX for whichever compiler it finds. Anyone building with a
# compiler newer than CI's, which may warn about something new, can configure
# with --compile-no-warning-as-error to build anyway.

# The warnings GCC and Clang share.
set(amps_warnings_gnu_clang
    -Wall
    -Wextra
    -Wpedantic
    -Wcast-align
    -Wconversion
    -Wdouble-promotion
    -Wformat=2
    -Wimplicit-fallthrough
    -Wnon-virtual-dtor
    -Wnull-dereference
    -Wold-style-cast
    -Woverloaded-virtual
    -Wshadow
    -Wsign-conversion
    -Wunused)

# GCC's own. Clang has no equivalent of these, or has them under -Wall.
set(amps_warnings_gnu
    -Wduplicated-branches
    -Wduplicated-cond
    -Wlogical-op
    -Wuseless-cast)

# Clang's own, AppleClang's included.
set(amps_warnings_clang
    -Wextra-semi
    -Wunreachable-code)

# /W4 is MSVC's highest level short of /Wall. The rest turn on warnings
# that /W4 leaves off but that point at real mistakes, mostly narrowing and
# sign conversions /W4 misses, which GCC and Clang report under -Wconversion.
set(amps_warnings_msvc
    /W4
    /w14242 # Conversion, possible loss of data.
    /w14254 # Larger bit field to smaller, possible loss of data.
    /w14263 # Member function hides a virtual function of the base.
    /w14265 # Virtual functions but a non-virtual destructor.
    /w14287 # Unsigned and negative constant mismatch.
    /w14296 # Expression is always true or always false.
    /w14311 # Pointer truncation.
    /w14545 # Expression before a comma evaluates to a function.
    /w14546 # Function call before a comma is missing its arguments.
    /w14547 # Operator before a comma has no effect.
    /w14549 # Operator before a comma has no effect.
    /w14555 # Expression has no effect.
    /w14826 # Sign-extended conversion.
    /w14905 # Wide string literal cast to LPSTR.
    /w14906 # String literal cast to LPWSTR.
    /w14928 # More than one user-defined conversion applied implicitly.
)

#
# Turns on amps' warnings for the C++ sources of target, and has warnings stop
# the build.
#
# Only for the sources in the source tree. What Qt generates into the build
# tree and compiles into the target, moc's output and the QML compiled to
# C++, is not amps' to fix, and is far from clean at these levels; it gets
# the compiler's default warnings, which still stop the build. Call this once
# the target has all its sources from the source tree.
#
function(amps_target_warnings target)
  get_target_property(sources ${target} SOURCES)
  get_target_property(source_dir ${target} SOURCE_DIR)
  set(own_sources)
  foreach(source IN LISTS sources)
    cmake_path(ABSOLUTE_PATH source BASE_DIRECTORY ${source_dir} OUTPUT_VARIABLE absolute)
    cmake_path(IS_PREFIX PROJECT_BINARY_DIR ${absolute} generated)
    if(absolute MATCHES "\\.cpp$" AND NOT generated)
      list(APPEND own_sources ${source})
    endif()
  endforeach()

  # Quoted, so each list stays whole inside its generator expression rather
  # than being split into separate arguments at its semicolons.
  set_source_files_properties(
    ${own_sources}
    TARGET_DIRECTORY ${target}
    PROPERTIES COMPILE_OPTIONS
               "$<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:${amps_warnings_gnu_clang}>;$<$<CXX_COMPILER_ID:GNU>:${amps_warnings_gnu}>;$<$<CXX_COMPILER_ID:Clang,AppleClang>:${amps_warnings_clang}>;$<$<CXX_COMPILER_ID:MSVC>:${amps_warnings_msvc}>"
  )
  set_target_properties(${target} PROPERTIES COMPILE_WARNING_AS_ERROR ON)
endfunction()
