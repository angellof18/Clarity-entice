/*
 * SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <config.h>

#include <Elementary.h>
#include <Ecore_Getopt.h>

#include "../entice_thumb_common.h"

#ifdef ERR
# undef ERR
#endif
#define ERR(...)  EINA_LOG_DOM_ERR(entice_thumb_log_dom_global, __VA_ARGS__)

#define ENTICE_THUMB_VIEWER_COPYRIGHT "(C) 2025 Vincent Torri and others"

typedef struct
{
    Eina_Strbuf *buf; /* path of Eet .ent file */
    Ecore_Exe *exe;
    Eet_File *ef;
    Evas_Object *vbox;
} Data;

static int entice_thumb_log_dom_global = 1;
static Ecore_Event_Handler *thumb_exe_del_handler = NULL;

static Ecore_Getopt options = {
    PACKAGE_NAME,
    "%prog [options] filename",
    PACKAGE_VERSION,
    ENTICE_THUMB_VIEWER_COPYRIGHT,
    "BSD 2-Clause License",
    "Simple thumb viewer written with Enlightenment Foundation Libraries.",
    EINA_TRUE,
    {
        ECORE_GETOPT_VERSION   ('V', "version"),
        ECORE_GETOPT_COPYRIGHT ('C', "copyright"),
        ECORE_GETOPT_LICENSE   ('L', "license"),
        ECORE_GETOPT_HELP      ('h', "help"),
        ECORE_GETOPT_SENTINEL
    }
};

static void
display_thumb(Data *d)
{
    int sizes[] = { 16, 32, 64, 128, 256, 512 };
    Eina_Strbuf *buf;
    size_t i;

    buf = eina_strbuf_new();
    if (!buf)
        return;

    for (i = 0; i < sizeof(sizes) / sizeof(int); i++)
    {
        Evas_Object *o;
        unsigned int *thumb_img;
        int size = 0;
        Eina_Bool ret;

        eina_strbuf_reset(buf);

        if (!eina_strbuf_append_printf(buf, "image/thumb/%u", sizes[i]))
            continue;

        thumb_img = eet_read(d->ef, eina_strbuf_string_get(buf), &size);

        o = elm_image_add(d->vbox);
        ret = elm_image_memfile_set(o, thumb_img, size, "jpg", NULL);
        if (!ret)
        {
            ERR("file '%s' is not an image file or format is not supported.",
                eet_file_get(d->ef));
            continue;
        }

        evas_object_size_hint_min_set(o, sizes[i], sizes[i]);
        evas_object_size_hint_max_set(o, sizes[i], sizes[i]);

        elm_box_pack_end(d->vbox, o);
        evas_object_show(o);
    }

    eina_strbuf_free(buf);
}

static Eina_Bool
_cb_thumb_exe_del(void *data, int ev_type EINA_UNUSED, void *event)
{
    Data *d = data;
    Ecore_Exe_Event_Del *ev = event;

    if (d->exe != ev->exe)
        return ECORE_CALLBACK_PASS_ON;

    if (ev->exit_code == 0)
    {
        ERR("thumb generated");
        d->ef = eet_open(eina_strbuf_string_get(d->buf), EET_FILE_MODE_READ);
        if (!d->ef)
            return ECORE_CALLBACK_PASS_ON;
        display_thumb(d);
        eet_close(d->ef);
        eina_strbuf_free(d->buf);
    }

    return ECORE_CALLBACK_DONE;
}

EAPI_MAIN int
elm_main(int argc, char **argv)
{
    Eet_File *ef;
    Ecore_Exe *exe;
    Evas_Object *win;
    Evas_Object *scroller;
    Evas_Object *vbox;
    Evas_Object *o;
    Eina_Strbuf *buf;
    Eina_Bool quit_option = EINA_FALSE;
    Ecore_Getopt_Value values[] = {
        ECORE_GETOPT_VALUE_BOOL(quit_option),
        ECORE_GETOPT_VALUE_BOOL(quit_option),
        ECORE_GETOPT_VALUE_BOOL(quit_option),
        ECORE_GETOPT_VALUE_BOOL(quit_option),

        ECORE_GETOPT_VALUE_NONE
    };
    int win_w;
    int win_h;
    int img_w;
    int img_h;
    int args;
    Eina_Bool ret;
    Eina_Bool ok = EINA_FALSE;

    entice_thumb_log_dom_global = eina_log_domain_register(PACKAGE_NAME, NULL);
    if (entice_thumb_log_dom_global < 0)
    {
        EINA_LOG_CRIT("could not create log domain '" PACKAGE_NAME "'.");
        goto end;
    }

    args = ecore_getopt_parse(&options, values, argc, argv);
    if (args < 0)
    {
        ERR("Could not parse command line options.");
        goto unregister_log;
    }

    if (quit_option)
        goto unregister_log;

    if (args != (argc - 1))
    {
        ecore_getopt_help(stdout, &options);
        goto unregister_log;
    }

    elm_policy_set(ELM_POLICY_QUIT, ELM_POLICY_QUIT_LAST_WINDOW_CLOSED);

    win = elm_win_add(NULL, "Entice", ELM_WIN_BASIC);
    if (!win)
    {
        ERR("could not create elm window.");
        goto unregister_log;
    }

    elm_win_autodel_set(win, EINA_TRUE);

    /* background */
    o = elm_bg_add(win);
    evas_object_size_hint_weight_set(o, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    elm_object_style_set(o, "grad_vert_focus_title_match");
    elm_win_resize_object_add(win, o);
    evas_object_show(o);

    /* scroller */
    o = elm_scroller_add(win);
    elm_scroller_policy_set(o,
                            ELM_SCROLLER_POLICY_AUTO, ELM_SCROLLER_POLICY_AUTO);
    elm_scroller_bounce_set(o, EINA_TRUE, EINA_TRUE);
    evas_object_size_hint_weight_set(o, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(o, EVAS_HINT_FILL, EVAS_HINT_FILL);
    elm_win_resize_object_add(win, o);
    evas_object_show(o);
    scroller = o;

    /* vbox */
    o = elm_box_add(scroller);
    evas_object_size_hint_weight_set(o, EVAS_HINT_EXPAND, 0.0);
    evas_object_size_hint_align_set(o, EVAS_HINT_FILL, 0.0);
    elm_object_content_set(scroller, o);
    evas_object_show(o);
    vbox = o;

    /* original image */
    o = elm_image_add(vbox);
    ret = elm_image_file_set(o, argv[args], NULL);
    if (!ret)
    {
        ERR("file '%s' is not an image file or format is not supported.",
            argv[args]);
        goto unregister_log;
    }
    evas_object_size_hint_weight_set(o, EVAS_HINT_EXPAND, EVAS_HINT_EXPAND);
    evas_object_size_hint_align_set(o, EVAS_HINT_FILL, EVAS_HINT_FILL);
    elm_box_pack_end(vbox, o);
    evas_object_show(o);

    buf = eina_strbuf_new();
    if (!buf)
        goto unregister_log;

    elm_image_object_size_get(o, &img_w, &img_h);
    evas_object_size_hint_min_set(o, img_w, img_h);
    evas_object_size_hint_max_set(o, img_w, img_h);
    eina_strbuf_append_printf(buf, "Entice Thumb Viewer - %s %dx%d",
                              argv[args], img_w, img_h);
    elm_win_title_set(win, eina_strbuf_string_get(buf));
    eina_strbuf_free(buf);

    buf = entice_thumb_path_get(argv[args]);
    if (!buf)
    {
        ERR("can not create thumb path of '%s'", argv[args]);
        goto unregister_log;
    }

    /* check if thumb file already exists */
    ef = eet_open(eina_strbuf_string_get(buf), EET_FILE_MODE_READ);
    if (ef)
    {
        unsigned char sha[20];
        Data d;

        /* thumb file exists - check meta data */
        if (entice_thumb_sha1(argv[args], sha))
        {
            char *sha_orig;
            int size = 0;

            sha_orig = eet_read(ef, "orig/stat/sha1", &size);
            if ((sha_orig) && (size == 20))
            {
                if (!memcmp(sha, sha_orig, 20))
                    ok = EINA_TRUE; // sha1 of stat data matches - ok
            }
        }

        if (ok)
        {
            d.buf = NULL;
            d.ef = ef;
            d.vbox = vbox;
            display_thumb(&d);
        }

        eet_close(ef);
    }

    if (!ok)
    {
        /* need to generate */
        Data d;
        Eina_Strbuf *cmd;

        cmd = entice_thumb_gen_cmd_get(argv[args]);
        if (!cmd)
        {
            eina_strbuf_free(buf);
            goto unregister_log;
        }
        eina_strbuf_append_buffer(cmd, buf);
        exe = ecore_exe_run(eina_strbuf_string_get(cmd), NULL);
        d.buf = buf;
        d.exe = exe;
        d.ef = NULL;
        d.vbox = vbox;
        thumb_exe_del_handler = ecore_event_handler_add(ECORE_EXE_EVENT_DEL,
                                                        _cb_thumb_exe_del,
                                                        &d);
    }

    win_w = 960;
    win_h = 540;
    evas_object_resize(win,
                       win_w * elm_config_scale_get(),
                       win_h * elm_config_scale_get());

    evas_object_show(win);

    elm_run();

    return 0;

  unregister_log:
    eina_log_domain_unregister(entice_thumb_log_dom_global);
    entice_thumb_log_dom_global = -1;
  end:
    return 1;
}
ELM_MAIN()
