# Viabilidad

**Conclusión: viable.** Es un juego 2D ligero: 256×224 a 60 fps, `data.win` de 9,7 MB y 31 MB de música.

| Dato | Valor |
|---|---|
| Motor | GameMaker 2022.8 o posterior, bytecode 17 (no YYC) |
| Contenido | 21 salas, 168 objetos, 399 sprites, 7 fuentes, 0 shaders, 0 sonidos incrustados |
| Texturas | 8 páginas, unos 28 MB en memoria |
| Audio | archivos `.ogg` sueltos (música en flujo, efectos descomprimidos al cargar) |
| Código | 1218 entradas; el AOT las traduce todas |

Camino elegido: motor propio en C++ (el de los ports hermanos), ampliado con el formato 2022.8: texturas QOI de GameMaker, funciones hijas, `method`, guardado asíncrono y fondos de compatibilidad.

Riesgo principal: ninguna prueba en consola real todavía.
