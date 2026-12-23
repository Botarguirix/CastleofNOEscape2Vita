# Desensamblador minimo (GameMaker 2.3+): desens.py data.win patron_de_nombre | --menos9 | --glob
import struct, sys, re
from collections import Counter
d = open(sys.argv[1], 'rb').read()
u = lambda o: struct.unpack_from('<I', d, o)[0]
i = lambda o: struct.unpack_from('<i', d, o)[0]
c = {}; p = 8
while p < len(d): c[d[p:p+4].decode()] = (p + 8, u(p + 4)); p += 8 + u(p + 4)
st = lambda a: d[a:a + u(a - 4)].decode('utf8', 'replace') if 4 < a < len(d) else '?%x' % a
pl = lambda o: [u(o + 4 + 4 * k) for k in range(u(o))]
S = [st(x + 4) for x in pl(c['STRG'][0])]
ref = {}
o, l = c['VARI']
for k in range((l - 12) // 20):
    a = o + 12 + 20 * k; n = u(a + 12); q = i(a + 16)
    for _ in range(n if q >= 0 else 0): ref[q] = st(u(a)); q += u(q + 4) & 0x7FFFFFF
o, l = c['FUNC']
for k in range(u(o)):
    a = o + 4 + 12 * k; n = u(a + 4); q = i(a + 8); q -= 4 if q > 0 else 0   # 2.3+: apunta al operando
    for _ in range(n if q >= 0 else 0): ref[q] = 'fn:' + st(u(a)); q += u(q + 4) & 0x7FFFFFF
N = {7: 'conv', 8: 'mul', 9: 'div', 10: 'rem', 11: 'mod', 12: 'add', 13: 'sub', 14: 'and', 15: 'or', 16: 'xor', 17: 'neg', 18: 'not', 19: 'shl', 20: 'shr', 21: 'cmp', 0x45: 'pop', 0x84: 'pushi', 0x86: 'dup', 0x99: 'callv', 0x9c: 'ret', 0x9d: 'exit', 0x9e: 'popz', 0xb6: 'b', 0xb7: 'bt', 0xb8: 'bf', 0xba: 'pushenv', 0xbb: 'popenv', 0xc0: 'push', 0xc1: 'pushloc', 0xc2: 'pushglb', 0xc3: 'pushbltn', 0xd9: 'call', 0xff: 'break'}
T = 'dfilbvs.?......e'
def dis(e):
    L = u(e + 4); a = a0 = e + 12 + i(e + 12); end = a + L; r = []
    while a < end:
        w = u(a); op = w >> 24; t1 = (w >> 16) & 15; t2 = (w >> 20) & 15; lo = struct.unpack('<h', struct.pack('<H', w & 0xffff))[0]; n = 4; x = ''
        if op in (0xC0, 0xC1, 0xC2, 0xC3, 0x84):
            n = {0: 12, 3: 12, 15: 4}.get(t1, 8)
            x = {0: lambda: struct.unpack_from('<d', d, a + 4)[0], 3: lambda: struct.unpack_from('<q', d, a + 4)[0], 15: lambda: lo, 5: lambda: f'{lo}.{ref.get(a)} [{(u(a+4)>>24)&0xf8}]', 6: lambda: repr(S[u(a + 4)])[:60]}.get(t1, lambda: ref.get(a, i(a + 4)))()
        elif op == 0x45: n = 8; x = f'{lo}.{ref.get(a)} [{(u(a+4)>>24)&0xf8}]'
        elif op == 0xd9: n = 8; x = f'{ref.get(a)}/{w & 0xffff}'
        elif op == 0xff: x = lo; n = 8 if t1 == 2 else 4
        elif op == 0x86: x = f'{w & 0xff},{(w >> 8) & 0xff}'
        elif op == 21: x = ' < <= == != >= >'.split(' ')[(w >> 8) & 7]
        elif op in (0xb6, 0xb7, 0xb8, 0xba, 0xbb):
            v = w & 0x7FFFFF; v -= 0x800000 if v & 0x400000 else 0; x = 'drop' if (w & 0xFFFFFF) == 0xF00000 else (a + 4 * v - a0) // 4
        r.append(((a - a0) // 4, N.get(op, hex(op)), T[t1] + T[t2], x)); a += n
    return r
E = [(st(u(e)), e) for e in pl(c['CODE'][0]) if u(e + 16) == 0]
if sys.argv[2] == '--menos9':
    k = Counter(); ej = {}
    for n, e in E:
        r = dis(e)
        for q, z in enumerate(r):
            if z[1] == 'pushi' and z[3] == -9:
                s = []
                for w in r[q + 1:q + 4]: s.append(w[1] + '.' + w[2] + ((':' + str(w[3]).split('[')[-1]) if '[' in str(w[3]) else ':' + str(w[3]) if w[1] in ('dup', 'break') else ''))
                s = ' | '.join(s[:1] if s[0].startswith(('pushenv', 'pop', 'conv')) or ':128]' in s[0] else s); k[s] += 1; ej.setdefault(s, (n, z[0]))
    for s, v in k.most_common(): print(v, s, ej[s])
elif sys.argv[2] == '--glob':
    g = [u(c['GLOB'][0] + 4 + 4 * k) for k in range(u(c['GLOB'][0]))]; cs = pl(c['CODE'][0]); padres = {u(e + 4 - 4 + 12) for e in cs}
    for k in g:
        r = dis(cs[k]); t = [z for z in r if z[1] == 'call']
        if not any(z[1] == 'call' and str(z[3]).startswith('fn:method') for z in r): print(st(u(cs[k])), len(r), t[:5])
        elif r[-1][0] - max(z[0] for z in r if z[1] == 'call' and str(z[3]).startswith('fn:method')) > 9: print('mas codigo:', st(u(cs[k])))
else:
    for n, e in E:
        if re.search(sys.argv[2], n):
            print('==', n)
            for z in dis(e): print('  %5d %-8s %s %s' % z)
