/*
 * SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <config.h>

#include <Elementary.h>
#include <stdint.h>

#include "entice_private.h"
#include "entice_config.h"
#include "entice_image.h"
#include "entice_thumb_common.h"
#include "entice_win.h"
#include "entice_winlist.h"
#include "entice_colors.h" // ENTICE-CLR2

/*============================================================================*
 *                                  Local                                     *
 *============================================================================*/

static const char *_entice_winlist_mime_get(const char *file);
static const int _entice_winlist_thumb_size_min = 92;
/* Allow cold caches and slower decoders time to finish (0.1s per tick). */
static const int _entice_winlist_thumb_progress_timeout_ticks = 300;

static int
_entice_winlist_thumb_size_get(Evas_Object *obj)
{
    int w = 0;
    int h = 0;
    int col_w;
    int s;

    evas_object_geometry_get(obj, NULL, NULL, &w, &h);
    if (w <= 0)
        evas_object_size_hint_min_get(obj, &w, &h);

    if (h <= 0)
        h = w;

    /* Row uses 3 homogeneous columns: left spacer, thumb, right spacer. */
    col_w = w / 3;
    s = col_w - 8;
    if ((h - 8) < s)
        s = h - 8;
    if (s < _entice_winlist_thumb_size_min)
        s = _entice_winlist_thumb_size_min;

    return s;
}

static Eina_Bool
_entice_winlist_thumb_is_valid(const char *path, const char *thumb)
{
    Eet_File *ef;
    unsigned char sha[20];
    Eina_Bool ok = EINA_FALSE;

    ef = eet_open(thumb, EET_FILE_MODE_READ);
    if (!ef)
        return EINA_FALSE;

    if (entice_thumb_sha1(path, sha))
    {
        char *sha_orig;
        int size = 0;

        sha_orig = eet_read(ef, "orig/stat/sha1", &size);
        if ((sha_orig) && (size == 20) && (!memcmp(sha, sha_orig, 20)))
            ok = EINA_TRUE;
        free(sha_orig);
    }

    eet_close(ef);

    return ok;
}

static Eina_Bool
_entice_winlist_thumb_display(Evas_Object *parent, Entice_List_Data *d)
{
    static const char *const keys[] = {
        "image/thumb/256",
        "image/thumb/128",
        "image/thumb/64",
        "image/thumb/32",
        "image/preview"
    };
    Eina_Strbuf *buf;
    const char *thumb;
    Eet_File *ef;
    Evas_Object *o;
    Evas_Object *img;
    int size;
    size_t i;

    buf = entice_thumb_path_get(d->path);
    if (!buf)
        return EINA_FALSE;

    thumb = eina_strbuf_string_get(buf);
    ef = eet_open(thumb, EET_FILE_MODE_READ);
    if (!ef)
    {
        eina_strbuf_free(buf);
        return EINA_FALSE;
    }

    o = elm_image_add(parent);
    img = elm_image_object_get(o);
    if (!img)
    {
        evas_object_del(o);
        eet_close(ef);
        eina_strbuf_free(buf);
        return EINA_FALSE;
    }
    size = _entice_winlist_thumb_size_get(parent);
    elm_image_resizable_set(o, EINA_TRUE, EINA_TRUE);
    elm_image_aspect_fixed_set(o, EINA_TRUE);
    elm_image_fill_outside_set(o, EINA_FALSE);
    evas_object_size_hint_weight_set(o, 0.0, 0.0);
    evas_object_size_hint_align_set(o, 0.5, 0.5);
    evas_object_size_hint_min_set(o,
                                  size,
                                  size);
    evas_object_size_hint_max_set(o,
                                  size,
                                  size);

    for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++)
    {
        unsigned int *thumb_img;
        unsigned int tw = 0;
        unsigned int th = 0;
        int alpha = 0;
        int compress = 0;
        int quality = 0;
        Eet_Image_Encoding lossy = EET_IMAGE_LOSSLESS;

        thumb_img = eet_data_image_read(ef, keys[i], &tw, &th,
                                        &alpha, &compress, &quality, &lossy);
        if ((!thumb_img) || (tw <= 0) || (th <= 0))
            continue;

        evas_object_image_size_set(img, tw, th);
        evas_object_image_alpha_set(img, alpha);
        evas_object_image_data_copy_set(img, thumb_img);
        free(thumb_img);
        elm_table_pack(d->tb, o, 0, 0, 1, 1);
        evas_object_show(o);
        eet_close(ef);
        eina_strbuf_free(buf);
        return EINA_TRUE;
    }

    eet_close(ef);
    evas_object_del(o);
    eina_strbuf_free(buf);

    return EINA_FALSE;
}

static void
_entice_winlist_thumb_error_display(Evas_Object *parent)
{
    Evas_Object *o;
    int size;

    if (!parent)
        return;

    size = _entice_winlist_thumb_size_get(parent);
    o = evas_object_data_get(parent, "warning_icon");
    if (o)
    {
        evas_object_size_hint_min_set(o, size, size);
        evas_object_size_hint_max_set(o, size, size);
        evas_object_show(o);
        return;
    }

    o = elm_icon_add(parent);
    elm_icon_standard_set(o, "dialog-warning");
    evas_object_size_hint_weight_set(o, 0.0, 0.0);
    evas_object_size_hint_align_set(o, 0.5, 0.5);
    evas_object_size_hint_min_set(o, size, size);
    evas_object_size_hint_max_set(o, size, size);
    elm_table_pack(parent, o, 0, 0, 1, 1);
    evas_object_show(o);
    evas_object_data_set(parent, "warning_icon", o);
}

static void
_entice_winlist_thumb_error_hide(Evas_Object *parent)
{
    Evas_Object *o;

    if (!parent)
        return;

    o = evas_object_data_get(parent, "warning_icon");
    if (o)
        evas_object_hide(o);
}

static void
_entice_winlist_thumb_error_prepare(Evas_Object *parent)
{
    _entice_winlist_thumb_error_display(parent);
    _entice_winlist_thumb_error_hide(parent);
}

static Eina_Bool
_entice_winlist_thumb_generate(const char *path, const char *thumb)
{
    Eina_Strbuf *cmd;
    const char *mime;
    char *s;
    Ecore_Exe *exe;

    cmd = eina_strbuf_new();
    if (!cmd)
        return EINA_FALSE;

    mime = _entice_winlist_mime_get(path);
    if (!mime)
    {
        eina_strbuf_free(cmd);
        return EINA_FALSE;
    }

    eina_strbuf_append(cmd, PACKAGE_BIN_DIR);
    eina_strbuf_append(cmd, "/entice_thumb_generator");
#if _WIN32
    eina_strbuf_append(cmd, ".exe");
#endif
    eina_strbuf_append_char(cmd, ' ');

    s = ecore_file_escape_name(path);
    if (!s)
    {
        eina_strbuf_free(cmd);
        return EINA_FALSE;
    }
    eina_strbuf_append(cmd, s);
    free(s);

    eina_strbuf_append_char(cmd, ' ');
    eina_strbuf_append(cmd, mime);
    eina_strbuf_append_char(cmd, ' ');

    s = ecore_file_escape_name(thumb);
    if (!s)
    {
        eina_strbuf_free(cmd);
        return EINA_FALSE;
    }
    eina_strbuf_append(cmd, s);
    free(s);

    exe = ecore_exe_run(eina_strbuf_string_get(cmd), NULL);
    eina_strbuf_free(cmd);
    return exe != NULL;
}

static Eina_Bool
_entice_winlist_progressbar_value_set(void *data)
{
    Evas_Object *tb;
    Evas_Object *pb;
    Eina_Strbuf *buf;
    Eina_Bool ready = EINA_FALSE;
    int ticks = 0;
    double progress;
    Entice_List_Data *d = data;

    tb = d->tb;
    if (!tb)
        return ECORE_CALLBACK_CANCEL;

    pb = evas_object_data_get(tb, "progressbar");

    if (pb)
    {
        progress = elm_progressbar_value_get(pb);
        progress += 0.0123;
        if (progress > 1.0) progress = 0.0;
        elm_progressbar_value_set(pb, progress);
    }

    ticks = (int)(intptr_t)evas_object_data_get(tb, "progress_ticks");
    ticks++;
    evas_object_data_set(tb, "progress_ticks", (void *)(intptr_t)ticks);

    buf = entice_thumb_path_get(d->path);
    if (buf)
    {
        ready = _entice_winlist_thumb_is_valid(d->path, eina_strbuf_string_get(buf));
        eina_strbuf_free(buf);
    }

    if ((!ready) && (ticks >= _entice_winlist_thumb_progress_timeout_ticks))
    {
        d->thumb_gen_requested = EINA_FALSE;
        d->thumb_failed = EINA_TRUE;

        /* This callback runs from the timer itself, so just detach it and
         * return CANCEL; ecore will free the timer exactly once. */
        evas_object_data_del(tb, "timer");

        if (pb)
            elm_progressbar_pulse(pb, EINA_FALSE);
        if (pb)
            evas_object_del(pb);
        evas_object_data_del(tb, "progressbar");
        evas_object_data_del(tb, "progress_ticks");
        _entice_winlist_thumb_error_display(tb);
        return ECORE_CALLBACK_CANCEL;
    }

    if (!ready)
        return ECORE_CALLBACK_RENEW;

    d->thumb_gen_requested = EINA_FALSE;
    d->thumb_failed = EINA_FALSE;

    /* Same rule as above: do not delete the running timer explicitly. */
    evas_object_data_del(tb, "timer");

    if (pb)
        elm_progressbar_pulse(pb, EINA_FALSE);
    if (pb)
        evas_object_del(pb);
    evas_object_data_del(tb, "progressbar");
    evas_object_data_del(tb, "progress_ticks");
    _entice_winlist_thumb_error_hide(tb);
    if (!_entice_winlist_thumb_display(tb, d))
        _entice_winlist_thumb_error_display(tb);

    return ECORE_CALLBACK_CANCEL;
}

static void
_entice_winlist_table_del_cb(void *data, Evas *e EINA_UNUSED, Evas_Object *obj, void *event_info EINA_UNUSED)
{
    Entice_List_Data *d = data;
    Ecore_Timer *timer;

    timer = evas_object_data_del(obj, "timer");
    if (timer)
        ecore_timer_del(timer);
    if ((d) && (d->tb == obj))
        d->tb = NULL;
}

static void
entice_winlist_genlist_sel(void *data, Evas_Object *obj EINA_UNUSED, void *event_info)
{
    Entice *entice;
    Eina_List *ll;
    Entice_List_Data *selected;
    Entice_List_Data *item_data;
    Evas_Object *win = data;

    if (!event_info)
        return;

    selected = elm_object_item_data_get(event_info);
    if (!selected)
        return;

    entice = evas_object_data_get(win, "entice");
    if (!entice)
        return;

    EINA_LIST_FOREACH(entice->images, ll, item_data)
    {
        if (item_data == selected)
        {
            entice_image_file_set(entice->image, ll);
            if (entice->event_kbd)
                elm_object_focus_set(entice->event_kbd, EINA_TRUE);
            return;
        }
    }
}

void
entice_winlist_current_sync(Evas_Object *win)
{
    Entice *entice;
    Entice_List_Data *data;

    if (!win)
        return;

    entice = evas_object_data_get(win, "entice");
    if ((!entice) || (!entice->wl_gl) || (!entice->image_current))
        return;

    data = eina_list_data_get(entice->image_current);
    if ((!data) || (!data->item))
        return;

    elm_genlist_item_selected_set(data->item, EINA_TRUE);
    elm_genlist_item_bring_in(data->item, ELM_GENLIST_ITEM_SCROLLTO_IN);
}

static const char *
_entice_winlist_mime_get(const char *file)
{
  if (eina_fnmatch("*.edj", file, EINA_FNMATCH_CASEFOLD))
    return "application/x-edje";
  return efreet_mime_type_get(file);
}

static Evas_Object *
entice_winlist_genlist_content_get(void *data, Evas_Object *obj, const char *part)
{
    Entice_List_Data *d = data;
    Eina_Bool ok = EINA_FALSE;
    Eina_Bool can_generate = EINA_FALSE;
    int size;

    if (strcmp(part, "elm.swallow.content"))
        return NULL;

    size = _entice_winlist_thumb_size_get(obj);
    d->tb = elm_table_add(obj);
    evas_object_size_hint_weight_set(d->tb, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(d->tb, EVAS_HINT_FILL, EVAS_HINT_FILL);
    evas_object_size_hint_min_set(d->tb,
                                  1,
                                  size);
    evas_object_show(d->tb);

    evas_object_event_callback_add(d->tb, EVAS_CALLBACK_DEL,
                                   _entice_winlist_table_del_cb, d);

    {
        Ecore_Timer *timer;
        Eina_Strbuf *buf;

        if (d->thumb_failed)
        {
            _entice_winlist_thumb_error_display(d->tb);
            return d->tb;
        }

        // TODO: check if d->path needs thumbnail (image, edje, ...)

        buf = entice_thumb_path_get(d->path);
        if (buf)
        {
            const char *thumb;
            can_generate = EINA_TRUE;

            thumb = eina_strbuf_string_get(buf);
            ok = _entice_winlist_thumb_is_valid(d->path, thumb);
            if (!ok)
            {
                if (!d->thumb_gen_requested)
                {
                    d->thumb_gen_requested =
                        _entice_winlist_thumb_generate(d->path, thumb);
                    can_generate = d->thumb_gen_requested;
                }
            }
            else
                d->thumb_gen_requested = EINA_FALSE;
            eina_strbuf_free(buf);
            buf = NULL;
        }
        else
            d->thumb_gen_requested = EINA_FALSE;

        if (ok)
        {
            /* display thumb */
            if (!_entice_winlist_thumb_display(d->tb, d))
                ok = EINA_FALSE;
            else
                d->thumb_failed = EINA_FALSE;
        }
        if (!ok)
        {
            if (!can_generate)
            {
                d->thumb_failed = EINA_TRUE;
                _entice_winlist_thumb_error_display(d->tb);
                return d->tb;
            }
            /* prebuild warning icon hidden; show it instantly only on failure */
            _entice_winlist_thumb_error_prepare(d->tb);

            if (!evas_object_data_get(d->tb, "progressbar"))
            {
                Evas_Object *o;

                o = elm_progressbar_add(obj);
                elm_object_style_set(o, "wheel");
                elm_progressbar_pulse_set(o, EINA_TRUE);
                elm_progressbar_pulse(o, EINA_TRUE);
                evas_object_size_hint_min_set(o,
                                              size,
                                              size);
                evas_object_size_hint_max_set(o,
                                              size,
                                              size);
                evas_object_size_hint_align_set(o, 0.5, 0.5);
                elm_table_pack(d->tb, o, 0, 0, 1, 1);
                evas_object_show(o);
                evas_object_data_set(d->tb, "progressbar", o);
            }

            timer = evas_object_data_get(d->tb, "timer");
            if (!timer)
            {
                evas_object_data_set(d->tb, "progress_ticks", (void *)(intptr_t)0);
                timer = ecore_timer_add(0.1,
                                        _entice_winlist_progressbar_value_set, data);
                evas_object_data_set(d->tb, "timer", timer);
            }
        }
    }

    return d->tb;
}

static void
_entice_winlist_genlist_del(void *data, Evas_Object *obj EINA_UNUSED)
{
    Entice_List_Data *d = data;
    Evas_Object *pb;
    Ecore_Timer *timer;
    Evas_Object *tb = obj;

    /* in case some progressbar have not been built */
    pb = evas_object_data_get(tb, "progressbar");
    if (pb)
        elm_progressbar_pulse_set(pb, EINA_FALSE);
    evas_object_data_del(tb, "progress_ticks");

    timer = evas_object_data_del(tb, "timer");
    if (timer)
    {
        ecore_timer_del(timer);
        timer = NULL;
    }

    if ((d) && (d->tb == tb))
        d->tb = NULL;

}

/*============================================================================*
 *                                 Global                                     *
 *============================================================================*/

void
entice_winlist_show(Evas_Object *win)
{
    Entice *entice;
    Eina_List *ll;
    Entice_List_Data *data;

    entice = evas_object_data_get(win, "entice");
    if (entice->wl_visible)
        return;

    if (!entice->wl_gl)
    {
        entice->wl_gl =  elm_genlist_add(win);
        /* for perf : homogeneous */
        elm_genlist_homogeneous_set(entice->wl_gl, EINA_FALSE);
        elm_genlist_select_mode_set(entice->wl_gl, ELM_OBJECT_SELECT_MODE_ALWAYS);
        evas_object_size_hint_align_set(entice->wl_gl, EVAS_HINT_FILL, EVAS_HINT_FILL);
        evas_object_size_hint_weight_set(entice->wl_gl, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
        evas_object_show(entice->wl_gl);

        entice->wl_gl_ic = elm_genlist_item_class_new();
        entice->wl_gl_ic->item_style = "full";
        entice->wl_gl_ic->func.content_get = entice_winlist_genlist_content_get;
        entice->wl_gl_ic->func.del = _entice_winlist_genlist_del;

        EINA_LIST_FOREACH(entice->images, ll, data)
        {
            data->item = elm_genlist_item_append(entice->wl_gl,
                                                 entice->wl_gl_ic,
                                                 data,
                                                 NULL,
                                                 ELM_GENLIST_ITEM_NONE,
                                                 entice_winlist_genlist_sel,
                                                 win);
        }

        elm_object_part_content_set(entice->layout, "entice.winlist", entice->wl_gl);
        entice_colors_winlist(entice->wl_gl); // ENTICE-CLR2
    }

    entice_winlist_current_sync(win);
    entice->wl_visible = EINA_TRUE;
}

void
entice_winlist_hide(Evas_Object *win)
{
    Entice *entice;

    entice = evas_object_data_get(win, "entice");
    if (!entice->wl_visible)
        return;

    entice->wl_visible = EINA_FALSE;
}

void
entice_winlist_toggle(Evas_Object *win)
{
    Entice *entice;

    entice = evas_object_data_get(win, "entice");

    if (entice->wl_visible)
        elm_layout_signal_emit(entice->layout, "state,winlist,hide", "entice");
    else
        elm_layout_signal_emit(entice->layout, "state,winlist,show", "entice");
}
