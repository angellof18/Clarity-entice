#!/usr/bin/env python3
"""Entice (C): colores dinamicos del tema de Elementary activo + panel de miniaturas #404040.
Crea src/bin/entice_colors.h con:
  entice_colors_layout(lay)  -> lee ':bg' del tema de Elementary activo y lo aplica al layout de Entice
                                (el fondo del visor sigue al tema: Clarity, Clarity-Black...)
  entice_colors_winlist(gl)  -> la lista de miniaturas usa #404040 (clase /bg/normal/scroller/base solo en ese objeto)
Edita entice_theme.c (carga del layout) y entice_winlist.c (al crear la lista). Recompilar el binario.
Las esquinas redondeadas vienen del scroller de Clarity (scroller_round).
Uso desde la raiz de Entice:  python3 entice_colors_patch.py [--color 64 64 64] | --undo
"""
import os, re, shutil, sys
T, L, H = "src/bin/entice_theme.c", "src/bin/entice_winlist.c", "src/bin/entice_colors.h"
SUF = ".bak-enticecolors"
MARK = "ENTICE-COLORS"
a = sys.argv[1:]
if "--undo" in a:
    for f in (T, L):
        if os.path.exists(f + SUF): shutil.copy(f + SUF, f); os.remove(f + SUF); print("revertido " + f)
    if os.path.exists(H): os.remove(H); print("borrado " + H)
    sys.exit(0)
col = [int(x) for x in a[a.index("--color") + 1:a.index("--color") + 4]] if "--color" in a else [64, 64, 64]
if len(col) != 3 or any(c < 0 or c > 255 for c in col): sys.exit("color invalido")
for f in (T, L):
    if not os.path.exists(f): print("falta " + f + " (ejecuta desde la raiz de Entice)"); sys.exit(1)
t = open(T, encoding="utf-8").read(); l = open(L, encoding="utf-8").read()
if MARK in t and MARK in l and os.path.exists(H): print("ya parchado"); sys.exit(0)
if MARK in t or MARK in l: print("parchado a medias: --undo y reintenta"); sys.exit(1)

HDR = '''#ifndef ENTICE_COLORS_H
#define ENTICE_COLORS_H
// ENTICE-COLORS: colores del tema de Elementary activo para los layouts de Entice
#include <Elementary.h>

static Eina_Bool _entice_bg_loaded = EINA_FALSE;
static Eina_Bool _entice_bg_ok = EINA_FALSE;
static int _entice_bg_c[12];

static void
_entice_colors_load(Evas_Object *any)
{
   Eina_Stringshare *path;
   Evas_Object *p;

   _entice_bg_loaded = EINA_TRUE;
   path = elm_theme_group_path_find(NULL, "elm/win/base/default");
   if (!path) return;
   p = edje_object_add(evas_object_evas_get(any));
   if (p)
     {
        int *c = _entice_bg_c;

        if (edje_object_file_set(p, path, "elm/win/base/default"))
          _entice_bg_ok = edje_object_color_class_get
            (p, ":bg", &c[0], &c[1], &c[2], &c[3], &c[4], &c[5],
             &c[6], &c[7], &c[8], &c[9], &c[10], &c[11]);
        evas_object_del(p);
     }
   eina_stringshare_del(path);
}

static inline Eina_Bool
entice_colors_layout(Evas_Object *lay)
{
   Evas_Object *ed;
   int *c = _entice_bg_c;

   if (!lay) return EINA_TRUE;
   if (!_entice_bg_loaded) _entice_colors_load(lay);
   ed = elm_layout_edje_get(lay);
   if (ed && _entice_bg_ok)
     edje_object_color_class_set(ed, ":bg", c[0], c[1], c[2], c[3],
                                 c[4], c[5], c[6], c[7], c[8], c[9], c[10], c[11]);
   return EINA_TRUE;
}

static inline void
entice_colors_winlist(Evas_Object *gl)
{
   Evas_Object *ed = gl ? elm_layout_edje_get(gl) : NULL;

   if (ed)
     edje_object_color_class_set(ed, "/bg/normal/scroller/base",
                                 %d, %d, %d, 255, 0, 0, 0, 0, 0, 0, 0, 0);
}
#endif
''' % tuple(col)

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
