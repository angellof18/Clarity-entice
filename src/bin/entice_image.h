/*
 * SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef ENTICE_IMAGE_H
#define ENTICE_IMAGE_H

typedef enum
{
    ENTICE_ZOOM_MODE_NORMAL,
    ENTICE_ZOOM_MODE_FIT
} Entice_Zoom_Mode;


Evas_Object *entice_image_add(Evas_Object *win);

void entice_image_file_set(Evas_Object *obj, Eina_List *image);

const char *entice_image_file_get(Evas_Object *obj);

void entice_image_size_get(Evas_Object *obj, int *w, int *h);

void entice_image_rotate(Evas_Object *obj, unsigned int rot);

void entice_image_zoom_mode_set(Evas_Object *obj, Entice_Zoom_Mode zoom_mode);

Entice_Zoom_Mode entice_image_zoom_mode_get(Evas_Object *obj);

void entice_image_smooth_set(Evas_Object *obj, Eina_Bool smooth);

Eina_Bool entice_image_smooth_get(Evas_Object *obj);

void entice_image_zoom_set(Evas_Object *obj, int zoom);

int entice_image_zoom_get(Evas_Object *obj);

void entice_image_zoom_increase(Evas_Object *obj);

void entice_image_zoom_decrease(Evas_Object *obj);

void entice_image_update(Evas_Object *obj);

char *entice_image_title_get(Evas_Object *obj);

#endif /* ENTICE_IMAGE_H */
