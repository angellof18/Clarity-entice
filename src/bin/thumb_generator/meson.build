# SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
# SPDX-License-Identifier: BSD-2-Clause

# entice thumb generator executable

entice_thumb_generator_src = files([
  '../entice_thumb_common.c',
  'entice_thumb_generator.c',
  'thumb_util_file.c',
  'thumb_util_img.c',
  'thumb_util_search.c',
  'thumb_util_url.c',
  'thumb_edje.c',
  'thumb_font.c',
  'thumb_image.c',
  'thumb_music.c',
  'thumb_paged.c',
  'thumb_video.c',
])

entice_thumb_generator = executable('entice_thumb_generator',
  entice_thumb_generator_src,
  dependencies        : [ entice_deps ],
  include_directories : config_dir,
  install             : true
)

# entice thumb viewer executable

entice_thumb_viewer_src = files([
  '../entice_thumb_common.c',
  'entice_thumb_viewer.c'
])

entice_thumb_viewer = executable('entice_thumb_viewer',
  entice_thumb_viewer_src,
  dependencies        : [ entice_deps ],
  include_directories : config_dir,
  install             : true
)
