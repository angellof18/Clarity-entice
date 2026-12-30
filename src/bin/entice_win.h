/*
 * SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef ENTICE_WIN_H
#define ENTICE_WIN_H

typedef struct Entice                 Entice;
typedef struct Entice_List_Data       Entice_List_Data;
typedef struct Entice_Hover_Menu_Item Entice_Hover_Menu_Item;

struct Entice_List_Data
{
    const char *path;
    unsigned long date;
    /* winlist */
    Elm_Object_Item *item;
    Evas_Object *tb; /* table to overlay thumb over prograssbar */
    Eina_Bool thumb_gen_requested;
    Eina_Bool thumb_failed;
};

struct Entice_Hover_Menu_Item
{
    Elm_Widget_Item *item;
    int              zoom;
};

struct Entice
{
    /* window content */
    Evas_Object *scroller;
    Evas_Object *layout;
    Evas_Object *image;
    Evas_Object *event_mouse;
    Evas_Object *event_blank;
    Evas_Object *event_kbd;
    Eina_Bool focused;

    /* list of opened images */
    Eina_List *images;
    /* current displayed image */
    Eina_List *image_current;

    /* gui */
    Evas_Object *prev;                /* previous image */
    Evas_Object *next;                /* next image */
    Evas_Object *rotleft;             /* rotate left (counter clock) */
    Evas_Object *rotright;            /* rotate right (clock) */
    Evas_Object *zoomin;              /* zoom in */
    Evas_Object *zoomval;             /* button for zoom value */
    Evas_Object *zoomout;             /* zoom out */
    Evas_Object *smooth;              /* smooth */
    Evas_Object *hover_zoom;
    Evas_Object *wl_gl;               /* winlist genlist */
    Elm_Genlist_Item_Class *wl_gl_ic; /* winlist genlist item class */

    Evas_Object *menu;                /* menu icon */
    Evas_Object *fullscreen;          /* fullscreen icon */
    Evas_Object *close;               /* close icon */
    Evas_Object *menu_menu;
    Evas_Object *hover_list;
    Evas_Object *frame_exif;
    Evas_Object *about_popup;
    Eina_List *hover_zoom_items;
    Ecore_Timer *controls_timer;
    Ecore_Timer *settings_timer;
    Ecore_Timer *exif_timer;
    Eina_Bool settings_created;
    Eina_Bool settings_shown;
    Eina_Bool controls_shown;
    Eina_Bool controls_over;
    Eina_Bool exif_created;
    Eina_Bool exif_shown;
    Eina_Bool wl_visible;

    /* theme */
    Entice_Config *config;
    char *theme_file;

    /* current ui representation of zoom */
    int zoom;
    Eina_Bool bestfit;
};

Evas_Object *entice_win_add(void);

void entice_win_title_update(Evas_Object *win);

void entice_win_images_set(Evas_Object *win, Eina_List *images, Eina_List *first);

void entice_win_fullscreen_toggle(Evas_Object *win);

void entice_win_filename_copy(Evas_Object *win);

void entice_win_file_copy(Evas_Object *win);
void entice_win_about(Evas_Object *win);

#endif /* ENTICE_WIN_H */
