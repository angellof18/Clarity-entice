#!/usr/bin/env python3
"""Entice (data/themes/default.edc, grupo entice/core):
1) Fondo del visor: la parte "bg" pasa de la imagen en mosaico bg.png a un RECT liso con la clase de color :bg.
2) Panel de miniaturas (entice.winlist): flotante, separado --margin px (defecto 10) de los bordes arriba, abajo e izquierda.
   Se desliza igual que antes. El color #404040 y las esquinas redondeadas las pone entice_colors_patch.py (C).
Uso desde la raiz de Entice:  python3 entice_theme_patch.py [--margin 10] | --undo
"""
import os, shutil, sys
F = "data/themes/default.edc"
BAK = F + ".bak-enticetheme"
MARK = "// ENTICE-THEME"
a = sys.argv[1:]
if "--undo" in a:
    if not os.path.exists(BAK): print("no hay backup"); sys.exit(1)
    shutil.copy(BAK, F); os.remove(BAK); print("revertido"); sys.exit(0)
mg = int(a[a.index("--margin") + 1]) if "--margin" in a else 10
if not os.path.exists(F): print("falta " + F); sys.exit(1)
s = open(F, encoding="utf-8").read()
if MARK in s: print("ya parchado"); sys.exit(0)

def end(t, k):
    i = t.index("{", k); d = 0
    while True:
        if t[i] == "{": d += 1
        elif t[i] == "}":
            d -= 1
            if d == 0: return i + 1
        i += 1

def part_span(t, marker):
    if t.count(marker) != 1: sys.exit("ancla %r: %d veces (esperaba 1)" % (marker, t.count(marker)))
    k = t.index(marker)
    if marker.startswith("part"):
        st = k                            # el marcador ya empieza en "part {"
    else:
        st = t.rfind("{", 0, k)           # llave de apertura de la parte
        st = t.rfind("part", 0, st)       # palabra "part"
    return st, end(t, st)

# 1) fondo
a, b = part_span(s, 'part { name: "bg"; mouse_events: 0;')
NEWBG = ('part { name: "bg"; type: RECT; mouse_events: 0; ' + MARK + '\n'
         '        description { state: "default" 0.0;\n'
         '          color_class: ":bg";\n'
         '        }\n'
         '      }')
s = s[:a] + NEWBG + s[b:]

# 2) winlist flotante
a, b = part_span(s, 'name: "entice.winlist";')
p = s[a:b]
def r1(p, old, new):
    if p.count(old) != 1: sys.exit("winlist: %r aparece %d veces" % (old, p.count(old)))
    return p.replace(old, new)
p = r1(p, "rel1.offset: -WINLIST_W 0;", "rel1.offset: (-WINLIST_W + %d) %d;" % (mg, mg))
p = r1(p, "rel2.offset: -1 -1;", "rel2.offset: -1 -%d;" % (mg + 1))
p = r1(p, "rel1.offset: 0 0;", "rel1.offset: %d %d;" % (mg, mg))
p = r1(p, "rel2.offset: (WINLIST_W - 1) -1;", "rel2.offset: (WINLIST_W - 1) -%d;" % (mg + 1))
s = s[:a] + p + s[b:]
shutil.copy(F, BAK)
open(F, "w", encoding="utf-8").write(s)
print("ok: fondo :bg, panel flotante con margen %d. Recompila el tema." % mg)
