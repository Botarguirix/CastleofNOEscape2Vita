# Resumen de un registro de la Vita: medir.py log.txt
import re,sys
t=open(sys.argv[1],encoding='utf8',errors='replace').read()
v=[tuple(map(int,m)) for m in re.findall(r'heap usado (\d+) KB \(reservado (\d+) KB\).*?VRAM (\d+) KB, RAM (\d+) KB, phycont (\d+)',t)]
if v: print('heap max KB',max(x[0] for x in v),'reservado',max(x[1] for x in v),'| libre minimo VRAM',min(x[2] for x in v),'RAM',min(x[3] for x in v),'phycont',min(x[4] for x in v))
f=[(a,*map(int,(b,c,d,e,g,h,i))) for a,b,c,d,e,g,h,i in re.findall(r'\[ritmo\] (\w+): (\d+) frames.*?ms (\d+) \| 17,5-20 (\d+) \| 20-25 (\d+) \| 25-34 (\d+) \| 34-70 (\d+) \| >70 (\d+)',t)]
for s in dict.fromkeys(x[0] for x in f):
    q=[x for x in f if x[0]==s]; print(s,'frames',sum(x[1] for x in q),'a tiempo',sum(x[2] for x in q),'>17,5:',sum(sum(x[3:]) for x in q),'>70:',sum(x[7] for x in q))
print('cortes de sonido',max([int(x) for x in re.findall(r'cortes (\d+)',t)] or [0])); print(*re.findall(r'\[sistema\] CPU[^|]*',t)[:1]); 
for l in t.splitlines():
    if re.search(r'frame lento|\[sala\]|aviso|\[error|\[tiron\]',l): print(l[:210])
