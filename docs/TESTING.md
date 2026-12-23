# Pruebas

Primero en PC, luego Vita3K, al final en la consola. Solo se dice que algo funciona si se ha visto en la Vita.

- **Partida programada en PC:** `bash tools/jugar.sh <nombre> tests/<guion>.txt <frames> "<frames a capturar>" [opciones]`. Deja las capturas en `build/cap/<nombre>/`.
- **Guion:** líneas `FRAME DURACION b BOTON` (0 ✕, 1 ○, 2 □, 3 △, 8 "start" del juego (START en la Vita), 9 gp_start (sale de RITUAL), 12-15 cruceta). En la consola, el mismo archivo en `save/guion.txt`.
- **Determinismo:** `--det 1234 --hash 10` imprime una huella cada 10 frames; `--noaot` con `VS_VAOT=0` usa el intérprete. Las huellas deben coincidir. Partir siempre de una carpeta de partidas vacía.
- **Funciones que faltan:** `py -3 -I tools/faltan.py work/original/data.win motor/src`.
- **Vita3K propio** en `build/vita3k`: `tools/v3k.ps1 -Vpk <vpk>` instala; `tools/v3k.ps1 -Seg 60` ejecuta, captura y cierra solo su proceso.
- **Vita3K con imagen**: `tools/v3kzona.sh <mando> <pruebas> <etiqueta> <segundos>`. La orden `foto` de las pruebas hace que el propio juego guarde el frame, así que sirve aunque la pantalla del PC esté apagada. Mientras dura pone `disable-surface-sync: false` en ese Vita3K: arranca muy despacio (a veces no llega al título), va a unos 20 fps y no mide rendimiento.
- **Registro en la Vita:** `ux0:data/cone2/save/vsrunner.log` (`[ritmo]`, `[perf]`, `[memoria]`, `[sonido]`). No leerlo con el juego abierto.
- **Vita real:** `tools/local.env` lleva `VITA_LANZADOR` y `VITA_IP`. `tools/deploy.sh <vpk> <etiqueta>` copia las partidas, instala y comprueba el tamaño de `eboot.bin`; `tools/guion.sh tests/<x>.txt <etiqueta>` abre el juego con un guion; `tools/pasos.sh CROSS w3 cap:foto` pulsa y captura; `tools/medir.py <registro>` resume fps, memoria y sonido.
- **Zonas concretas:** `save/pruebas.txt` (órdenes en `motor/src/pruebas_cone.cpp`) lleva al héroe a tiendas, jefes, final o por los seis pisos. Los guiones están en `tests/zonas` (`tools/zonas.py` escribe todos menos `enemigos`). En PC: `P=tests/zonas/final_pruebas.txt bash tools/jugar.sh final tests/zonas/final_mando.txt 16500 "16490"`. En la Vita: `tools/zona.sh final <etiqueta>` y, al terminar, `tools/zona.sh quitar <etiqueta>`.
- Con la pantalla del PC apagada, las capturas de la ventana de Vita3K salen negras (solo vale el registro). El programa de PC pide la tarjeta gráfica (`NvOptimusEnablement`) y captura bien; si aun así el registro da `GL_MAX_TEXTURE_SIZE 1024`, está dibujando por software y sus capturas no valen.
