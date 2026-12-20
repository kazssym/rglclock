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

On Linux, GTK 3 is provided by the operating system because the vcpkg
GTK 3 port is not a validated build path on Ubuntu 24.04. Install the
GTK 3 development package and the other Meson dependencies with your
distribution package manager. For Debian/Ubuntu:

```sh
sudo apt-get update
sudo apt-get install -y build-essential meson ninja-build pkg-config gettext \
  libc-dev libgtk-3-dev libpng-dev libxml2-dev libgl1-mesa-dev \
  libglu1-mesa-dev
```

The remaining Linux dependencies listed in `vcpkg.json` can be installed
with:

```sh
vcpkg install --triplet x64-linux
export PKG_CONFIG_PATH="$PWD/vcpkg_installed/x64-linux/lib/pkgconfig:$PWD/vcpkg_installed/x64-linux/share/pkgconfig"
export PATH="$PWD/vcpkg_installed/x64-linux/tools/gettext/bin:$PATH"
```

On Windows, add the Vcpkg pkgconf tools to `PATH` and set Meson's
pkg-config executable and search path:

```powershell
$triplet = "x64-windows"
$env:PATH = "$PWD\vcpkg_installed\$triplet\tools\pkgconf;$env:PATH"
$env:PKG_CONFIG = "$PWD\vcpkg_installed\$triplet\tools\pkgconf\pkgconf.exe"
$env:PKG_CONFIG_PATH = "$PWD\vcpkg_installed\$triplet\lib\pkgconfig"
```

Vcpkg's OpenGL port on Linux uses the system libraries, so install the
OpenGL and GLU development packages and the libc development headers
provided by your distribution (for example, libc-dev on Debian/Ubuntu).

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

## Development container

On Windows, Docker Desktop or Podman and Visual Studio Code with the
**Dev Containers** extension, or the Dev Container CLI, provide a consistent
Linux build environment.
Docker Desktop must be configured to use Linux containers, and Podman must
be usable as a container runtime by the Dev Containers extension.

Clone or check out the repository, open its root folder in Visual Studio
Code, and select **Dev Containers: Reopen in Container** from the Command
Palette. Alternatively, install the Dev Container CLI and use
`devcontainer up --workspace-folder .` from the repository root, followed
by `meson setup build` to create the initial build directory, followed by
`devcontainer exec --workspace-folder . meson compile -C build`.
The container includes the compiler, Meson, Ninja, GTK 3, OpenGL, libpng,
libxml2, and the other packages used by the Linux CI workflow.

A fresh container does not create the Meson build directory automatically,
so run `meson setup build` once before the first compile. If a build
directory already exists, use `meson setup --reconfigure build`.
After the container opens, build and test the project from the repository
root with:

```sh
meson setup build
meson compile -C build
meson test -C build --print-errorlogs
```

The project currently has no explicit test definitions, so
`meson test -C build --print-errorlogs` may report that no tests are
installed. This is expected; the compile result is the required build
check.

To reconfigure an existing build directory manually, run:

```sh
meson setup --reconfigure build
meson compile -C build
```

To start a clean build, run:

```sh
rm -rf build
meson setup build
meson compile -C build
```

If a container rebuild is needed, use **Dev Containers: Rebuild Container**
from the Command Palette.

To build the source distribution:

```sh
meson dist -C build --formats=gztar --no-tests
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
