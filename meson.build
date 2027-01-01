# meson.build

project('rglclock', 'c', 'cpp',
    version: '4.0',
    meson_version: '>=0.60.0',
    license: 'GPL-3.0-or-later',
    default_options: ['c_std=gnu17,c17', 'cpp_std=gnu++20,c++20'])

cc = meson.get_compiler('c')

gtk3_dep = dependency('gtk+-3.0')
gl_dep = dependency('opengl')
glu_dep = dependency('glu', required: false)
libxml = dependency('libxml-2.0')
libpng = dependency('libpng')

intl = dependency('intl', required: get_option('nls'))
enable_nls = intl.found()
nls_dependencies = enable_nls ? [intl] : []

config = configuration_data()

config.set_quoted('PACKAGE_NAME', 'RGLClock')
config.set_quoted('PACKAGE_VERSION', meson.project_version())
config.set_quoted('PACKAGE_BUGREPORT', 'https://github.com/kazssym/rglclock/issues/new')
config.set_quoted('PACKAGE_TARNAME', meson.project_name())

config.set10('ENABLE_NLS', enable_nls)

config.set10('HAVE_GLCREATESHADER', cc.has_function('glCreateShader',
    prefix: '#ifdef _WIN32\n#include <Windows.h>\n#endif\n#define GL_GLEXT_PROTOTYPES\n#include <GL/gl.h>\n#include <GL/glext.h>',
    dependencies: [gl_dep]))

config.set10('HAVE_UNISTD_H', cc.check_header('unistd.h'))
config.set10('HAVE_SYS_TIME_H', cc.check_header('sys/time.h'))
config.set10('HAVE_GL_GL_H', cc.check_header('GL/gl.h', 
    prefix: '#ifdef _WIN32\n#include <Windows.h>\n#endif',
    dependencies: [gl_dep]))
config.set10('HAVE_OPENGL_GL_H', cc.check_header('OpenGL/gl.h', 
    dependencies: [gl_dep]))
config.set10('HAVE_GL_GLEXT_H', cc.check_header('GL/glext.h', 
    prefix: '#ifdef _WIN32\n#include <Windows.h>\n#endif\n#include <GL/gl.h>',
    dependencies: [gl_dep]))
config.set10('HAVE_OPENGL_GLEXT_H', cc.check_header('OpenGL/glext.h', 
    prefix: '#include <OpenGL/gl.h>',
    dependencies: [gl_dep]))
config.set10('HAVE_GL_GLU_H', cc.check_header('GL/glu.h',
    prefix: '#ifdef _WIN32\n#include <Windows.h>\n#endif\n#include <GL/gl.h>',
    dependencies: [gl_dep, glu_dep]))
config.set10('HAVE_OPENGL_GLU_H', cc.check_header('OpenGL/glu.h',
    prefix: '#include <OpenGL/gl.h>',
    dependencies: [gl_dep, glu_dep]))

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
