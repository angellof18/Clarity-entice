#!/usr/bin/env python3
"""Entice (tema): contorno redondeado de 1 px alrededor del panel de miniaturas y desvanecido rapido de los controles.
- Anade la parte "entice.winlist.ring" (9-patch entice_ring.png, esquinas de 12 px) que sigue la geometria del panel
  (se desliza con el). Su color es la clase /fg/normal/frame/separator (la pone entice_colors2_patch.py desde el tema de Elementary).
- El desvanecido de los controles ("fader", state,controls,hide) pasa de 1.5 s a --fade (defecto 0.4 s).
Requiere entice_theme_patch.py ya aplicado. Crea entice_ring.png junto a bg.png (en la carpeta de imagenes del tema).
Version 2 (corrige la ruta de la imagen). Si aplicaste entice_ring_patch.py: primero  python3 entice_ring_patch.py --undo
Uso desde la raiz de Entice:  python3 entice_ring2_patch.py [--fade 0.4] | --undo
"""
import base64, os, shutil, sys
F = "data/themes/default.edc"
BAK = F + ".bak-enticering2"
MARK = "// ENTICE-RNG2"
OLD = "ENTICE-RING"

def img_dir():
    # carpeta donde esta bg.png (la que usa edje_cc -id); si no se encuentra, data/themes/images
    for root, _d, files in os.walk("data/themes"):
        if "bg.png" in files: return root
    return "data/themes/images"
PNG = os.path.join(img_dir(), "entice_ring.png")
RING = "iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAAAIGNIUk0AAHomAACAhAAA+gAAAIDoAAB1MAAA6mAAADqYAAAXcJy6UTwAAAAGYktHRAD/AP8A/6C9p5MAAAAHdElNRQfqDB4CHADrztbaAAAB9UlEQVRIx+WWPU9UQRiFnxnWTiyWDYW0hgo/CKGFwoJE/4QVa2VNiSWBSi0s+QsUFhSaQE+hQiW/ABYTEhuTxUNzZp0d9i6RvYsFbzK5H/Pe88zMnY8TACSRxQTwBxDwFGgDy0DLdYH+EHABnAF7wEfgq/Oi6wAIIRAKWAPoAo+A98Bj4DPwCTgEfuYCWQObwBzwEngOfAfeAD8yTTdPSqXh66qk35K2JE36Xdmw/i5mOf5m0xqrhTYl7K2kc0nP/BxdN+H7UFGicxq+xxrn1uwxcthrSaeSHvr5XtbqXqnoXV6Cv8Vap5LaCZqSZiV1JC1msErINUNLobFo7dl8SHckbYwCuwa6YQZIWpB0LKlZ/Px/hg2AJq2mGQtB0gfgPvAqn8IhhBsD6V/bSXMb+BWBJWA35dUBKzQSeRdYisC0F3VeWWckzUNgOrrLnVsAdoBG9J7X23rqGM4KrS4Q4hh6NDTuBlCeOHD1bBwpBhx9iv6ZLb+sb8b8jaTZAroROPHhOW7gHHASgX1gJa+sY1gzjQRcAfZvffOOwAFwBKw5f6QJNGCiYO0j4OC/HMDJYrRtB2ZqtBgzVRYjQddtfOZrMFHz1lovTdQwm/jghjZxq8omDjPC74AnwJfMCJ9VGOEpr7MXNsLfbISPSyM8aN2N1epfAvleMzW35k7xAAAAAElFTkSuQmCC"
a = sys.argv[1:]
if "--undo" in a:
    if os.path.exists(BAK): shutil.copy(BAK, F); os.remove(BAK); print("revertido " + F)
    if os.path.exists(PNG): os.remove(PNG); print("borrado " + PNG)
    sys.exit(0)
fade = float(a[a.index("--fade") + 1]) if "--fade" in a else 0.4
if not os.path.exists(F): print("falta " + F); sys.exit(1)
s = open(F, encoding="utf-8").read()
if MARK in s: print("ya parchado"); sys.exit(0)
if OLD in s: print("primero: python3 entice_ring_patch.py --undo"); sys.exit(1)
if "ENTICE-THEME" not in s: print("aplica primero entice_theme_patch.py"); sys.exit(1)

def end(t, k):
    i = t.index("{", k); d = 0
    while True:
        if t[i] == "{": d += 1
        elif t[i] == "}":
            d -= 1
            if d == 0: return i + 1
        i += 1

def block(t, marker, back=True):
    if t.count(marker) != 1: sys.exit("ancla %r: %d veces (esperaba 1)" % (marker, t.count(marker)))
    k = t.index(marker)
    if marker.startswith(("part", "program")): st = k
    else:
        st = t.rfind("{", 0, k); st = t.rfind("part", 0, st)
    return st, end(t, st)

# 1) anillo despues de la parte winlist
a1, b1 = block(s, 'name: "entice.winlist";')
RINGPART = '''
      part { name: "entice.winlist.ring"; mouse_events: 0; ''' + MARK + '''
        description { state: "default" 0.0;
          rel.to: "entice.winlist";
          image.normal: "entice_ring.png";
          image.border: 12 12 12 12;
          image.middle: NONE;
          fill.smooth: 1;
          color_class: "/fg/normal/frame/separator";
        }
      }'''
s = s[:b1] + RINGPART + s[b1:]

# 2) declarar la imagen
IMG = 'images.image: "bg.png" COMP;'
if s.count(IMG) != 1: sys.exit("ancla images.image bg.png: %d veces" % s.count(IMG))
s = s.replace(IMG, IMG + '\n    images.image: "entice_ring.png" COMP;')

# 3) fader rapido
a2, b2 = block(s, 'program { signal: "state,controls,hide"; source: "entice";')
p = s[a2:b2]
old = "transition: DECELERATE 1.5;"
if p.count(old) != 1: sys.exit("fader: transicion no coincide")
s = s[:a2] + p.replace(old, "transition: DECELERATE %.2f;" % fade) + s[b2:]

shutil.copy(F, BAK)
open(F, "w", encoding="utf-8").write(s)
open(PNG, "wb").write(base64.b64decode(RING))
print("ok: contorno del panel + fundido de controles %.2f s. Recompila el tema." % fade)
