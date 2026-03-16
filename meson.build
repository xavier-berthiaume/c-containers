project('xavierberthiaume-c-containers', 'c',
  license: 'MIT',
  default_options: ['warning_level=3', 'c_std=c99'],
  version: '1.0.0',
  meson_version: '>=1.1.0',
)

glib_dep = dependency('glib-2.0')
inc_dirs = include_directories('include')

sources = files('src/dynamic_array.c')

lib = shared_library(
  'xavierberthiaume-c-containers', 
  [sources], 
  include_directories: inc_dirs,
  dependencies: glib_dep, 
  install: true
)

if get_option('tests')

  dynamic_array = executable(
    'dynamic_array',
    'tests/test_dynamic_array.c',
    link_with: lib,
    include_directories: inc_dirs
  )

  test('dynamic_array', dynamic_array)

endif
