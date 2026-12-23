import subprocess, sys, os
from PIL import Image
for i in range(8):
    subprocess.run([os.path.abspath('build/qoi_volcar.exe'), 'work/original/data.win', str(i), 'build/t.rgba'], check=True)
    a = Image.open(f'work/utmt/EmbeddedTextures/Texture {i}.png').convert('RGBA'); b = Image.frombytes('RGBA', a.size, open('build/t.rgba', 'rb').read())
    x, y = a.tobytes(), b.tobytes(); print(i, a.size, 'igual' if x == y else 'DISTINTO', 'colores', len(a.getcolors(1 << 24)))
