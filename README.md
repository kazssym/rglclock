# rglclock

rglclock is a rotating 3D clock program using Mesa/OpenGL and GTK+.

rglclock just starts with a stationary clock like traditional clock
programs, but by dragging within the clock window, you can start the
clock rotating in the direction you drag. Any additional drag changes
the direction of the rotation. The longer you drag, the faster the
clock rotates.

## Requirements

Building rglclock requires a C++17 compiler, Meson 0.60 or newer,
Ninja, pkg-config, gettext tools, GTK 3, libpng, libxml2, and Mesa or
OpenGL libraries.

macOS and Windows builds are still experimental and may require
additional platform-specific setup.

### C++ compiler

The compiler must support C++17.

### Vcpkg

The Linux dependencies that do not come from the operating system are
listed in `vcpkg.json`. Install them with:

```sh
vcpkg install --triplet x64-linux
export PKG_CONFIG_PATH="$PWD/vcpkg_installed/x64-linux/lib/pkgconfig:$PWD/vcpkg_installed/x64-linux/share/pkgconfig"
export PATH="$PWD/vcpkg_installed/x64-linux/tools/gettext/bin:$PATH"
```

Vcpkg's OpenGL port on Linux uses the system libraries, so install the
OpenGL and GLU development packages and the libc development headers
provided by your distribution (for example, libc-dev on Debian/Ubuntu).

The vcpkg GTK 3 port is not a validated Linux build path on Ubuntu
24.04. If `vcpkg install --triplet x64-linux` fails while building GTK
or one of its dependencies, use distro packages for GTK and the other
Meson dependencies instead; do not run `vcpkg install` for this fallback:

```sh
sudo apt-get update
sudo apt-get install -y build-essential meson ninja-build pkg-config gettext \
  libgtk-3-dev libpng-dev libxml2-dev libgl1-mesa-dev libglu1-mesa-dev
unset PKG_CONFIG_PATH PKG_CONFIG_LIBDIR
meson setup build
meson compile -C build
meson test -C build
```

This uses the system `pkg-config` metadata and does not require a vcpkg
toolchain file.

### GTK+ 3

rglclock uses GTK+ 3 for its user interface.

### Mesa or OpenGL

rglclock uses Mesa or OpenGL for 3D rendering.

### libxml

rglclock uses libxml to save runtime options.

## Install

Configure and build the project with Meson:

```sh
meson setup build
meson compile -C build
meson test -C build
meson install -C build
```

## Japanese messages

The Japanese message catalogue for rglclock is installed under
directory `ja.eucJP`. If you cannot use locale `ja_JP.eucJP` for some
reason, set `LANGUAGE` instead to include `ja_JP.eucJP` in your
environment to get Japanese messages.

## Latest information

The latest information about rglclock will be available at:

- <http://www.hypercore.co.jp/rglclock/> (Japanese)
- <http://www.hypercore.co.jp/rglclock/en.html> (English)

New releases and snapshots will also be available there.

## Contact

Use the [GitHub repository](https://github.com/kazssym/rglclock) for
source code, comments, and bug reports.
