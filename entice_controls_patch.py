#!/usr/bin/env python3
# Entice: los controles (zoom, siguiente, etc.) se ocultan antes al estar inactivos.
# entice_config.c: config->duration_controls = 10;  ->  --seconds (defecto 3)
# OJO: es el valor por defecto. Si Entice ya guardo tu configuracion, se usa el guardado:
# cambialo tambien en Ajustes (el spinner de duracion de controles) o borra la config de Entice.
# Recompilar el binario. Uso desde la raiz de Entice:  python3 entice_controls_patch.py [--seconds 3] | --undo
import os, shutil, sys
F = "src/bin/entice_config.c"
BAK = F + ".bak-enticectl"
MARK = "// ENTICE-CTL"
a = sys.argv[1:]
if "--undo" in a:
    if not os.path.exists(BAK): print("no hay backup"); sys.exit(1)
    shutil.copy(BAK, F); os.remove(BAK); print("revertido"); sys.exit(0)
sec = int(a[a.index("--seconds") + 1]) if "--seconds" in a else 3
if sec < 1: sys.exit("--seconds debe ser >= 1")
if not os.path.exists(F): print("falta " + F + " (ejecuta desde la raiz de Entice)"); sys.exit(1)
s = open(F, encoding="utf-8").read()
if MARK in s: print("ya parchado"); sys.exit(0)
T = "config->duration_controls = 10;"
if s.count(T) != 1: print("ancla: %d veces (esperaba 1)" % s.count(T)); sys.exit(1)
shutil.copy(F, BAK)
s = s.replace(T, "config->duration_controls = %d; %s (antes 10)" % (sec, MARK))
open(F, "w", encoding="utf-8").write(s)
print("ok: %d s por defecto. Recompila: ninja -C build" % sec)
