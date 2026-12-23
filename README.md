# Castle of no Escape 2 PSVITA

**ULTRA IA VIBECODED!** · [Español](#español) · [English](#english)

![Mapa de controles de PS Vita / PS Vita control map](docs/controls.png)

## Español

Port de **Castle of no Escape 2** (Xitilon / D.E.X. Team) a PS Vita con un motor propio que ejecuta los datos de **tu** copia de Steam. No es un emulador y aquí no hay nada del juego.

**Versión 0.1.0-alpha** · Title ID `CONE00002` · Estado: se juega en una Vita real; las pruebas automáticas recorren los seis pisos, los jefes y el final; faltan por comprobar una partida normal entera, el sonido de oído y el reposo. Detalle en [docs/ROADMAP.md](docs/ROADMAP.md).

### 🤖 Proyecto 100 % "vibecoded"

Todo (código, herramientas, pruebas y documentación) lo ha escrito una IA; el autor del port dirige y prueba. Puede haber errores sin revisar a mano.

| Modelo de IA | Uso |
|---|---|
| **Claude Opus 5.6** (Anthropic, con Claude Code) | Diseño, código, pruebas y documentación |

### ⚠️ Aviso legal

- Este proyecto **no apoya la piratería**. Necesitas tu propia copia legal: [Steam](https://store.steampowered.com/app/542350/). No pidas ni compartas archivos del juego.
- El repositorio y el VPK público no incluyen código, gráficos, música ni textos del juego; el VPK solo trae el motor y no funciona solo.
- La versión con código traducido (AOT) es **solo para uso personal** y no se comparte.
- Proyecto de fans sin ánimo de lucro, sin relación con los autores del juego, Valve ni Sony.

### Versión de Steam necesaria

| Juego | App ID | Compilación | `data.win` | SHA-256 |
|---|---|---|---|---|
| Castle of no Escape 2 | 542350 | 10276307 | 9 699 116 bytes | `48a3fe7eefd7c258316dae463ddf255b477644bd0a00f3f8e7d892ae37b7bf1a` |

```powershell
Get-FileHash "<carpeta del juego>\data.win" -Algorithm SHA256
```

### Requisitos

PS Vita con HENkaku/Enso, VitaShell, `libshacccg.suprx` en `ur0:data/` y unos 60 MB libres. El motor pide 500/222 MHz; sin plugin de relojes el sistema se queda en 444 MHz. Subirlos más es decisión tuya, con más calor y desgaste.

### Instalación

1. Instala el VPK de la [última versión](https://github.com/Botarguirix/CastleofNOEscape2Vita/releases).
2. Copia de tu carpeta de Steam a `ux0:data/cone2/game/`: `data.win`, `Locale.ini` y las carpetas `Music`, `Sounds`, `Patterns` y `Terrains`.
3. Opcional, para ver el manual desde MANUAL: en el PC (Windows 10 u 11), pasa los PDF de tu copia a imágenes y copia la carpeta `Manual` resultante dentro de `ux0:data/cone2/game/`. Hay 10 idiomas; en español el juego usa el manual inglés.

   ```powershell
   powershell -ExecutionPolicy Bypass -File tools\manual.ps1 -Juego "<carpeta del juego>" -Salida "<carpeta de salida>\Manual"
   ```

   En el manual: izquierda/derecha o L/R pasa página, ✕ amplía, arriba/abajo desplaza y ○ o START sale.
4. Abre el juego. La primera vez comprueba `data.win` y prepara los datos en la propia consola.

Partidas y ajustes: `ux0:data/cone2/save/`.

### Controles

| Vita | Acción |
|---|---|
| Cruceta / sticks | Moverse |
| ✕ | Atacar · aceptar |
| ○ | Ataque potente (gasta maná) |
| □ | Interactuar |
| START | Pausa |
| SELECT | Menú MODS (fuente y tamaño del texto) · en RITUAL, el símbolo VIEW |

Se cambian en OPTIONS > CONTROLS. La imagen se rehace con `py -3 tools/make_controls.py`.

### Compilar

```powershell
cmake -S motor -B build/pc -G Ninja
cmake --build build/pc
cmake -S motor -B build/vita_pub -G Ninja -DCMAKE_TOOLCHAIN_FILE="$env:VITASDK/share/vita.toolchain.cmake" -DVS_PUBLICO=ON
cmake --build build/vita_pub
```

### Créditos

Juego: Xitilon y D.E.X. Team. Port: VitaSDK, vitaGL, vitaShaRK, SceShaccCgExt, math-neon, libvorbis, zlib, bzip2, stb. Fuentes del menú MODS: SIL OFL (avisos en `motor/vita/fuentes`). UndertaleModTool, solo para análisis en local.

### Documentación

[Hoja de ruta](docs/ROADMAP.md) · [Viabilidad](docs/VIABILIDAD.md) · [Pruebas](docs/TESTING.md) · [Datos](docs/DATA.md) · [Estructura del repo](docs/ESTRUCTURA_REPOS.md)

## English

PS Vita port of **Castle of no Escape 2** (Xitilon / D.E.X. Team) using a custom engine that runs the data from **your own** Steam copy. It is not an emulator and nothing from the game is included.

**Version 0.1.0-alpha** · Title ID `CONE00002` · Status: playable on real hardware; automated runs cover all six floors, the bosses and the ending. A full normal playthrough, listening to the audio and sleep mode are still untested.

**100% vibecoded:** everything was written by an AI (**Claude Opus 5.6**, Anthropic, through Claude Code); the port's author directs and tests.

**Legal:** this project does not support piracy. You need your own legal [Steam copy](https://store.steampowered.com/app/542350/). Neither the repository nor the public VPK contains game code, art, music or text. Builds with translated game code (AOT) are for personal use only. Non-profit fan project, not affiliated with the developers, Valve or Sony.

**Required version:** App ID 542350, build 10276307, `data.win` 9,699,116 bytes, SHA-256 `48a3fe7eefd7c258316dae463ddf255b477644bd0a00f3f8e7d892ae37b7bf1a`.

**Install:** install the VPK from [releases](https://github.com/Botarguirix/CastleofNOEscape2Vita/releases); copy `data.win`, `Locale.ini`, `Music`, `Sounds`, `Patterns` and `Terrains` to `ux0:data/cone2/game/`; start the game (the console prepares the data on first launch). Optional, for the MANUAL entry: run `tools/manual.ps1` on Windows to turn your copy's PDF manuals into images, then copy the resulting `Manual` folder to `ux0:data/cone2/game/`. Requires `libshacccg.suprx` in `ur0:data/`.

**Controls:** D-pad/sticks move · ✕ attack/confirm · ○ mana attack · □ interact · START pause · SELECT MODS menu (VIEW glyph in RITUAL).
