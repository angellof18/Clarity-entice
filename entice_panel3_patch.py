#!/usr/bin/env python3
"""Entice (tema): relleno del panel de miniaturas con el MISMO radio (12 px) que el contorno, y animacion mas rapida.
- Anade la parte "entice.winlist.fill" (9-patch entice_fill.png, radio 12) detras del panel; color /bg/normal/frame.
  (entice_colors3_patch.py hace transparente el fondo propio de la lista y da color a esta clase.)
- Mostrar el panel: ACCELERATE 0.5 -> --show (defecto 0.2 s);  ocultarlo: DECELERATE 1.5 -> --hide (defecto 0.25 s).
Requiere entice_ring2_patch.py aplicado. Crea entice_fill.png junto a bg.png.
Uso desde la raiz de Entice:  python3 entice_panel3_patch.py [--show 0.2] [--hide 0.25] | --undo
"""
import base64, os, re, shutil, sys
F = "data/themes/default.edc"
BAK = F + ".bak-enticepanel3"
MARK = "// ENTICE-PNL3"
FILL = "iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAAAIGNIUk0AAHomAACAhAAA+gAAAIDoAAB1MAAA6mAAADqYAAAXcJy6UTwAAAAGYktHRAD/AP8A/6C9p5MAAAAHdElNRQfqDB4CKRRTJcARAAABeUlEQVRIx+2WsUoDQRRFz8xaBYKFX2BAwcLePv5CGkHxC1Ja+jdJmR8w9vYpRP2FgBpIMGR3r0XehmGNK5qdpPHCMDvMm3vnwZu31wFIIkAC5ICAE+ACOAeOgX3bD5EB78ALMAR6wCPgAG/7ADjnlmLB2LO5Jakvaa7fY25nWyXOZWLBIrH5StLUDueSUkmZfX+H3GLSIG5mXCE3ZbEbC84kLX4QqRJfGIeMc6URil1bQBi8CYpLy7iRlBQZHkmaBIF1oeCamAbeCugWaAKpVVZd8MbZNA2cpFPgAWjUKBRC9kRmwJkHOiaW1UC+Ds64G0DHA+1gIxYK7raTNAYOgtRjoOAeO0npmnYVC5lTqZHGRp1P4F9wJRjr/a1D5oE3W8QsnoL71QNPWxR89sD9FgWH5eYdo9t8ad4jYGCbMQqo4BwAo538gBOzeF27SW5jU4Q8XdNIdmKiyqKXNdnEaZVNLBvhQ0k9SR9/yLDSCDvqtfp3QL/K6n8Chs/56Wpxb74AAAAASUVORK5CYII="

def img_dir():
    for root, _d, files in os.walk("data/themes"):
        if "bg.png" in files: return root
    return "data/themes/images"
PNG = os.path.join(img_dir(), "entice_fill.png")

a = sys.argv[1:]
if "--undo" in a:
    if os.path.exists(BAK): shutil.copy(BAK, F); os.remove(BAK); print("revertido " + F)
    if os.path.exists(PNG): os.remove(PNG); print("borrado " + PNG)
    sys.exit(0)
def arg(n, d): return float(a[a.index(n) + 1]) if n in a else d
tshow, thide = arg("--show", 0.2), arg("--hide", 0.25)
if not os.path.exists(F): print("falta " + F); sys.exit(1)
s = open(F, encoding="utf-8").read()
if MARK in s: print("ya parchado"); sys.exit(0)
if "ENTICE-RNG2" not in s: print("aplica primero entice_ring2_patch.py"); sys.exit(1)

def end(t, k):
    i = t.index("{", k); d = 0
    while True:
        if t[i] == "{": d += 1
        elif t[i] == "}":
            d -= 1
            if d == 0: return i + 1
        i += 1

M = 'name: "entice.winlist";'
if s.count(M) != 1: sys.exit("ancla winlist: %d veces" % s.count(M))
k = s.index(M)
st = s.rfind("{", 0, k); st = s.rfind("part", 0, st)      # inicio de la parte winlist
FILLPART = '''part { name: "entice.winlist.fill"; mouse_events: 0; ''' + MARK + '''
        description { state: "default" 0.0;
          rel.to: "entice.winlist";
          image.normal: "entice_fill.png";
          image.border: 12 12 12 12;
          image.middle: SOLID;
          fill.smooth: 1;
          color_class: "/bg/normal/frame";
        }
      }
      '''
s = s[:st] + FILLPART + s[st:]

IMG = 'images.image: "entice_ring.png" COMP;'
if s.count(IMG) != 1: sys.exit("ancla images.image ring: %d veces" % s.count(IMG))
s = s.replace(IMG, IMG + '\n    images.image: "entice_fill.png" COMP;')

def tr(s, kind, old, new):
    pat = re.compile(r'(transition:\s*)' + old + r'(;\s*target:\s*"entice\.winlist";)')
    if len(pat.findall(s)) != 1: sys.exit("transicion %s: %d coincidencias (esperaba 1)" % (kind, len(pat.findall(s))))
    return pat.sub(lambda m: m.group(1) + new + m.group(2), s)
s = tr(s, "mostrar", r"ACCELERATE 0\.5", "ACCELERATE %.2f" % tshow)
s = tr(s, "ocultar", r"DECELERATE 1\.5", "DECELERATE %.2f" % thide)

shutil.copy(F, BAK)
open(F, "w", encoding="utf-8").write(s)
open(PNG, "wb").write(base64.b64decode(FILL))
print("ok: relleno radio 12, animacion %.2f s mostrar / %.2f s ocultar. Recompila el tema." % (tshow, thide))
