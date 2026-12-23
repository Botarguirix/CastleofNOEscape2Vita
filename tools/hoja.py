# Junta capturas en una hoja: hoja.py salida.png columnas img...
import sys;from PIL import Image
fs=sys.argv[3:];n=int(sys.argv[2]);im=[Image.open(f).convert('RGB').resize((640,363)) for f in fs]
o=Image.new('RGB',(640*n,363*((len(im)+n-1)//n)))
for k,i in enumerate(im): o.paste(i,(640*(k%n),363*(k//n)))
o.save(sys.argv[1])
