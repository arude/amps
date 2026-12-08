# amps

[![build](https://github.com/arude/amps/actions/workflows/build.yml/badge.svg)](https://github.com/arude/amps/actions/workflows/build.yml)
[![coverage](https://codecov.io/gh/arude/amps/graph/badge.svg)](https://codecov.io/gh/arude/amps)
[![docs](https://github.com/arude/amps/actions/workflows/docs.yml/badge.svg)](https://arude.github.io/amps/)
[![lines of code](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Farude.github.io%2Famps%2Floc.json&query=%24.SUM.code&label=lines%20of%20code)](https://arude.github.io/amps/loc.html)
[![lines of test code](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Farude.github.io%2Famps%2Floc-tests.json&query=%24.SUM.code&label=lines%20of%20test%20code)](https://arude.github.io/amps/loc.html)

Advanced Media Playlist System

## Building

Requires CMake 4.2 or newer, Ninja, and a C++23-capable toolchain. The first
configure downloads libarude, CLI11 and their dependencies through CPM.

On Debian 13 the distribution's CMake, 3.31, is too old, but trixie-backports
has 4.3.4: with backports enabled, `sudo apt install -t trixie-backports cmake`.
The rest of Debian 13's toolchain serves as it is, GCC 14 and Qt 6.8.2
included, and CI builds with it.

CLI11 is imported as a C++20 module where the toolchain can build one: GCC 15+,
Clang 16+ with `clang-scan-deps`, or MSVC, under Ninja. Elsewhere it falls back
to CLI11's headers: notably on Apple's Xcode clang, which ships no
`clang-scan-deps`, and on GCC 14, which crashes compiling an optimised build
that imports the module. Configure prints which one it chose.

The window needs Qt 6.8 or newer with Qt Quick, Qt Quick Controls and Qt Quick
Layouts, and Qt's SVG image plugin for the icons; on Ubuntu,
`qt6-declarative-dev`, `qml6-module-qtquick-controls`,
`qml6-module-qtquick-layouts` and `qt6-svg-plugins`. Its UI is in `src/qml`,
and the parts of it that addons build are in `src/qml/addons`. For now it shows
dummy data, and the player plays nothing. Configure with `-DAMPS_GUI=OFF` to
build amps without Qt.

```sh
cmake -S . -B build -G Ninja && cmake --build build && ./build/amps
```

amps builds with its compiler's warnings turned up high, and every warning is
an error; [`cmake/warnings.cmake`](cmake/warnings.cmake) lists them. A compiler
newer than CI's may warn about something new: to build anyway, configure with
`--compile-no-warning-as-error`.

## Testing

Smoke tests run the executable, plain and with `--help` and `--version`. With
the window built, the plain run is `amps.gui`: it opens the window on Qt's
offscreen platform, needing no display, quits after three seconds, and fails
on any warning Qt or the QML prints on the way. The window's C++, its models,
player and search, has a [Catch2](https://github.com/catchorg/Catch2) suite in
`test`, built as `amps_test` along with the window, since all of it is Qt
code. None of it needs a display. Everything is registered with CTest:

```sh
ctest --test-dir build --output-on-failure
```

Two targets lint the QML: `amps_qmllint` the module's own types, and
`amps_qmllint_addons` the bundled addons, which are not part of the module.
CI runs both:

```sh
cmake --build build --target amps_qmllint amps_qmllint_addons
```

### Measuring coverage

The [coverage workflow](.github/workflows/coverage.yml) measures line coverage
of amps' own sources with GCC and [gcovr](https://gcovr.com), and uploads it to
[Codecov](https://codecov.io/gh/arude/amps). libarude, CLI11 and everything
else fetched into `_deps` are left out, as is the code Qt generates into the
build tree. The QML is not measured: gcov sees only C++. To do the same
locally:

```sh
cmake -S . -B build-coverage -G Ninja -DCMAKE_CXX_COMPILER=g++ \
  -DCMAKE_BUILD_TYPE=Debug -DAMPS_ENABLE_COVERAGE=ON
cmake --build build-coverage
ctest --test-dir build-coverage
gcovr --root . --exclude '.*/_deps/.*' --exclude 'build-coverage/.*' --exclude 'test/.*' \
  --merge-lines --exclude-throw-branches --print-summary --txt build-coverage/coverage.txt build-coverage
```

Codecov's figure is lower than gcovr's because it also marks down a line where
only some of its branches were taken. `--exclude-throw-branches` keeps out the
branches GCC adds to most calls for exceptions that are almost never thrown, so
only real branches count. No coverage level is enforced yet.

## Installing

Each release on the [releases page](https://github.com/arude/amps/releases)
has three installers:

- **Ubuntu 26.04 or newer:** `sudo apt install ./amps_<version>_amd64.deb`
- **Fedora 44 or newer:** `sudo dnf install ./amps-<version>-1.fc44.x86_64.rpm`
- **Windows 10 or newer:** run `amps-<version>-win64.msi`. It installs to
  `Program Files\amps`, adds amps to the Start menu and puts amps on the
  `PATH`. Typed into a console, `amps` runs `amps.com`, which starts the
  window's own `amps.exe` and waits for it, so the command line behaves as it
  does on Linux.

The Linux packages use the distribution's Qt, which apt and dnf install with
them; the Windows installer brings its own.

They do not update themselves; install the next release over the last.

## Packaging

The installers are built by CPack from the build directory, one generator at a
time. Each Linux package depends on the library versions of the system that
built it, so it installs on that release and newer ones only.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build build
cd build
cpack -G DEB    # Needs dpkg-deb and dpkg-shlibdeps.
cpack -G RPM    # Needs rpmbuild.
cpack -G WIX    # Needs the wix .NET tool, version 6, and its UI extension.
```

The [package workflow](.github/workflows/package.yml) builds all three on the
oldest supported releases, installs each one on a clean system, starts its
window, and uninstalls it again. It runs on pull requests that touch the build,
the packaging or the source. To release, set the version in `CMakeLists.txt`,
then push a tag `v` followed by it, such as `v0.1`. The workflow attaches the
three installers to a draft release, which is published by hand once it has
been checked.

## Documentation

Doxygen alone produces the full HTML site; Graphviz only adds diagrams:

```sh
doxygen
xdg-open docs/html/index.html
```

Anything undocumented is written to `docs/warnings.log` rather than stopping the
run. The log is advisory locally; CI fails the docs job when it is not empty,
which holds the baseline at zero. The site is uploaded as an artifact on every
push, and published to [GitHub Pages](https://arude.github.io/amps/) from
`master` once it passes.

The published site has a [lines-of-code page](https://arude.github.io/amps/loc.html),
which the README badges read. It counts C++ only: the application in `src`
makes the headline number, and test code in `test` is a number of its own,
never included in it. To reproduce the two numbers locally with
[cloc](https://github.com/AlDanial/cloc):

```sh
cloc --force-lang=C++,cppm --include-lang='C++,C/C++ Header' src
cloc --force-lang=C++,cppm --include-lang='C++,C/C++ Header' test
```

## License

amps is dual licensed.

**Open source use — GNU AGPLv3.** By default amps is available under the
GNU Affero General Public License, version 3 or later. See [LICENSE](LICENSE)
for the full terms. The AGPL permits commercial use, but it is strongly
copyleft: if you distribute amps, **or** make it available to users over a
network, you must release the complete corresponding source of the program under
the AGPL as well.

**Proprietary use — MIT, by arrangement.** If the AGPL's copyleft does not suit
your project, I can grant you the same code under the MIT license instead. This
is not a standing offer to the public — it is negotiated per licensee, in
exchange for conditions or compensation. What I ask for varies: it might be a
payment, code sharing, an honourable mention, or nothing at all.

To discuss terms, contact **adrian@mav.ch**.

See [LICENSING.md](LICENSING.md) for how the two options relate.

## Contributing

Contributions are welcome. Because amps is also offered under a second,
non-AGPL license, I need to remain able to license the whole work under those
alternative terms — which is only possible if I hold or control the rights to
all of it.

By submitting a contribution you therefore agree that:

1. Your contribution is licensed to the public under the AGPLv3, and
2. You grant me a perpetual, worldwide, irrevocable, royalty-free right to also
   license your contribution under other terms, including the MIT license.

You keep the copyright to your own work; this is a grant of permission, not a
transfer of ownership. If you are not able to make that grant — for example
because your employer owns the code — please say so before opening a pull
request so we can find another way.
