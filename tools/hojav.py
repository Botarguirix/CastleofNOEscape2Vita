import sys;from PIL import Image
f=sys.argv[1:];n=2;o=Image.new('RGB',(960*n,544*((len(f)+1)//2)))
for k,x in enumerate(f): o.paste(Image.open(f'build/vita_cap/{x}.jpg'),(k%n*960,k//n*544))
o.save('build/vita_cap/h.png')
