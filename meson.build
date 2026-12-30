# SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
# SPDX-License-Identifier: BSD-2-Clause

project('entice', 'c',
  version         : '0.1.0',
  license         : 'BSD 2 clause',
  default_options : [
                      'buildtype=debug',
                      'warning_level=2'
                    ],
  meson_version   : '>= 0.60',
)

v_array = meson.project_version().split('.')
v_maj = v_array[0]
v_min = v_array[1]
v_mic = v_array[2]

# install paths
dir_prefix = get_option('prefix')
dir_bin = join_paths(dir_prefix, get_option('bindir'))
dir_lib = join_paths(dir_prefix, get_option('libdir'))
dir_data = join_paths(dir_prefix, get_option('datadir'))
dir_pkgdata = join_paths(dir_data, meson.project_name())
dir_locale = join_paths(dir_prefix, get_option('localedir'))

# host

windows = import('windows')

host_os = host_machine.system()
bsd = ['bsd', 'freebsd', 'dragonfly', 'netbsd', 'openbsd']
linux = ['linux']
sun = ['sunos']
win32 = ['windows']
sys_bsd = bsd.contains(host_machine.system())
sys_linux = linux.contains(host_machine.system())
sys_sun = sun.contains(host_machine.system())
sys_windows = win32.contains(host_os)

# binaries
cc = meson.get_compiler('c')
efl_req = '>= 1.27'
entice_deps = [
               dependency('elementary', version : efl_req),
               dependency('libexif'),
              ]
edje = dependency('edje', version: efl_req)

# edje_cc tool - allow ti as an option for cross-compile
edje_cmd = get_option('edje-cc')
if edje_cmd == ''
  edje_cmd = join_paths(edje.get_variable(pkgconfig : 'prefix'),
                        'bin', 'edje_cc')
endif

# configuration
config_dir = [include_directories('.')]
config_h = configuration_data()
config_h.set_quoted('PACKAGE_NAME', meson.project_name())
config_h.set_quoted('PACKAGE_VERSION', meson.project_version())
config_h.set_quoted('PACKAGE_BIN_DIR', dir_bin)
config_h.set_quoted('PACKAGE_LIB_DIR', dir_lib)
config_h.set_quoted('PACKAGE_DATA_DIR', dir_data)
config_h.set_quoted('LOCALE_DIR', dir_locale)

if sys_linux or sys_bsd or sys_sun
  config_h.set('STAT_NSEC', '1')
endif

entice_cargs = []

# translations
if get_option('nls')
  entice_cargs += [ '-DENABLE_NLS' ]
  entice_deps += cc.find_library('intl', required: false)
  subdir('po')
endif

subdir('src/bin')
subdir('data/themes')
subdir('data/desktop')
subdir('data/icons')

# use config_h after all subdirs have set values
configure_file(output : 'config.h', configuration : config_h)
