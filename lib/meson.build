# lib/meson.build

includes = include_directories('..', '../libgnu')

librglclock = library('rglclock', 'movement.cpp', 'mat4.c',
    '../modules/simple.c',
    include_directories: includes,
    dependencies: [gtk, glu, libpng] + nls_dependencies,
    version: '1.0.0',
    install: true)

movement_timing_test = executable('movement_timing_test',
    'movement_timing_test.cpp',
    include_directories: includes,
    dependencies: [gtk, glu])
test('movement timing', movement_timing_test)
