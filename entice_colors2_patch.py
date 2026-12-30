#!/usr/bin/env python3
"""Entice (C): colores dinamicos del tema de Elementary activo (version 2, sustituye a entice_colors_patch.py).
Lee del tema de Elementary en uso estas clases de color:
   :bg                           -> fondo del visor
   /bg/normal/frame              -> relleno del panel de miniaturas (clase /bg/normal/scroller/base solo en ese objeto)
   /fg/normal/frame/separator    -> contorno del panel (parte entice.winlist.ring del tema)
Si el tema no define una clase, Entice conserva el valor por defecto. Edita entice_theme.c y entice_winlist.c y crea entice_colors.h.
Si aplicaste entice_colors_patch.py: primero  python3 entice_colors_patch.py --undo
Uso desde la raiz de Entice:  python3 entice_colors2_patch.py | --undo     (recompilar el binario)
"""
import os, re, shutil, sys
T, L, H = "src/bin/entice_theme.c", "src/bin/entice_winlist.c", "src/bin/entice_colors.h"
SUF = ".bak-enticeclr2"
MARK = "ENTICE-CLR2"
OLD = "ENTICE-COLORS"
if "--undo" in sys.argv:
    for f in (T, L):
        if os.path.exists(f + SUF): shutil.copy(f + SUF, f); os.remove(f + SUF); print("revertido " + f)
    if os.path.exists(H): os.remove(H); print("borrado " + H)
    sys.exit(0)
for f in (T, L):
    if not os.path.exists(f): print("falta " + f + " (ejecuta desde la raiz de Entice)"); sys.exit(1)
t = open(T, encoding="utf-8").read(); l = open(L, encoding="utf-8").read()
if OLD in t or OLD in l: print("primero: python3 entice_colors_patch.py --undo"); sys.exit(1)
if MARK in t and MARK in l and os.path.exists(H): print("ya parchado"); sys.exit(0)
if MARK in t or MARK in l: print("parchado a medias: --undo y reintenta"); sys.exit(1)

HDR = r'''#ifndef ENTICE_COLORS_H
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
   return EINA_TRUE;
}

static inline void
entice_colors_winlist(Evas_Object *gl)
{
   Evas_Object *ed;

   if (!gl) return;
   if (!_ec_loaded) _ec_load(gl);
   ed = elm_layout_edje_get(gl);
   _ec_apply(ed, EC_FRAME, "/bg/normal/scroller/base");
}
#endif
'''

def add_include(s, f):
    incs = [m for m in re.finditer(r'^#include .*$', s, re.M) if m.start() < 4000]
    if not incs: print(f + ": no encuentro #include"); sys.exit(1)
    e = incs[-1].end()
    return s[:e] + '\n#include "entice_colors.h" // ' + MARK + s[e:]

A1 = "if (elm_layout_file_set(entice->layout, entice_theme_default_get(entice), group))"
if t.count(A1) != 1: print("entice_theme.c: ancla %d veces" % t.count(A1)); sys.exit(1)
t = t.replace(A1, "if (elm_layout_file_set(entice->layout, entice_theme_default_get(entice), group) &&\n        entice_colors_layout(entice->layout)) // " + MARK)
t = add_include(t, T)

A2 = 'elm_object_part_content_set(entice->layout, "entice.winlist", entice->wl_gl);'
if l.count(A2) != 1: print("entice_winlist.c: ancla %d veces" % l.count(A2)); sys.exit(1)
i = l.index(A2); ls = l.rfind("\n", 0, i) + 1; ind = l[ls:i]
if ind.strip(): print("ancla no esta sola en su linea"); sys.exit(1)
prev = l[:ls].rstrip().splitlines()[-1].strip()
if not prev.endswith((";", "{", "}", ":")): print("linea previa sugiere if sin llaves: %r" % prev); sys.exit(1)
l = l[:i + len(A2)] + "\n" + ind + "entice_colors_winlist(entice->wl_gl); // " + MARK + l[i + len(A2):]
l = add_include(l, L)

for f, s in ((T, t), (L, l)):
    shutil.copy(f, f + SUF); open(f, "w", encoding="utf-8").write(s)
open(H, "w", encoding="utf-8").write(HDR)
print("ok. Recompila: ninja -C build")
