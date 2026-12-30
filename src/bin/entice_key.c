/*
 * SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <config.h>

#include <Elementary.h>

#include "entice_private.h"
#include "entice_config.h"
#include "entice_image.h"
#include "entice_settings.h"
#include "entice_exif.h"
#include "entice_win.h"
#include "entice_key.h"

/*============================================================================*
 *                                  Local                                     *
 *============================================================================*/

/*============================================================================*
 *                                 Global                                     *
 *============================================================================*/

void entice_key_handle(Evas_Object *win, Evas_Event_Key_Down *ev)
{
    Entice *entice;
    Eina_Bool ctrl, alt, shift, winm, meta, hyper; /* modifiers */

    ENTICE_MODIFIERS_GET(ev->modifiers);

    entice = evas_object_data_get(win, "entice");

    /* No modifier */
    if (!ctrl && !alt && !shift && !winm && !meta && !hyper)
    {
        if (!strcmp(ev->key, "F11") ||
            !strcmp(ev->keyname, "f"))
        {
            entice_win_fullscreen_toggle(win);
        }
        else if (!strcmp(ev->key, "space") ||
                 !strcmp(ev->key, "Right") ||
                 !strcmp(ev->key, "Down") ||
                 !strcmp(ev->key, "Next"))
        {
            Eina_List *next;

            next = eina_list_next(entice->image_current);
            if (next)
            {
                entice_image_file_set(entice->image, next);
            }
        }
        else if (!strcmp(ev->key, "BackSpace") ||
                 !strcmp(ev->key, "Left") ||
                 !strcmp(ev->key, "Up") ||
                 !strcmp(ev->key, "Prior"))
        {
            Eina_List *prev;

            prev = eina_list_prev(entice->image_current);
            if (prev)
            {
                entice_image_file_set(entice->image, prev);
            }
        }
        else if (!strcmp(ev->key, "Home"))
        {
            entice_image_file_set(entice->image, entice->images);
        }
        else if (!strcmp(ev->key, "End"))
        {
            entice_image_file_set(entice->image, eina_list_last(entice->images));
        }
        else if (!strcmp(ev->key, "plus") ||
                 !strcmp(ev->key, "equal"))
        {
            entice_image_zoom_increase(entice->image);
            entice_image_update(entice->image);
        }
        else if (!strcmp(ev->key, "minus"))
        {
            entice_image_zoom_decrease(entice->image);
            entice_image_update(entice->image);
        }
        else if (!strcmp(ev->keyname, "b"))
        {
            entice_image_zoom_mode_set(entice->image, ENTICE_ZOOM_MODE_FIT);
            entice_image_update(entice->image);
        }
        else if (!strcmp(ev->keyname, "s"))
        {
            entice_settings_init(win);
            if (!entice->settings_shown)
            {
                elm_object_signal_emit(entice->layout, "state,settings,show", "entice");
                entice->settings_shown = EINA_TRUE;
            }
        }
        else if (!strcmp(ev->keyname, "e"))
        {
            entice_exif_fill(win);
            if (!entice->exif_shown)
            {
                elm_object_signal_emit(entice->layout, "state,exif,show", "entice");
                entice->exif_shown = EINA_TRUE;
            }
        }
        else if (!strcmp(ev->keyname, "n"))
        {
            int w;
            int h;

            entice_image_size_get(entice->image, &w, &h);
            if ((w > 1) && (h > 1))
            {
                int sw;
                int sh;

                entice_image_zoom_set(entice->image, 100);
                entice_image_update(entice->image);
                elm_win_screen_size_get(win, NULL, NULL, &sw, &sh);
                if (w > sw)
                    w = sw;
                if (h > sh)
                    h = sh;
                evas_object_resize(win, w, h);
            }
        }
        else if (!strcmp(ev->keyname, "q"))
        {
            evas_object_del(win);
        }
        else if (!strcmp(ev->key, "Escape"))
        {
            fprintf(stderr, "Esc !!!!\n");
            fflush(stderr);

            if ((!entice->settings_shown) && (!entice->exif_shown))
            {
                evas_object_del(win);
            }
            else
            {
                elm_object_signal_emit(entice->layout, "state,settings,hide", "entice");
                entice->settings_shown = EINA_FALSE;

                elm_object_signal_emit(entice->layout, "state,exif,hide", "entice");
                entice->exif_shown = EINA_FALSE;
            }
        }
        else if (!strcmp(ev->keyname, "w"))
        {
            elm_layout_signal_emit(entice->layout, "state,winlist,show", "entice");
        }
        else if (!strcmp(ev->keyname, "0"))
        {
            Eina_Bool smooth;

            smooth = entice_image_smooth_get(entice->image);
            if (smooth) smooth = EINA_FALSE;
            else smooth = EINA_TRUE;
            entice_image_smooth_set(entice->image, smooth);
        }
        else if (eina_fnmatch("[1-8]", ev->keyname, 0))
        {
            int zoom = atoi(ev->keyname) * 100;

            if (zoom < 100) zoom = 100;
            else if (zoom > 800) zoom = 800;
            entice_image_zoom_set(entice->image, zoom);
            entice_image_update(entice->image);
            elm_layout_signal_emit(entice->layout, "state,winlist,show", "entice");
        }
    }

    /* Control modifier */
    if (ctrl && !shift)// && !alt && !shift && !winm && !meta && !hyper)
    {
        if (!strcmp(ev->keyname, "q"))
        {
            evas_object_del(win);
        }
        else if (!strcmp(ev->keyname, "r") ||
                 !strcmp(ev->key, "Right"))
        {
            entice_image_rotate(entice->image, 1);
        }
        else if (!strcmp(ev->key, "Left"))
        {
            entice_image_rotate(entice->image, 3);
        }
        else if (!strcmp(ev->keyname, "c"))
        {
            entice_win_file_copy(win);
        }
        else if (!strcmp(ev->key, "KP_0") ||
                 !strcmp(ev->key, "0"))
        {
            entice_image_zoom_set(entice->image, 100);
            entice_image_update(entice->image);
        }
    }

    /* Control + Shift modifier */
    if (ctrl && !alt && shift && !winm && !meta && !hyper)
    {
        if (!strcmp(ev->keyname, "r"))
        {
            entice_image_rotate(entice->image, 3);
        }
        else if (!strcmp(ev->keyname, "c"))
        {
            entice_win_filename_copy(win);
        }
    }

    /* Alt modifier */
    if (!ctrl && alt && !shift && !winm && !meta && !hyper)
    {
        if (!strcmp(ev->key, "Home"))
        {
            entice_image_file_set(entice->image, entice->images);
        }
        else if (!strcmp(ev->key, "End"))
        {
            entice_image_file_set(entice->image, eina_list_last(entice->images));
        }
    }

    /* Shift modifier */
    if (!ctrl && !alt && shift && !winm && !meta && !hyper)
    {
        if (eina_fnmatch("[1-8]", ev->keyname, 0))
        {
            int zoom = atoi(ev->keyname);

            if ((zoom >= 1) && (zoom <= 8))
            {
                zoom = 100 / zoom;
                entice_image_zoom_set(entice->image, zoom);
                entice_image_update(entice->image);
                elm_layout_signal_emit(entice->layout, "state,winlist,show", "entice");
            }
        }
    }
}
