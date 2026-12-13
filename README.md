# rglclock

rglclock is a rotating 3D clock program using Mesa/OpenGL and GTK+.

rglclock just starts with a stationary clock like traditional clock
programs, but by dragging within the clock window, you can start the
clock rotating in the direction you drag. Any additional drag changes
the direction of the rotation. The longer you drag, the faster the
clock rotates.

## Requirements

Building rglclock requires a recent C++ compiler, GTK 1.2, and Mesa or
OpenGL libraries.

### C++ compiler

rglclock is written in C++. The compiler must support exception
handling. GCC 2.95 or 3.0 should work, and actually were used for
development. GCC 2.8.* may work but is not tested. GCC 2.7.* does not
work.

### GTK+ 1.2

rglclock uses GTK+ 1.2 for its user interface.

### Mesa or OpenGL

rglclock uses either Mesa or OpenGL for 3D rendering. The configure
script in this package always prefers OpenGL to Mesa, as OpenGL is
supposed to be faster.

### libxml (optional)

rglclock uses libxml to save runtime options. If it is not available
at configure time, all options' settings will be transient.

## Install

This package uses a GNU-style configure script. Common instructions
for compiling and installing the program are described in the [INSTALL](INSTALL) file
in this directory.

For configuration options specific to this package, run the configure
script with argument `--help`.

## Development container

To build and test rglclock in a consistent Linux environment, open the
repository in Visual Studio Code with the Dev Containers extension and
select **Dev Containers: Reopen in Container**. The container includes
the compiler, Meson, Ninja, GTK 3, OpenGL, libpng, libxml2, and the
other packages used by the Linux CI workflow.

The first container setup runs `meson setup build`. Later container
setups reconfigure the existing Meson build tree if one is present.
After that, build and test the project with:

```sh
meson compile -C build
meson test -C build --print-errorlogs
```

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
