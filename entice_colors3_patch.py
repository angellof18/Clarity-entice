#!/usr/bin/env python3
"""Entice (C): ajuste de colors2 para el panel con relleno propio (entice_panel3_patch.py).
- La lista de miniaturas pierde su fondo (clase /bg/normal/scroller/base transparente solo en ese objeto).
- /bg/normal/frame se aplica al layout de Entice (lo usa la parte entice.winlist.fill).
Requiere entice_colors2_patch.py aplicado (edita src/bin/entice_colors.h). Recompilar el binario.
Uso desde la raiz de Entice:  python3 entice_colors3_patch.py | --undo
"""
import os, shutil, sys
H = "src/bin/entice_colors.h"
BAK = H + ".bak-enticeclr3"
MARK = "ENTICE-CLR3"
if "--undo" in sys.argv:
    if not os.path.exists(BAK): print("no hay backup"); sys.exit(1)
    shutil.copy(BAK, H); os.remove(BAK); print("revertido"); sys.exit(0)
if not os.path.exists(H): print("falta " + H + ": aplica entice_colors2_patch.py"); sys.exit(1)
s = open(H, encoding="utf-8").read()
if MARK in s: print("ya parchado"); sys.exit(0)
if "ENTICE-CLR2" not in s: print("no es la version 2 de entice_colors.h"); sys.exit(1)

def sub1(s, old, new):
    if s.count(old) != 1: sys.exit("ancla %r: %d veces" % (old, s.count(old)))
    return s.replace(old, new)

s = sub1(s, '   _ec_apply(ed, EC_SEP, "/fg/normal/frame/separator");\n',
         '   _ec_apply(ed, EC_SEP, "/fg/normal/frame/separator");\n'
         '   _ec_apply(ed, EC_FRAME, "/bg/normal/frame"); // ' + MARK + '\n')
s = sub1(s, '   _ec_apply(ed, EC_FRAME, "/bg/normal/scroller/base");\n',
         '   if (ed) // ' + MARK + ': la lista no pinta fondo; lo dibuja el tema (entice.winlist.fill)\n'
         '     edje_object_color_class_set(ed, "/bg/normal/scroller/base", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);\n')
shutil.copy(H, BAK)
open(H, "w", encoding="utf-8").write(s)
print("ok. Recompila: ninja -C build")
