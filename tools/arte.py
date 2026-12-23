"""Arte propio de la LiveArea (dibujado por este codigo, sin nada del juego): castillo, rayo y luna en pixel art. Uso: arte.py y luego livearea.py"""
import random
from PIL import Image, ImageDraw
W, H = 240, 136
AMA, AZU = (240, 200, 70), (150, 215, 255)
L = {'C':'0111 1000 1000 1000 0111','A':'0110 1001 1111 1001 1001','S':'0111 1000 0110 0001 1110','T':'11111 00100 00100 00100 00100','L':'1000 1000 1000 1000 1111','E':'1111 1000 1110 1000 1111','O':'0110 1001 1001 1001 0110','F':'1111 1000 1110 1000 1000','N':'10001 11001 10101 10011 10001','P':'1110 1001 1110 1000 1000','2':'1110 0001 0110 1000 1111'}
def texto(d, x, y, t, c, k=1):
    for ch in t:
        if ch == ' ': x += 3 * k; continue
        f = L[ch].split()
        for j, r in enumerate(f):
            for i, b in enumerate(r):
                if b == '1': d.rectangle((x + i * k, y + j * k, x + i * k + k - 1, y + j * k + k - 1), fill=c)
        x += (len(f[0]) + 1) * k
    return x
def ancho(t, k): return sum(3 * k if c == ' ' else (len(L[c].split()[0]) + 1) * k for c in t) - k
def escena(titulo):
    random.seed(7); im = Image.new('RGB', (W, H)); d = ImageDraw.Draw(im); B = [(0, 2), (3, 1)]
    cielo = [(10, 8, 20), (18, 13, 34), (28, 19, 50), (44, 27, 64), (66, 36, 70)]
    for y in range(H):
        for x in range(W):
            v = y / 100 * 4 + (B[y & 1][x & 1] - 1.5) / 4; im.putpixel((x, y), cielo[max(0, min(4, int(v)))])
    for _ in range(70): im.putpixel((random.randrange(W), random.randrange(60)), random.choice([(120, 110, 150), (200, 200, 220)]))
    d.ellipse((168, 14, 200, 46), fill=(214, 206, 180)); d.ellipse((174, 20, 180, 26), fill=(188, 178, 152)); d.ellipse((186, 30, 194, 38), fill=(188, 178, 152))
    for x0, y0, n in ((150, 34, 60), (196, 24, 44), (20, 44, 70)):   # nubes
        for k in range(n): d.ellipse((x0 + k - 3, y0 + random.randrange(-2, 3), x0 + k + 3, y0 + 5), fill=(30, 22, 48))
    for x in range(W): d.line((x, 104 - int(9 * abs(((x + 40) % 90) / 45 - 1)), x, H), fill=(22, 15, 36))   # montes
    N, C, O = (12, 9, 18), (26, 20, 34), (255, 170, 60)
    def torre(x, y, w, tejado):
        d.rectangle((x, y, x + w, H), fill=N); d.line((x, y, x, H), fill=C)
        if tejado: d.polygon([(x - 2, y), (x + w + 2, y), (x + w // 2, y - tejado)], fill=N)
        else:
            for i in range(x, x + w, 4): d.rectangle((i, y - 3, i + 1, y), fill=N)
    torre(130, 72, 78, 0); torre(136, 56, 12, 16); torre(162, 40, 16, 26); torre(190, 52, 12, 18); torre(118, 84, 14, 0); torre(206, 80, 14, 12)
    for x, y in ((141, 64), (169, 52), (169, 66), (195, 62), (152, 84), (184, 86), (124, 94), (212, 92)): d.rectangle((x, y, x + 1, y + 3), fill=O); d.point((x, y), fill=(255, 225, 140))
    d.pieslice((160, 96, 178, 122), 180, 360, fill=(60, 26, 20)); d.rectangle((160, 109, 178, 124), fill=(60, 26, 20))
    for x in range(161, 179, 4): d.line((x, 98 if 163 < x < 176 else 104, x, 124), fill=N)
    for x in range(W): d.line((x, 120 + int(3 * abs((x % 50) / 25 - 1)), x, H), fill=(8, 6, 12))
    p = [(148, 0)]   # rayo a la torre mas alta
    while p[-1][1] < 14: p.append((p[-1][0] + random.choice([2, 5, -1, 6]), p[-1][1] + 3))
    p.append((170, 14)); d.line(p, fill=(60, 110, 220), width=3); d.line(p, fill=AZU)
    d.line((p[2], (p[2][0] - 8, 14), (p[2][0] - 6, 22)), fill=AZU)
    d.ellipse((38, 92, 74, 104), outline=(170, 50, 30)); d.line([(56, 90), (44, 103), (73, 95), (39, 95), (68, 103), (56, 90)], fill=(220, 80, 40))   # estrella del suelo
    if titulo:
        for y, t, c, k in ((18, 'CASTLE', (225, 225, 232), 3), (38, 'OF', (150, 150, 165), 2), (38, 'NO', (225, 50, 40), 2), (54, 'ESCAPE', (225, 225, 232), 3), (74, '2', AMA, 3)):
            x = {'CASTLE': 14, 'OF': 14, 'NO': 40, 'ESCAPE': 14, '2': 14}[t]; texto(d, x + 1, y + 1, t, (5, 4, 10), k); texto(d, x, y, t, c, k)
    return im
e = escena(True); f = escena(False)
e.resize((960, 544), 0).save('motor/vita/arte/carga.png'); f.resize((960, 544), 0).save('motor/vita/arte/fondo.png')
i = f.crop((128, 6, 208, 86)).resize((64, 64), 1).convert('RGB'); d = ImageDraw.Draw(i)
i = f.crop((139, 0, 203, 64)); d = ImageDraw.Draw(i); d.rectangle((0, 0, 63, 63), outline=(170, 50, 30)); d.rectangle((2, 45, 17, 61), fill=(12, 9, 18)); texto(d, 4, 47, '2', AMA, 3)
i.resize((128, 128), 0).save('motor/vita/arte/icono.png')
