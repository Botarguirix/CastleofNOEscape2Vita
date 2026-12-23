# Capas de cada sala (formato 2022.8): capas.py data.win
import struct,sys
b=open(sys.argv[1],'rb').read();u=lambda o:struct.unpack_from('<I',b,o)[0];i=lambda o:struct.unpack_from('<i',b,o)[0];f=lambda o:round(struct.unpack_from('<f',b,o)[0],3)
st=lambda p:b[p:b.index(b'\0',p)].decode()
def ch(n):
    o=8
    while o<len(b):
        if b[o:o+4]==n: return o+8
        o+=8+u(o+4)
sp=ch(b'SPRT');S=[st(u(u(sp+4+4*k))) for k in range(u(sp))]
ob=ch(b'OBJT');O=[(st(u(p)),i(p+4),u(p+8),u(p+16),i(p+20),u(p+24),i(p+28),i(p+32)) for p in (u(ob+4+4*k) for k in range(u(ob)))]
r=ch(b'ROOM')
for k in range(u(r)):
    p=u(r+4+4*k);print(k,st(u(p)),u(p+8),'x',u(p+12),'vel',u(p+16),'pers',u(p+20),'color %x'%u(p+24),'codigo',i(p+32),'flags',u(p+36))
    vs=u(p+44)
    for q in range(u(vs)):
        v=u(vs+4+4*q)
        if u(v): print('   vista',q,[i(v+4*z) for z in range(1,14)])
    ly=u(p+88)
    for q in range(u(ly)):
        l=u(ly+4+4*q);t=u(l+8);d=l+48;s='   capa '+st(u(l))+' tipo %d prof %d x %g y %g h %g v %g vis %d'%(t,i(l+12),f(l+16),f(l+20),f(l+24),f(l+28),u(l+32))
        if t==1: s+=' | vis %d prim %d spr %s ht %d vt %d est %d color %x img %g vel %g'%(u(d),u(d+4),S[i(d+8)] if 0<=i(d+8)<len(S) else i(d+8),u(d+12),u(d+16),u(d+20),u(d+24),f(d+28),f(d+32))
        if t==2: s+=' | %d inst'%u(d)
        print(s)
print('solidos:',[o[0] for o in O if o[3]]);print('persistentes:',[o[0] for o in O if o[5]])
