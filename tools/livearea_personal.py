"""LiveArea de la version personal: de motor/vita/sce_sys_personal/origen (icono, fondo 960x544 y logo con transparencia) a sce_sys_personal. No se sube ni va en el VPK publico. Uso: livearea_personal.py   (desde la carpeta del proyecto)"""
from PIL import Image
d = 'motor/vita/sce_sys_personal/'
ico, fon, logo = (Image.open(d + 'origen/%s.png' % f).convert('RGBA') for f in ('icono', 'fondo', 'logo'))
def guarda(i, n):   # la Vita pide PNG de 8 bits con paleta completa
    q = i.convert('RGB').quantize(256, method=Image.Quantize.MEDIANCUT, kmeans=3, dither=Image.Dither.FLOYDSTEINBERG)
    q.putpalette((q.getpalette() + [0] * 768)[:768]); q.save(d + n, optimize=True, bits=8); print(n, q.size)
def con_logo(base, ancho, x, y):
    b = base.copy(); l = logo.crop(logo.getbbox()); l = l.resize((ancho, round(l.height * ancho / l.width)), Image.LANCZOS); b.alpha_composite(l, (x, y)); return b
guarda(ico.resize((128, 128), Image.LANCZOS), 'icon0.png')
guarda(con_logo(fon, 500, 40, 40), 'pic0.png')
bg = fon.resize((883, 500), Image.LANCZOS).crop((0, 0, 840, 500))
guarda(con_logo(bg, 370, 450, 330), 'livearea/contents/bg.png')   # abajo a la derecha: la puerta tapa el centro y los botones la franja de arriba
guarda(fon.crop((10, 286, 450, 534)).resize((280, 158), Image.LANCZOS), 'livearea/contents/startup.png')
