# Escribe los guiones de zonas (tienda, jefes, final, recorrido) en tests/zonas: NOMBRE_mando.txt y NOMBRE_pruebas.txt
import os
D = os.path.join(os.path.dirname(__file__), '..', 'tests', 'zonas'); os.makedirs(D, exist_ok=True)
INI = [(100, 4, 0), (400, 4, 0), (500, 4, 0), (540, 4, 0), (700, 4, 0)]
def pon(n, mando, pruebas):
    open(f'{D}/{n}_mando.txt', 'w', newline='\n').write(''.join(f'{f} {d} b {k}\n' for f, d, k in sorted(INI + mando)))
    open(f'{D}/{n}_pruebas.txt', 'w', newline='\n').write(''.join(f'{f} {q}\n' for f, q in sorted([(1400, 'info 120'), (1400, 'vida 1')] + pruebas, key=lambda p: p[0])))
ataca = lambda a, b, p=24: [(f, 4, 0) for f in range(a, b, p)]
# tienda: tres tenderos, comprar con los dos botones, y luego trilero, yunque y tragaperras
m, p = [], [(1450, 'pon o_game money 900'), (1450, 'vida 0')]
for k in range(3):
    t = 1500 + k * 400
    p += [(t, f'ir tienda {k}'), (t + 40, 'pon o_enemy hp 0'), (t + 60, 'junto o_shopkeeper 0 0'), (t + 75, 'pon o_enemy hp 0'), (t + 90, 'pon o_hero hp 4'), (t + 90, 'pon o_hero mp 0')]
    m += [(t + 80, 4, 2), (t + 80, 4, 3), (t + 150, 4, 0), (t + 200, 4, 1), (t + 260, 60, 13)]
p += [(2660, 'ir tienda 0'), (2680, 'vida 1'), (2700, 'pon o_enemy hp 0'), (2700, 'crea o_slot_machine 88 72'), (2720, 'junto o_slot_machine 0 24'), (2720, 'pon o_game money 900')]
m += [(k, 3, b) for k in range(2725, 2790, 8) for b in (2, 3)] + [(2725, 60, 12), (2900, 4, 0), (2950, 4, 0), (3000, 4, 0), (3050, 4, 0)]
pon('tienda', m, p)
# jefes 1: la entrada normal (emblema) y luego los otros dos, con ataques y muerte
p = [(1450, 'ir jefe1'), (1560, 'junto o_boss1 0 16')]; m = ataca(1900, 5200)
for k in range(1820, 5200, 90): p += [(k, 'junto o_boss_super 0 20')]
p += [(2700, 'pon o_boss_super hp 1'), (3280, 'ir jefe1'), (3300, 'crea o_boss1champ 88 60'), (3900, 'pon o_boss_super hp 0'), (3980, 'ir jefe1'), (4000, 'crea o_boss1wolf 88 60'), (4500, 'pon o_boss_super hp 0'), (4580, 'ir jefe1'), (4600, 'crea o_boss1shaman 88 60'), (5100, 'pon o_boss_super hp 0')]
pon('jefe1', m, p)
# jefe final: portal con las cinco reliquias y la espada, sus dos fases, final y creditos
p = [(1450, 'ir jefe2'), (1480, 'junto o_fb_portal 0 8')] + [(1470, f'pon o_game {v}[{i}] {x}') for i in range(5) for v, x in (('artefact', 1), ('blade', 3))]
m = [(1520, 4, 2), (1520, 4, 3)] + ataca(1700, 6000)
for k in range(1700, 3000, 90): p += [(k, 'junto o_fb_phase1 8 34')]
p += [(2800, 'pon o_fb_phase1 hp 1'), (3000, 'pon o_fb_phase1 hp 0')]
m += [(k, 40, 15) for k in range(3100, 3900, 60)]
p += [(k, 'lleva 150 88') for k in range(3110, 3700, 60)]
for k in range(4600, 6000, 90): p += [(k, 'junto o_fb_phase2 8 34')]
p += [(5200, 'pon o_fb_phase2 hp 49'), (6000, 'pon o_fb_phase2 hp 0')]
pon('final', m, p)
pon('recorre', ataca(1500, 9999, 60), [(1450, 'recorre 24')])
# armadura: recogerla, mejorarla en el yunque y venderla (los dos ultimos golpes, en la tienda de tipo 2); luego el trilero
p = [(1450, 'ir tienda 0'), (1460, 'pon o_enemy hp 0'), (1465, 'pon o_enemy hp 0'), (1470, 'lleva 120 120'), (1480, 'crea o_armor 120 124'), (1481, 'pon o_armor armor 3'), (1481, 'pon o_armor max_armor 3'), (1481, 'pon o_armor max_armor_real 3'),
     (1520, 'pon o_game gems 9'), (1530, 'crea o_anvil 120 60'), (1540, 'lleva 120 80')]
m = [(1545, 40, 12)] + [(k, 3, 2) for k in range(1550, 1580, 8)] + [(1620, 4, 0)] + [(t, 4, b) for t, b in ((1650, 0), (1680, 13), (1710, 0), (1740, 13), (1770, 0), (1800, 1), (1830, 13), (1860, 13), (1890, 0))]
p += [(1950, 'ir tienda 1'), (1960, 'pon o_enemy hp 0'), (1965, 'pon o_enemy hp 0'), (1970, 'junto o_shopkeeper 0 0')]
m += [(1985, 4, 2), (2060, 4, 0)]
p += [(2200, 'ir tienda 0'), (2210, 'pon o_enemy hp 0'), (2215, 'pon o_enemy hp 0'), (2220, 'pon o_game money 900'), (2225, 'crea o_shopkeeper 88 100'), (2225, 'pon o_shopkeeper shoptype 5'), (2230, 'lleva 88 100')]
m += [(2240, 4, 2), (2270, 4, 0)] + [(k, 3, 2) for k in range(2800, 2830, 8)]
p += [(2795, 'junto o_shopkeeper_thimble 0 0')]
pon('armadura', m, p)
# ritual completo: espada, cinco gemas, los dos amuletos, heroe 3, semilla 100 y armadura 3
b = '00000' + '11111' + '11111' + '1' + '1' + '011' + ''.join(str(100 >> k & 1) for k in range(10)) + '100' + '000'
b += format(b.count('1') % 8, '03b'); clave = [int(b[k:k + 3], 2) for k in range(0, 39, 3)]
bt = [12, 13, 14, 15, 0, 1, 2, 8]
INI[3:] = [(560, 4, 13), (700, 4, 0)]; print('ritual', clave)
pon('ritual', [(850 + 30 * k, 4, bt[s]) for k, s in enumerate(clave)], [(1300, 'info 60')])
