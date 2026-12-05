# amps

[![build](https://github.com/arude/amps/actions/workflows/build.yml/badge.svg)](https://github.com/arude/amps/actions/workflows/build.yml)
[![docs](https://github.com/arude/amps/actions/workflows/docs.yml/badge.svg)](https://arude.github.io/amps/)
[![lines of code](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Farude.github.io%2Famps%2Floc.json&query=%24.SUM.code&label=lines%20of%20code)](https://arude.github.io/amps/loc.html)
[![lines of test code](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Farude.github.io%2Famps%2Floc-tests.json&query=%24.SUM.code&label=lines%20of%20test%20code)](https://arude.github.io/amps/loc.html)

Advanced Media Playlist System

## Building

Requires CMake 4.2 or newer, Ninja, and a C++23-capable toolchain. The first
configure downloads libarude, CLI11 and their dependencies through CPM.

CLI11 is imported as a C++20 module where the toolchain can build one: GCC 14+,
Clang 16+ with `clang-scan-deps`, or MSVC, under Ninja. Elsewhere, notably
Apple's Xcode clang, which ships no `clang-scan-deps`, it falls back to CLI11's
headers. Configure prints which one it chose.

```sh
cmake -S . -B build -G Ninja && cmake --build build && ./build/amps
```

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
