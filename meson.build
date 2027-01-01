# meson.build

project('rglclock', 'c', 'cpp',
    version: '4.0',
    meson_version: '>=0.60.0',
    license: 'GPL-3.0-or-later',
    default_options: ['c_std=gnu17,c17', 'cpp_std=gnu++20,c++20'])

cc = meson.get_compiler('c')

gtk = dependency('gtk+-3.0')
libxml = dependency('libxml-2.0')
libpng = dependency('libpng')

host_system = host_machine.system()
if host_system == 'darwin'
    opengl = dependency('appleframeworks', modules: ['OpenGL'])
    glu = declare_dependency(
        dependencies: [opengl],
        include_directories: include_directories('config/apple/include'))
elif host_system == 'windows'
    gl = cc.find_library('opengl32')
    glulib = cc.find_library('glu32')
    glu = declare_dependency(dependencies: [gl, glulib])
else
    gl = dependency('gl')
    glu = declare_dependency(dependencies: [
        gl,
        dependency('glu')
    ])
endif

intl = dependency('intl', required: get_option('nls'))
enable_nls = intl.found()
nls_dependencies = enable_nls ? [intl] : []

config = configuration_data()

config.set_quoted('PACKAGE_NAME', 'RGLClock')
config.set_quoted('PACKAGE_VERSION', meson.project_version())
config.set_quoted('PACKAGE_BUGREPORT', 'https://github.com/kazssym/rglclock/issues/new')
config.set_quoted('PACKAGE_TARNAME', meson.project_name())

config.set10('ENABLE_NLS', enable_nls)

config.set10('HAVE_UNISTD_H', cc.check_header('unistd.h'))
config.set10('HAVE_SYS_TIME_H', cc.check_header('sys/time.h'))
config.set10('HAVE_GL_GLEXT_H',
    cc.check_header('GL/glext.h', prefix: '#include <GL/gl.h>'))

configure_file(
    configuration: config,
    output: 'config.h')

add_project_arguments('-DHAVE_CONFIG_H',
    language: ['c', 'cpp'])

if cc.get_argument_syntax() == 'gcc'
    add_project_arguments(
        '-DGDK_DISABLE_DEPRECATED',
        '-DGTK_DISABLE_DEPRECATED',
        language: ['c', 'cpp'])
endif

subdir('lib')
subdir('programs')
if enable_nls
    subdir('po')
endif
