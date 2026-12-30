/*
 * SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef ENTICE_THUMB_H
#define ENTICE_THUMB_H

Eina_Bool entice_thumb_sha1(const char *file, unsigned char dst[20]);
Eina_Strbuf *entice_thumb_path_get(const char *path);
Eina_Strbuf *entice_thumb_gen_cmd_get(const char *path);

#endif /* ENTICE_THUMB_H */
