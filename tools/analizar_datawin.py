# Diferencias de formato y bytecode de un data.win de GameMaker 2.3+: analizar_datawin.py data.win
import struct, sys
from collections import Counter
d = open(sys.argv[1], 'rb').read()
u = lambda o: struct.unpack_from('<I', d, o)[0]
i = lambda o: struct.unpack_from('<i', d, o)[0]
f = lambda o: struct.unpack_from('<f', d, o)[0]
c = {}; p = 8
while p < len(d): c[d[p:p+4].decode()] = (p + 8, u(p + 4)); p += 8 + u(p + 4)
st = lambda a: d[a:a + u(a - 4)].decode('utf8', 'replace') if 4 < a < len(d) else '?%x' % a
pl = lambda o: [u(o + 4 + 4 * k) for k in range(u(o))]
g = c['GEN8'][0]
print('GEN8', c['GEN8'], 'orden de salas:', [u(g + 128)], [u(g + 132 + 4 * k) for k in range(min(40, u(g + 128)))], 'cola', d[g + c['GEN8'][1] - 72:g + c['GEN8'][1]].hex())
print('fps', [f(g + c['GEN8'][1] - k) for k in range(4, 48, 4)])
print('TXTR')
for t in pl(c['TXTR'][0]):
    r = [u(t + 4 * k) for k in range(8)]; print(' ', r, d[r[6]:r[6] + 16] if r[6] < len(d) else '', [d[x:x + 12] for x in r if c['TXTR'][0] < x < len(d)])
print('SPRT')
vs = Counter(); ej = {}
for s in pl(c['SPRT'][0]):
    k = (i(s + 56), u(s + 60), u(s + 64), u(s + 72)); vs[k] += 1; ej.setdefault(k, s)
for k, n in vs.items():
    s = ej[k]; print(' ', k, n, st(u(s)), [u(s + 4 * q) for q in range(1, 28)], 'vel', f(s + 68))
print('FONT')
for x in pl(c['FONT'][0]): print('  ', st(u(x)), st(u(x + 4)), [u(x + 4 * q) for q in range(2, 16)])
g0 = pl(c['FONT'][0])[0]
print('BGND', [[u(x + 4 * q) for q in range(16)] for x in pl(c['BGND'][0])])
print('PATH', [st(u(x)) for x in pl(c['PATH'][0])])
print('SCPT', [(st(u(x)), hex(u(x + 4))) for x in pl(c['SCPT'][0])[:6]], [(st(u(x)), hex(u(x + 4))) for x in pl(c['SCPT'][0])[-4:]])
print('ROOM')
for r in pl(c['ROOM'][0]):
    print('  ', st(u(r)), [i(r + 4 * q) for q in range(2, 26)], 'fisica', f(r + 72))
    for l in pl(u(r + 88)): print('      capa', st(u(l)), [i(l + 4 * q) for q in range(1, 9)], [i(l + 36 + 4 * q) for q in range(8)])
x = pl(c['OBJT'][0]); print('OBJT', [(st(u(o)), [i(o + 4 * q) for q in range(1, 22)]) for o in x[:4]])
op = Counter(); br = Counter(); inst = Counter(); rt = Counter(); hijos = 0; ejb = {}
for e in pl(c['CODE'][0]):
    L = u(e + 4); a = e + 12 + i(e + 12); off = u(e + 16)
    if off: hijos += 1; continue
    end = a + L
    while a < end:
        w = u(a); o = w >> 24; t1 = (w >> 16) & 15; t2 = (w >> 20) & 15; n = 4
        if o in (0xC0, 0xC1, 0xC2, 0xC3, 0x84):
            n = {0: 12, 3: 12, 15: 4}.get(t1, 8)
            if t1 == 5: inst[('push', struct.unpack('<h', struct.pack('<H', w & 0xffff))[0])] += 1; rt[(u(a + 4) >> 24) & 0xF8] += 1
        elif o == 0x45:
            if t1 != 15: n = 8; inst[('pop', struct.unpack('<h', struct.pack('<H', w & 0xffff))[0])] += 1; rt[('pop', (u(a + 4) >> 24) & 0xF8)] += 1
            else: br['popswap'] += 1
        elif o == 0xD9: n = 8
        elif o == 0xFF:
            s = struct.unpack('<h', struct.pack('<H', w & 0xffff))[0]; br[(s, t1)] += 1; ejb.setdefault(s, st(u(e)))
            if t1 == 2: n = 8
        if o == 0x86 and (w >> 8) & 0x7f: br['dupswap'] += 1
        op[hex(o)] += 1; a += n
print('hijos', hijos); print(op); print('break', br, ejb); print('inst', {k: v for k, v in inst.items() if k[1] < 0}, 'objetos', sum(v for k, v in inst.items() if k[1] >= 0)); print('reftype', rt)
