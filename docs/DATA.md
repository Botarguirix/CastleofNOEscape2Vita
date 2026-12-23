# Datos

El usuario pone en `ux0:data/cone2/game/` los archivos de **su** copia de Steam: `data.win`, `Locale.ini`, `Music/`, `Sounds/`, `Patterns/`, `Terrains/`.

Opcional: `Manual/<IDIOMA>/01.png`… con las páginas del manual, que `tools/manual.ps1` saca de los PDF de esa misma copia.

En el primer arranque el motor comprueba el SHA-256 de `data.win` y crea `ux0:data/cone2/vsdata/`:

| Archivo | Contenido |
|---|---|
| `game.vsd` | código, objetos, salas, sprites y fuentes |
| `gms2.bin`, `paths.bin`, `tiles.bin` | velocidades de sprite, rutas y capas de tiles |
| `tex/*.vdx` | páginas de textura en DXT con LZ4 |

Para repetir la conversión, borra `vsdata`. En el PC: `build/pc/vsconv.exe all <data.win> <carpeta del juego> <salida>`.

Las partidas van a `ux0:data/cone2/save/asyncsavegroup/`. Nada de esto se publica.
