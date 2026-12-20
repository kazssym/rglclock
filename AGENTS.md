# Repository guidance

## Project overview

rglclock is a C/C++ desktop application built with GTK 3, OpenGL/GLU,
libpng, libxml2, and optional gettext support. The maintained build
configuration is Meson/Ninja. Autotools files remain in the repository for
the legacy GNU-style build.

## Repository layout

- `meson.build` - top-level Meson configuration.
- `meson_options.txt` - Meson build options.
- `lib/` - clock data, movement, matrix, and rendering library sources.
- `programs/` - executable sources and UI implementation.
- `modules/` - additional module sources.
- `po/` - translation catalogs and gettext configuration.
- `doc/` - user documentation sources.
- `configure.ac` and `Makefile.am` - legacy Autotools configuration.
- `.github/workflows/ci.yml` - primary Linux and macOS CI workflow.
- `.github/workflows/release.yml` - release build workflow.

## Local setup

Use the same Linux packages as CI when creating a development environment:

```sh
sudo apt-get update
sudo apt-get install --no-install-recommends \
  gettext libgl-dev libglu1-mesa-dev libgtk-3-dev libltdl-dev \
  libpng-dev libxml2-dev meson ninja-build pkg-config texinfo
```

The repository's Dev Container configuration can also be used on Windows
with Docker Desktop or Podman, through Visual Studio Code's Dev Containers
extension or the Dev Container CLI. Docker must be configured for Linux
containers, and Podman must be configured as a compatible container runtime.

## Build and test

Configure and build from the repository root:

```sh
meson setup build
meson compile -C build
```

Run the test command after compiling:

```sh
meson test -C build --print-errorlogs
```

The project currently has no explicit test definitions in `meson.build`, so
`meson test` may report that no tests are installed. Building the executable
and running this command remain required CI checks.

Build the source distribution with:

```sh
meson dist -C build --formats=gztar --no-tests
```

For a clean rebuild, remove `build/` and repeat `meson setup build`.

## Validation

Before completing a change:

1. Configure and compile successfully with Meson.
2. Run `meson test -C build --print-errorlogs`.
3. When changing release or distribution behavior, run
   `meson dist -C build --formats=gztar --no-tests`.
4. Review the diff for accidental generated files, especially `build/` output.
5. Keep changes focused; do not modify generated build artifacts.

## Working conventions

- Use the existing C/C++ style and formatting in the file being changed.
- Prefer Meson for build-system changes unless the task explicitly targets
  the legacy Autotools workflow.
- Keep source and build configuration changes compatible with Linux, macOS,
  and Windows where applicable.
- Add or update documentation in English when behavior or setup changes.
- Do not add secrets or machine-specific paths to source or configuration.
