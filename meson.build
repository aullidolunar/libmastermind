# meson setup build
# To build:
# meson compile -C build
# ninja -C build run
# samu -C build run
# reconfigure:
# meson setup --reconfigure build
# Release: meson setup build-release --buildtype=release -Db_lto=true

project(
  'Mastermind',
  'c',
  version: '1.0.0.7',
  default_options: [
    'c_std=gnu17,c17',
    'warning_level=3',
    'werror=false'
  ],
  meson_version: '>=1.10.0')

cc = meson.get_compiler('c')
extra_args = []
# Añadimos flags específicos de Release que Meson no pone por defecto
build_release = get_option('buildtype') == 'release'

if build_release
  if cc.get_id() == 'msvc'
    extra_args += cc.get_supported_arguments(['/Gw'])
  else
    extra_args += cc.get_supported_arguments(['-fno-plt'])
  endif
endif

lib_sources = []
subdir('lib')
bin_sources = []
subdir('bin')

program_lib = shared_library(
  'MastermindEngine',
  lib_sources,
  c_args: ['-DBUILDING_MASTERMIND_LIB'] + extra_args,
  install: true)

program_executable = executable(
  meson.project_name() + (build_release ? '_release' : '_debug'),
  bin_sources,
  c_args: extra_args,
  include_directories: ['lib', 'bin'],
  link_with: [program_lib],
  override_options: [
    'b_lto=' + (build_release ? 'true' : 'false'),
    'b_strip=' + (build_release ? 'true' : 'false')
  ],
  install: true)

run_target(
  'run',
  command: program_executable,
  depends: program_executable)

# Crear target dist
python = find_program('python', required: false)
sevenzip = find_program('7z', required : false)

if sevenzip.found() and python.found()
  fs = import('fs')
  parent_dir = fs.parent(meson.current_source_dir())
  project_dir = fs.stem(meson.current_source_dir())

  myfiles = ['lib', 'bin', '.clangd', '.gitignore', 'meson.build', 'packer.py', 'CMakeLists.txt', 'ty.toml', 'README.md', 'libmastermind.jpg']

  package_name = meson.current_build_dir() / meson.project_name() + '-' + meson.project_version() + '.7z'

  run_target(
    'pack',
    command: [
      python,
      meson.current_source_dir() / 'packer.py',
      sevenzip,
      package_name,
      meson.current_source_dir(),
      myfiles],
    depends: program_executable)
endif
