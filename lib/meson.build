# lib/meson.build

includes = include_directories('..', '../libgnu')

librglclock = library('rglclock', 'movement.cpp', 'mat4.c',
    '../modules/simple.c',
    include_directories: includes,
    dependencies: [gtk3_dep, gl_dep, glu_dep, libpng] + nls_dependencies,
    version: '1.0.0',
    install: true)
