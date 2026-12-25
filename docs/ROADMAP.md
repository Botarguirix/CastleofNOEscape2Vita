# Hoja de ruta

Leyenda: ✅ visto en una Vita real · 🖥️ visto solo en PC o Vita3K · 🟡 hecho sin verificar · ⬜ sin empezar

| Fase | Estado |
|---|---|
| Analizar el juego (GameMaker 2022.8+, bytecode 17, 21 salas, 168 objetos) | 🖥️ |
| Convertir `data.win` (texturas QOI+BZip2 idénticas a la referencia) | 🖥️ |
| Arranque, idioma, logo, intro, título, selección de héroe | ✅ |
| RITUAL: símbolos, SELECT, salir con START y completar un ritual | ✅ |
| Opciones y hazañas | 🖥️ |
| Partida: salas, puertas, ataques, enemigos, muerte y reinicio | ✅ |
| Pisos 1 a 6 | ✅ las 216 salas de un castillo recorridas con una prueba automática |
| Los 17 enemigos | ✅ la prueba los creó todos; vistos varios en capturas (los 17, en PC) |
| Los seis héroes | 🖥️ en PC; ✅ al menos tres en la Vita |
| Traducción a código nativo (AOT) igual al intérprete | 🖥️ semillas 1, 3 y 6 (5000 frames) y todas las pruebas de `tests/zonas` hasta los créditos |
| Conversión en la propia consola con SHA-256 | ✅ unos 20-30 s, solo la primera vez |
| Música y efectos | 🟡 en la Vita, 0 cortes según el registro; falta que alguien los escuche |
| Pausa, guardar y CONTINUE | ✅ |
| Tienda, venta de armadura, yunque, trilero y tragaperras | ✅ vistos en la Vita |
| Los tres jefes intermedios y Nikolai (dos fases) | ✅ con vida infinita |
| Final y créditos | ✅ |
| Menú MODS y cambio de fuente | ✅ original y "Sistema negrita" |
| Textos en los 34 idiomas | 🖥️ iguales al código original; vistos griego, checo y polaco (español ✅) |
| Reposo de la consola (botón de encendido) y vuelta al juego | ⬜ |

## Medidas

| Fecha | Dónde | Resultado |
|---|---|---|
| 2026-12-23 | **Vita real** (PCH-1101, 444/222 MHz), versión personal con AOT | 60 fps: 14 903 de 14 911 frames de partida a tiempo; carga de unos 3,3 s al abrir y 0,75 s al empezar partida |
| 2026-12-23 | **Vita real**, misma consola, versión pública (intérprete) | 60 fps: 5 568 de 5 573 a tiempo; 1,1 s al empezar partida |
| 2026-12-23 | **Vita real**, versión personal, zonas (`tests/zonas`): jefes, final, ritual, tienda, seis pisos y enemigos | 60 fps: 32 547 de 32 565 frames de partida a tiempo; final y créditos 13 502 de 13 502; 0 cortes de sonido en el registro |
| 2026-12-23 | Vita3K con capturas, versión personal | vistos: compra de pociones, yunque, venta de armadura, trilero, tragaperras, las dos fases de Nikolai, opciones, hazañas, manual y menú en español, alemán, japonés y ruso; 290 s con mando aleatorio sin cierres |
| 2026-12-23 | Manual en sus 10 idiomas | abre en todos: inglés, alemán, japonés, ruso, esloveno y ucraniano vistos en Vita3K; bielorruso, portugués y chino, en PC; griego, solo por el registro. La memoria del programa no crece al hojear (6 791 KB fijos); medida en la Vita en la fila siguiente |
| 2026-12-23 | **Vita real, 444/222 MHz**: manual en inglés | abrir, pasar página, ampliar, desplazar y salir vistos con capturas; menú en español. Unas 85 páginas pasadas: montón fijo en 6 803 KB, VRAM libre mínima 50 MiB (sin bajar en los últimos 30 s), RAM libre mínima 110 MiB, 0 cortes de sonido. **Cada página tarda 0,27-0,50 s** en abrirse y la imagen se para ese rato (`tools/vitamanual.sh`) |
| 2026-12-23 | **Vita real, 444/222 MHz**: manual con páginas en otro hilo | 74 cambios de página sin pasar de 34 ms por frame; los 6 parones de ~0,3 s coinciden con las 6 fotos de la prueba. Mostrar una página lista: 10,9 ms de media, 13,2 como mucho; prepararla: 0,36 s de media, 0,69 como mucho, en segundo plano. 40 aperturas y cierres rápidos sin fallos. Montón máximo 19 MiB (6-7 con el manual cerrado), VRAM libre mínima 53 MiB, RAM libre mínima 110 MiB, 0 cortes de sonido |
| 2026-12-23 | **Vita real**, VPK de la release 0.1.0-alpha (público) | manual (73 páginas mostradas) y combate con jefe: 4 683 de 4 735 frames de juego a tiempo, 0 cortes de sonido en el registro |
| 2026-12-23 | Vita3K, versión pública con datos desde cero | conversión en 17 s, archivos idénticos a los anteriores; partida, pausa y CONTINUE sin cierres |
| 2026-12-23 | Vita3K 4713 (OpenGL), VPK con AOT | ~60 fps en partida, con tirones sueltos |
| 2026-12-23 | Vita3K 4713, VPK público (intérprete), con otros programas compilando | 32-50 fps |
| 2026-12-24 | **Vita real** (444/222), versión personal, con capturas | vistos: compra de pociones, yunque, trilero, tragaperras, Nikolai hasta el final y tres héroes; final y créditos según el registro; 0 cortes de sonido en el registro; la tienda de la prueba de armadura no ofreció comprarla |
| 2026-12-25 | **Vita real** (444/222), versión personal, con capturas | vista la venta de la armadura (tienda de tipo 2 forzada): sale la oferta, al aceptarla desaparece la armadura; 0 cortes de sonido en el registro |

Las cifras de Vita3K no dicen nada del rendimiento en la consola. En la Vita, con jefes, final y los seis pisos, el montón del programa llegó a 18 MiB (31 en pruebas anteriores) y en el peor momento quedaban libres 53 MiB de VRAM (uso de unos 59 de 112 MiB) y 110 MiB de RAM.

## Decisiones pendientes

- **MANUAL**: muestra las páginas de los PDF de tu copia, pasadas a PNG con `tools/manual.ps1`. ✅ Visto en la Vita (inglés); los otros idiomas, en PC o Vita3K. Las páginas vecinas se preparan en otro hilo para que pasar sea inmediato: ✅ medido en la Vita, a 60 fps (antes, 0,27-0,50 s parado por página). Sin las imágenes sale un aviso.

## Diferencias con el original

- El juego pausa con el botón VIEW del mando; en la Vita es START.
- La lista de idiomas está centrada para 960 píxeles de ancho.
- En RITUAL, SELECT pone el símbolo VIEW (en PC se hace con la tecla Intro).
- Los nombres de botones de Xbox ("(A)", "(VIEW)") se muestran como iconos de la Vita.
- Los logros de Steam no existen; las hazañas del propio juego se guardan.

## Próximos pasos

1. Escuchar el sonido y probar el reposo en la Vita.
2. Jugar una partida normal entera (sin vida infinita).
