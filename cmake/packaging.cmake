# CPack configuration for the three installers amps is distributed as: a .deb,
# an .rpm and a Windows .msi. Run cpack from the build directory and choose one
# with -G:
#
#   cpack -G DEB    Needs dpkg-deb and dpkg-shlibdeps.
#   cpack -G RPM    Needs rpmbuild.
#   cpack -G WIX    Needs the wix .NET tool and its UI extension.
#
# A Linux package records the library versions of the distribution it was
# built on as its dependencies, and installs on that release and later ones.
# Build it on the oldest release it is meant for; .github/workflows/package.yml
# says which releases those are. With the window, the Linux packages depend on
# the distribution's Qt, and the Windows installer carries its own; see the
# install rules in CMakeLists.txt.

# ---- What goes in ----

# Whatever the install rules in CMakeLists.txt install, as a single package.
set(CPACK_MONOLITHIC_INSTALL ON)
set(CPACK_STRIP_FILES ON)

# Directories the package creates are 755 whatever the umask of the machine
# that built it.
set(CPACK_INSTALL_DEFAULT_DIRECTORY_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ
                                                GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)

# ---- Description ----

set(CPACK_PACKAGE_NAME amps)
set(CPACK_PACKAGE_VENDOR "Adrian Rudin")
set(CPACK_PACKAGE_CONTACT "Adrian Rudin <adrian@mav.ch>")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Advanced Media Playlist System")
set(CPACK_PACKAGE_DESCRIPTION "amps, the Advanced Media Playlist System.")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/arude/amps")

# Without this the install directory carries the version, and an upgrade would
# install beside the previous version rather than over it.
set(CPACK_PACKAGE_INSTALL_DIRECTORY amps)

# ---- Debian ----

# The file name is the conventional amps_<version>_<architecture>.deb.
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_SECTION video)

# Depends is worked out from the libraries the binary links, by dpkg-shlibdeps.
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)

# What the window loads at run time rather than links, which dpkg-shlibdeps
# cannot see: the QML modules the UI imports and those they import in turn,
# each a package of its own on Ubuntu, the SVG plugin for the icons, and the
# platform plugins, xcb for X11 among them. The Wayland plugin is recommended
# rather than required, since xcb also runs under Wayland, through XWayland.
# CPack adds what dpkg-shlibdeps finds to these.
if(AMPS_GUI)
  set(amps_debian_depends
      qml6-module-qtqml
      qml6-module-qtqml-models
      qml6-module-qtqml-workerscript
      qml6-module-qtquick
      qml6-module-qtquick-controls
      qml6-module-qtquick-layouts
      qml6-module-qtquick-templates
      qml6-module-qtquick-window
      qt6-qpa-plugins
      qt6-svg-plugins)
  list(JOIN amps_debian_depends ", " CPACK_DEBIAN_PACKAGE_DEPENDS)
  set(CPACK_DEBIAN_PACKAGE_RECOMMENDS qt6-wayland)
endif()

# ---- RPM ----

# The file name is the conventional amps-<version>-<release>.<dist>.<arch>.rpm,
# where dist names the Fedora release it was built for, such as fc44. Requires
# is filled in by rpmbuild from the libraries the binary links.
set(CPACK_RPM_FILE_NAME RPM-DEFAULT)
set(CPACK_RPM_PACKAGE_RELEASE_DIST ON)
set(CPACK_RPM_PACKAGE_LICENSE AGPL-3.0-or-later)

# CPack's RPM generator does not fall back on CPACK_PACKAGE_DESCRIPTION.
set(CPACK_RPM_PACKAGE_DESCRIPTION "${CPACK_PACKAGE_DESCRIPTION}")

# What the window loads at run time rather than links, which rpmbuild cannot
# see: the QML modules, which Fedora packages together in qt6-qtdeclarative,
# and the SVG plugin for the icons. The platform plugins come with the Qt Gui
# library amps links.
if(AMPS_GUI)
  set(CPACK_RPM_PACKAGE_REQUIRES "qt6-qtdeclarative, qt6-qtsvg")
endif()

# ---- Windows Installer ----

# WiX 4 and later, which are .NET tools; the version that builds the release
# is pinned in .github/workflows/package.yml.
set(CPACK_WIX_VERSION 4)

# Fixed for all time. Windows Installer recognises an installed amps by it and
# upgrades it in place; a new one would install beside every earlier version.
set(CPACK_WIX_UPGRADE_GUID 8282E5B4-228F-4AC1-BE28-A011A5DC93C3)

# The installer shows the licence, and takes it only as .txt or .rtf.
configure_file("${PROJECT_SOURCE_DIR}/LICENSE" "${PROJECT_BINARY_DIR}/LICENSE.txt" COPYONLY)
set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_BINARY_DIR}/LICENSE.txt")

set(CPACK_WIX_PATCH_FILE "${PROJECT_SOURCE_DIR}/packaging/wix_path.xml")
set(CPACK_WIX_PROPERTY_ARPURLINFOABOUT "${CPACK_PACKAGE_HOMEPAGE_URL}")
set(CPACK_WIX_PRODUCT_ICON "${PROJECT_SOURCE_DIR}/packaging/amps.ico")

# A Start menu shortcut to amps.exe, named amps, which takes its icon from the
# executable. It goes straight into the Start menu rather than into a folder
# of its own, as one shortcut needs no folder, and Windows lists the
# uninstaller under Installed apps anyway. No desktop shortcut: the installer
# should not decide what goes on someone's desktop. The WIX generator is the
# only one of the three that reads this; the Linux packages install no desktop
# entry yet.
set(CPACK_PACKAGE_EXECUTABLES amps amps)
set(CPACK_WIX_PROGRAM_MENU_FOLDER .)

include(CPack)
