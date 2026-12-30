#!/usr/bin/env python3
# Entice (C): limita el tiempo de inactividad de los controles aunque la configuracion guardada diga mas.
# entice_controls.c: ecore_timer_add(entice->config->duration_controls, ...) -> usa min(duracion, --max) (defecto 3 s).
# Si en Ajustes pones un valor menor, se respeta. Compatible con entice_controls_patch.py. Recompilar el binario.
# Uso desde la raiz de Entice:  python3 entice_controls2_patch.py [--max 3] | --undo
import os, shutil, sys
F = "src/bin/entice_controls.c"
BAK = F + ".bak-enticectl2"
MARK = "// ENTICE-CTL2"
a = sys.argv[1:]
if "--undo" in a:
    if not os.path.exists(BAK): print("no hay backup"); sys.exit(1)
    shutil.copy(BAK, F); os.remove(BAK); print("revertido"); sys.exit(0)
mx = int(a[a.index("--max") + 1]) if "--max" in a else 3
if mx < 1: sys.exit("--max debe ser >= 1")
if not os.path.exists(F): print("falta " + F); sys.exit(1)
s = open(F, encoding="utf-8").read()
if MARK in s: print("ya parchado"); sys.exit(0)
T = "ecore_timer_add(entice->config->duration_controls,"
if s.count(T) != 1: print("ancla: %d veces (esperaba 1)" % s.count(T)); sys.exit(1)
new = "ecore_timer_add(((entice->config->duration_controls > %d) ? %d : entice->config->duration_controls)," % (mx, mx)
s = s.replace(T, new)
i = s.index(new); ls = s.rfind("\n", 0, i) + 1
s = s[:ls] + "    " + MARK + ": maximo %d s\n" % mx + s[ls:]
shutil.copy(F, BAK)
open(F, "w", encoding="utf-8").write(s)
print("ok: maximo %d s. Recompila: ninja -C build" % mx)
