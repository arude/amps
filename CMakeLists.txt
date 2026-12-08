cmake_minimum_required(VERSION 4.2)

# ---- Project ----

# Major and minor only. The release tag is v followed by this, and the package
# file names carry it.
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
#
# GCC 14 has the rule and builds the module, but an optimised build of a file
# importing it crashes the compiler, with an internal compiler error in
# ipa_comdats. GCC before 15 therefore takes the headers.
if(CMAKE_GENERATOR MATCHES "Ninja|Visual Studio"
   AND CMAKE_CXX_SCANDEP_SOURCE
   AND NOT CMAKE_CXX_COMPILER_CLANG_SCAN_DEPS MATCHES "-NOTFOUND$"
   AND NOT (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 15))
  set(amps_cli11_module ON)
else()
  set(amps_cli11_module OFF)
endif()
message(STATUS "amps: CLI11 as a C++20 module: ${amps_cli11_module}")

# The docs target is off because it is of no use to a consumer; tests, examples
# and install rules are already off for a subproject. The install rule for the
# module is not, so it is patched to be; the patch says why.
#
# UPDATE_DISCONNECTED because the patch step cannot run twice. FetchContent
# reruns the package's git update step on every configure, even pinned to a tag,
# and the patch step after it would find the patch already applied and fail.
# Disconnected, the update step reruns only when the download details change,
# and the patch step with it.
#
# UPDATE_DISCONNECTED must come before OPTIONS. OPTIONS takes any number of
# values, and CPM does not know UPDATE_DISCONNECTED as a keyword, so placed
# after OPTIONS it is read as two more options and never reaches FetchContent.
CPMAddPackage(
  NAME CLI11
  GITHUB_REPOSITORY CLIUtils/CLI11
  VERSION 2.7.2
  UPDATE_DISCONNECTED YES
  OPTIONS "CLI11_MODULES ${amps_cli11_module}" "CLI11_BUILD_DOCS OFF"
  PATCHES "${CMAKE_CURRENT_SOURCE_DIR}/cmake/patches/cli11-module-install.patch")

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

# ---- Qt ----

# The window is Qt Quick, with its UI in QML.
option(AMPS_GUI "Build the Qt Quick window" ON)

if(AMPS_GUI)
  # 6.8 is the oldest Qt release still under long-term support.
  find_package(Qt6 6.8 REQUIRED COMPONENTS Quick)
  qt_standard_project_setup(REQUIRES 6.8)
endif()

# ---- Create executable ----

# With the window, qt_add_executable, so that Qt finalises amps and records the
# QML imports the Windows install deploys.
#
# A command made with function() runs under the policies in effect where it
# was defined, and Qt's CMake package sets them for CMake 3.21. CMP0155, which
# scans C++20 sources for imports, came in 3.28, so a target qt_add_executable
# makes is never scanned and cannot import CLI11's module. Scanning is asked
# for on the target instead, and only where the module is built: asked for
# without a scanning rule, CMake refuses to configure.
if(AMPS_GUI)
  qt_add_executable(amps src/main.cpp src/amps_app.cpp)
else()
  add_executable(amps src/main.cpp src/amps_app.cpp)
endif()
# The include root, which docs/cpp-conventions.md has includes start from.
target_include_directories(amps PRIVATE src)
set_target_properties(amps PROPERTIES CXX_STANDARD ${AMPS_CXX_STANDARD}
                                      CXX_STANDARD_REQUIRED ON
                                      CXX_EXTENSIONS OFF
                                      CXX_SCAN_FOR_MODULES ${amps_cli11_module})
target_compile_options(amps PRIVATE "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive->")
target_compile_definitions(amps PRIVATE AMPS_VERSION="${PROJECT_VERSION}"
                                         $<$<BOOL:${amps_cli11_module}>:AMPS_CLI11_MODULE>)
target_link_libraries(amps PRIVATE libarude ${amps_cli11_target})

if(AMPS_GUI)
  # Module types: every file here is a type of the Amps module, by its name.
  set(amps_qml_files
      src/qml/Addon.qml
      src/qml/AddonItem.qml
      src/qml/AddonPage.qml
      src/qml/AddonSetting.qml
      src/qml/AddonSlot.qml
      src/qml/Addons.qml
      src/qml/AddonsPage.qml
      src/qml/ArtTile.qml
      src/qml/DarkComboBox.qml
      src/qml/DarkMenu.qml
      src/qml/DarkMenuItem.qml
      src/qml/Format.qml
      src/qml/GeneralPage.qml
      src/qml/Icon.qml
      src/qml/IconButton.qml
      src/qml/ItemRow.qml
      src/qml/KindBadge.qml
      src/qml/Main.qml
      src/qml/OptionsDialog.qml
      src/qml/PillButton.qml
      src/qml/PlayButton.qml
      src/qml/PlayerBar.qml
      src/qml/PlayingBars.qml
      src/qml/PlaylistPane.qml
      src/qml/ProgressSlider.qml
      src/qml/SearchBox.qml
      src/qml/SearchOptions.qml
      src/qml/SearchPane.qml
      src/qml/SettingEditor.qml
      src/qml/StatusDialog.qml
      src/qml/ThemedDialog.qml
      src/qml/Theme.qml
      src/qml/ThinScrollBar.qml
      src/qml/ToggleSwitch.qml
      src/qml/Toast.qml
      src/qml/VideoSurface.qml
      src/qml/VideoWindow.qml)
  set_source_files_properties(src/qml/Addons.qml src/qml/Format.qml src/qml/Theme.qml
                              PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

  # Plain resources. The bundled addons' QML is loaded by URL, as addons
  # installed by the user will be, so it is not compiled into the module and
  # its files need not have names unique across addons.
  file(GLOB amps_qml_icons CONFIGURE_DEPENDS src/qml/icons/*.svg)
  set(amps_qml_resources
      ${amps_qml_icons}
      src/qml/addons/classic_items/PlaylistItem.qml
      src/qml/addons/classic_items/SearchHeader.qml
      src/qml/addons/classic_items/SearchItem.qml
      src/qml/addons/compact_items/PlaylistItem.qml
      src/qml/addons/compact_items/SearchItem.qml)

  # Each file goes into the module at its path under src/qml, rather than
  # under src/qml/ inside the module, so that relative URLs between them hold
  # and the module's own files sit beside its qmldir.
  foreach(file IN LISTS amps_qml_files amps_qml_resources)
    cmake_path(ABSOLUTE_PATH file BASE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} OUTPUT_VARIABLE absolute)
    cmake_path(RELATIVE_PATH absolute BASE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src/qml OUTPUT_VARIABLE alias)
    set_source_files_properties(${file} PROPERTIES QT_RESOURCE_ALIAS ${alias})
  endforeach()

  # The models, the player and the search: every C++ source of the module,
  # apart from the rest because the tests build them too.
  set(amps_model_sources
      src/catalogue_search.cpp
      src/catalogue_search.hpp
      src/dummy_catalogue.cpp
      src/dummy_catalogue.hpp
      src/dummy_player.cpp
      src/dummy_player.hpp
      src/media_entry.hpp
      src/media_roles.cpp
      src/media_roles.hpp
      src/playlist_model.cpp
      src/playlist_model.hpp
      src/search_backend.hpp
      src/search_model.cpp
      src/search_model.hpp
      src/search_request.hpp)

  # The module's output directory is moved off its default, build/Amps, which
  # is the same path as the amps executable on a case-insensitive file system.
  # The C++ sources hold the models and the player that Main.qml is handed.
  #
  # The models derive from QAbstractListModel, whose QML type is in
  # QtQml.Models, so the module depends on that. Without it Qt 6.8's qmllint
  # cannot follow the models' base classes to QObject, and warns wherever one
  # is used as an object, as a Connections target.
  #
  # It depends on QtQuick.Controls too, which nothing in src/qml imports: Qt
  # Quick Controls' attached ToolTip builds its tooltip from QML of its own,
  # which does. The dependency is not for the build but for qmlimportscanner,
  # which follows it to list QtQuick.Controls among the modules the Windows
  # install deploys. The scanner finds the module's qmldir only on its import
  # path, which for an executable holds the build directory and not the moved
  # output directory's parent, so that is added.
  #
  # Qt scans for QML imports twice: when configuring, to link in the QML
  # plugins of a static Qt, and when building, for the list the Windows install
  # deploys. With a shared Qt the first links nothing, and off Windows the
  # second goes unused. Neither runs where neither is of use: Debian's Qt, and
  # Ubuntu's with it, leaves its QML plugins' targets undefined, and the first
  # scan warns about every plugin it finds.
  get_target_property(amps_qt_type Qt6::Core TYPE)
  if(amps_qt_type STREQUAL "SHARED_LIBRARY" AND NOT WIN32)
    set(amps_qml_import_scan NO_IMPORT_SCAN)
  else()
    set(amps_qml_import_scan "")
  endif()
  qt_add_qml_module(amps
    URI Amps
    ${amps_qml_import_scan}
    DEPENDENCIES QtQml.Models QtQuick.Controls
    QML_FILES ${amps_qml_files}
    RESOURCES ${amps_qml_resources}
    SOURCES ${amps_model_sources}
    OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/qml/Amps
    IMPORT_PATH ${CMAKE_CURRENT_BINARY_DIR}/qml)

  # The QML is compiled to bytecode only, not to C++ as well. The C++ calls
  # into Qt's private interface, which binds amps to the exact Qt release it
  # was built against: the Linux packages, which use the distribution's Qt,
  # would stop working at its next update. The bytecode carries a version Qt
  # checks when loading it, and Qt compiles the QML from source if it does not
  # match.
  set_target_properties(amps PROPERTIES QT_QMLCACHEGEN_ARGUMENTS --only-bytecode)

  # amps_qmllint, which qt_add_qml_module defines, lints the module's own
  # types and none of the addons, which are not part of the module. This lints
  # them against the module as the build tree holds it, as amps will load
  # them, so it waits for the type registrations that amps_qmllint also waits
  # for.
  set(amps_qml_addons ${amps_qml_resources})
  list(FILTER amps_qml_addons INCLUDE REGEX "\\.qml$")
  add_custom_target(amps_qmllint_addons
    COMMAND $<TARGET_FILE:Qt6::qmllint> --max-warnings 0 -I ${CMAKE_CURRENT_BINARY_DIR}/qml ${amps_qml_addons}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Linting the bundled addons' QML"
    VERBATIM)
  add_dependencies(amps_qmllint_addons all_qmltyperegistrations)

  target_sources(amps PRIVATE src/amps_gui.cpp)
  target_compile_definitions(amps PRIVATE AMPS_GUI)
  target_link_libraries(amps PRIVATE Qt6::Quick)

  # On Windows amps is a GUI-subsystem program, so that started from the Start
  # menu or Explorer it opens no console window beside its own. Qt links in a
  # WinMain that calls main() for any WIN32_EXECUTABLE target. Elsewhere the
  # property does nothing.
  set_target_properties(amps PROPERTIES WIN32_EXECUTABLE ON)
endif()

# After the sources from src are all in: cmake/warnings.cmake says why.
include(cmake/warnings.cmake)
amps_target_warnings(amps)

# ---- Windows ----

if(WIN32)
  set(amps_windows_targets amps)

  # The command line still works with amps a GUI-subsystem program. Started
  # from a console, amps attaches to it, as attach_parent_console() in
  # main.cpp says, and handed pipes, as by CTest or a shell's redirection, it
  # writes to those. But cmd and PowerShell neither wait for a GUI program nor
  # keep its exit code, so amps.com, a console program, goes beside amps.exe
  # to start it and wait for it. The shells find amps.com first, as .com comes
  # before .exe in PATHEXT.
  #
  # amps.com has amps' name, so it needs a PDB name of its own, or the two
  # would write the same file, and no incremental linking, for the same reason
  # about the .ilk file.
  if(AMPS_GUI)
    add_executable(amps_console src/console_launcher.cpp)
    set_target_properties(
      amps_console
      PROPERTIES OUTPUT_NAME amps
                 SUFFIX .com
                 PDB_NAME amps_console
                 CXX_STANDARD ${AMPS_CXX_STANDARD}
                 CXX_STANDARD_REQUIRED ON
                 CXX_EXTENSIONS OFF)
    target_compile_options(amps_console PRIVATE "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive->")
    target_link_options(amps_console PRIVATE "$<$<CXX_COMPILER_ID:MSVC>:/INCREMENTAL:NO>")
    target_link_libraries(amps_console PRIVATE libarude)
    amps_target_warnings(amps_console)
    list(APPEND amps_windows_targets amps_console)
  endif()

  # The resources give both executables the icon Explorer, the Start menu
  # shortcut and the taskbar show, and the version the Properties dialog
  # shows. Qt takes the icon named IDI_ICON1 as its windows' default icon,
  # which the taskbar shows. packaging/amps.svg is the icon's source.
  #
  # The definitions leave out the min and max macros, which break std::min
  # and std::max in any header after <windows.h>, and the parts of it amps
  # never uses.
  set(amps_icon "${PROJECT_SOURCE_DIR}/packaging/amps.ico")
  configure_file(packaging/amps.rc.in amps.rc @ONLY)
  foreach(target IN LISTS amps_windows_targets)
    target_sources(${target} PRIVATE "${PROJECT_BINARY_DIR}/amps.rc")
    target_compile_definitions(${target} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
  endforeach()
endif()

# ---- Coverage ----

# --coverage is understood by both GCC and Clang and emits gcov-format data.
# Only amps' own targets are instrumented; libarude has an option of its own,
# which is left off because its coverage is measured in its own repository.
#
# -fprofile-update=atomic because amps runs threads through its own code: the
# search model searches on a worker thread. Plain counters race, a lost update
# can leave a line's count negative, and gcovr then refuses the whole report.
option(AMPS_ENABLE_COVERAGE "Build with coverage instrumentation" OFF)

set(amps_coverage_options --coverage -fprofile-update=atomic -O0 -g)

if(AMPS_ENABLE_COVERAGE)
  target_compile_options(amps PRIVATE ${amps_coverage_options})
  target_link_options(amps PRIVATE --coverage)
endif()

# ---- Tests ----

# Smoke tests of the executable, and a test suite for what can be tested apart
# from the window. --help and --version exercise the CLI11 module as well as
# the build.
#
# Without the GUI, amps run without arguments starts and stops. With it, it
# opens the window, which amps.gui has it close again after a few seconds. The
# offscreen platform plugin needs no display, so the test runs on a CI runner
# on every platform alike; what it leaves out is the native platform plugin
# and the GPU, which are not what it is after. What it is after is the QML: a
# missing import or plugin, or an error in a binding, is reported as a warning
# rather than stopping amps, so the message pattern marks every warning and
# the test fails on the mark. That catches, for instance, an icon Qt has no
# SVG plugin to decode. Quitting rather than killing amps also exercises the
# tear-down, when bindings still run against models going away.
include(CTest)

if(BUILD_TESTING)
  if(AMPS_GUI)
    add_test(NAME amps.gui COMMAND amps --quit-after 3000)
    # Qt on Windows writes its messages to the debugger rather than to stderr
    # when amps has no console, unless told otherwise; the test would then see
    # none of them. amps is a GUI-subsystem program there, so it has a console
    # only when CTest has one to attach to, which on a CI runner it may not.
    set(amps_gui_test_environment
        QT_QPA_PLATFORM=offscreen
        QT_FORCE_STDERR_LOGGING=1
        "QT_MESSAGE_PATTERN=%{if-warning}amps.gui: warning: %{endif}%{if-critical}amps.gui: critical: %{endif}%{if-fatal}amps.gui: fatal: %{endif}%{message}"
    )
    if(APPLE)
      # The offscreen plugin's theme asks for a system font named "Sans Serif",
      # which macOS does not have, and Core Text warns about the time it spent
      # looking. amps asks for no font of its own, so that warning is about the
      # plugin, not amps, and the category it comes in is switched off.
      list(APPEND amps_gui_test_environment QT_LOGGING_RULES=qt.qpa.fonts.warning=false)
    elseif(WIN32)
      # On Windows the offscreen plugin reads fonts from a directory, by default
      # one in Qt's installation, which Qt does not ship fonts in, and warns that
      # it finds none. Windows' own fonts serve instead.
      file(TO_CMAKE_PATH "$ENV{SystemRoot}/Fonts" amps_windows_fonts)
      list(APPEND amps_gui_test_environment "QT_QPA_FONTDIR=${amps_windows_fonts}")
    endif()
    set_tests_properties(
      amps.gui
      PROPERTIES
        ENVIRONMENT "${amps_gui_test_environment}"
        FAIL_REGULAR_EXPRESSION "amps\\.gui: (warning|critical|fatal): "
        TIMEOUT 60)
  else()
    add_test(NAME amps.run COMMAND amps)
  endif()
  add_test(NAME amps.help COMMAND amps --help)
  add_test(NAME amps.version COMMAND amps --version)

  # The output is checked rather than only the exit code, so that the version
  # still comes out of amps on Windows, where it is a GUI-subsystem program.
  string(REPLACE "." "\\." amps_version_pattern "${PROJECT_VERSION}")
  set_tests_properties(amps.version PROPERTIES PASS_REGULAR_EXPRESSION "${amps_version_pattern}")

  # amps.com, which starts amps.exe from a console: what amps.exe prints comes
  # out of it, and the exit code of a command line CLI11 rejects comes back
  # through it.
  if(TARGET amps_console)
    add_test(NAME amps.console.version COMMAND amps_console --version)
    add_test(NAME amps.console.exit_code COMMAND amps_console --no-such-option)
    set_tests_properties(amps.console.version PROPERTIES PASS_REGULAR_EXPRESSION "${amps_version_pattern}")
    set_tests_properties(amps.console.exit_code PROPERTIES WILL_FAIL ON)
  endif()

  # The models, the player and the search are Qt code, so their tests need Qt
  # as the window does. Catch2, as libarude uses, with a main of the tests'
  # own, which starts the Qt application the search model posts its results
  # through. Qt Test only for QSignalSpy, which counts a signal's emissions.
  if(AMPS_GUI)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Test)
    CPMAddPackage("gh:catchorg/Catch2@3.16.1")

    # Catch2 asks only for cxx_std_14. Built below our standard, the library
    # half never sees std::string_view and leaves StringMaker<std::string_view>
    # undefined; libarude's CMakeLists.txt has the whole story.
    set_target_properties(Catch2 PROPERTIES CXX_STANDARD ${AMPS_CXX_STANDARD}
                                            CXX_STANDARD_REQUIRED ON
                                            CXX_EXTENSIONS OFF)

    file(GLOB amps_test_sources CONFIGURE_DEPENDS test/*.cpp test/*.hpp)
    add_executable(amps_test ${amps_test_sources} ${amps_model_sources})
    # The include root, and the project root so the tests include their
    # helpers as test/... rather than by relative path.
    target_include_directories(amps_test PRIVATE src ${PROJECT_SOURCE_DIR})
    set_target_properties(amps_test PROPERTIES CXX_STANDARD ${AMPS_CXX_STANDARD}
                                               CXX_STANDARD_REQUIRED ON
                                               CXX_EXTENSIONS OFF)
    target_compile_options(amps_test PRIVATE "$<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive->")
    target_link_libraries(amps_test PRIVATE libarude Qt6::Core Qt6::QmlIntegration Qt6::Test Catch2::Catch2)
    amps_target_warnings(amps_test)
    if(AMPS_ENABLE_COVERAGE)
      target_compile_options(amps_test PRIVATE ${amps_coverage_options})
      target_link_options(amps_test PRIVATE --coverage)
    endif()

    # catch_discover_tests registers each test case with CTest individually.
    # The slowest takes a few seconds; one that hangs fails after a minute
    # rather than CTest's default of 25.
    list(APPEND CMAKE_MODULE_PATH "${Catch2_SOURCE_DIR}/extras")
    include(Catch)
    catch_discover_tests(amps_test PROPERTIES TIMEOUT 60)
  endif()
endif()

# ---- Install ----

include(GNUInstallDirs)

# Only amps itself is installed, and on Windows amps.com and the Qt amps runs
# on. The dependencies are linked in statically and their own install rules
# are off; .github/workflows/package.yml fails if a Linux package picks up any
# headers or libraries.
install(TARGETS amps RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
if(TARGET amps_console)
  install(TARGETS amps_console RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

# Windows has no Qt to depend on, so amps brings its own: Qt's deployment
# script copies the QML modules amps imports, and windeployqt the Qt libraries
# and plugins amps and those modules use, into the install directory, with a
# qt.conf telling Qt where they are. The Linux packages depend on the
# distribution's Qt instead; cmake/packaging.cmake lists the parts of it amps
# needs.
#
# The QML modules are those Qt recorded when it finalised amps: what
# qmlimportscanner finds amps' QML importing, and the modules those import in
# turn and depend on. qt_add_qml_module above says why amps' own module
# depends on QtQuick.Controls.
#
# Without the compiler runtime, which InstallRequiredSystemLibraries below
# installs as DLLs, where windeployqt would add Microsoft's redistributable
# installer. Without the software OpenGL renderer: Qt Quick draws through
# Direct3D on Windows, and the renderer would add 20 MB for machines with no
# working graphics driver.
if(AMPS_GUI AND WIN32)
  qt_generate_deploy_qml_app_script(
    TARGET amps
    OUTPUT_SCRIPT amps_deploy_script
    NO_COMPILER_RUNTIME
    DEPLOY_TOOL_OPTIONS --no-opengl-sw)
  install(SCRIPT ${amps_deploy_script})
endif()

# On Windows the documents go at the top of the install directory, beside bin,
# where someone browsing Program Files would look. Elsewhere they go where the
# distribution keeps them, /usr/share/doc/amps.
if(WIN32)
  set(amps_doc_dir .)
else()
  set(amps_doc_dir ${CMAKE_INSTALL_DOCDIR})
endif()
install(FILES LICENSE LICENSING.md README.md DESTINATION ${amps_doc_dir})

# The MSVC runtime DLLs go beside amps.exe, so the installed program runs on a
# machine without the Visual C++ Redistributable. Elsewhere this installs
# nothing: the Linux packages depend on the distribution's runtime instead.
set(CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION ${CMAKE_INSTALL_BINDIR})
include(InstallRequiredSystemLibraries)

# ---- Packaging ----

include(cmake/packaging.cmake)
