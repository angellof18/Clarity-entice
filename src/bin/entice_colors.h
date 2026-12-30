#ifndef ENTICE_COLORS_H
#define ENTICE_COLORS_H
// ENTICE-CLR2: colores del tema de Elementary activo para Entice
#include <Elementary.h>

enum { EC_BG, EC_FRAME, EC_SEP, EC_N };
static const char *_ec_name[EC_N] = { ":bg", "/bg/normal/frame", "/fg/normal/frame/separator" };
static Eina_Bool _ec_loaded = EINA_FALSE;
static Eina_Bool _ec_ok[EC_N];
static int _ec_c[EC_N][12];

static void
_ec_load(Evas_Object *any)
{
   Eina_Stringshare *path;
   Evas_Object *p;
   int i;

   _ec_loaded = EINA_TRUE;
   path = elm_theme_group_path_find(NULL, "elm/win/base/default");
   if (!path) return;
   p = edje_object_add(evas_object_evas_get(any));
   if (p)
     {
        if (edje_object_file_set(p, path, "elm/win/base/default"))
          {
             for (i = 0; i < EC_N; i++)
               {
                  int *c = _ec_c[i];
                  _ec_ok[i] = edje_object_color_class_get
                    (p, _ec_name[i], &c[0], &c[1], &c[2], &c[3], &c[4], &c[5],
                     &c[6], &c[7], &c[8], &c[9], &c[10], &c[11]);
               }
          }
        evas_object_del(p);
     }
   eina_stringshare_del(path);
}

static void
_ec_apply(Evas_Object *ed, int i, const char *as)
{
   int *c = _ec_c[i];

   if (!ed || !_ec_ok[i]) return;
   edje_object_color_class_set(ed, as, c[0], c[1], c[2], c[3], c[4], c[5],
                               c[6], c[7], c[8], c[9], c[10], c[11]);
}

static inline Eina_Bool
entice_colors_layout(Evas_Object *lay)
{
   Evas_Object *ed;

   if (!lay) return EINA_TRUE;
   if (!_ec_loaded) _ec_load(lay);
   ed = elm_layout_edje_get(lay);
   _ec_apply(ed, EC_BG, ":bg");
   _ec_apply(ed, EC_SEP, "/fg/normal/frame/separator");
   _ec_apply(ed, EC_FRAME, "/bg/normal/frame"); // ENTICE-CLR3
   return EINA_TRUE;
}

static inline void
entice_colors_winlist(Evas_Object *gl)
{
   Evas_Object *ed;

   if (!gl) return;
   if (!_ec_loaded) _ec_load(gl);
   ed = elm_layout_edje_get(gl);
   if (ed) // ENTICE-CLR3: la lista no pinta fondo; lo dibuja el tema (entice.winlist.fill)
     edje_object_color_class_set(ed, "/bg/normal/scroller/base", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
#endif
