/*
 * SPDX-FileCopyrightText: Vincent Torri <vincent.torri@gmail.com>
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef ENTICE_CONFIG_H
#define ENTICE_CONFIG_H

typedef struct Entice_Config_Keys_ Entice_Config_Keys;
typedef struct Entice_Config_ Entice_Config;

struct Entice_Config_Keys_
{
    const char *keyname;
    Eina_Bool   ctrl;
    Eina_Bool   alt;
    Eina_Bool   shift;
    Eina_Bool   win;
    Eina_Bool   meta;
    Eina_Bool   hyper;
    const char *cb;
};

struct Entice_Config_
{
    const char *theme;
    double      tab_zoom;
    int         cg_width;
    int         cg_height;
    int         duration_controls;
    int         order;
    Eina_Bool   automatic_orientation;
    Eina_Bool   best_fit_startup;
    Eina_Bool   custom_geometry;
    Eina_Bool   fullscreen_startup;
    Eina_Bool   play_animated;
    Eina_List  *keys;
};

void entice_config_init(void);
void entice_config_shutdown(void);
Entice_Config *entice_config_load(void);
void entice_config_del(Entice_Config *config);
void entice_config_save(Entice_Config *config);

const char *entice_config_theme_path_get(const Entice_Config *config);
const char *entice_config_theme_path_default_get(const Entice_Config *config);

#endif /* ENTICE_CONFIG_H */
