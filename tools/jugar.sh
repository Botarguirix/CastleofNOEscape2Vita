#!/bin/bash
# P=archivo: ordenes de prueba (motor/src/pruebas_cone.cpp). Partida de prueba en el PC con mando programado: jugar.sh carpeta guion frames "f1 f2 ..." [opciones]. Capturas en build/cap/<carpeta>
cd "$(dirname "$0")/.."; export PATH=/c/msys64/ucrt64/bin:$PATH
G="${J:-/c/Program Files (x86)/Steam/steamapps/common/Castle of no Escape 2}"; S=build/save_$1; C=build/cap/$1; mkdir -p $S $C; rm -f $C/*.bmp
cp "$2" $S/guion.txt; [ -n "$P" ] && cp "$P" $S/pruebas.txt; A=(); I=(); for f in $4; do A+=(--shot $f $C/$f.bmp); I+=($C/$f.bmp); done
SDL_AUDIODRIVER=dummy VS_FAKEPAD=1 timeout ${T:-55} build/pc/vsrunner.exe work/out/vsdata "$G" $S --turbo --det 1234 --frames $3 "${A[@]}" ${@:5} > $C/salida.txt 2>&1; echo "salida $?"; tail -1 $C/salida.txt
py -3.12 tools/hoja.py $C/hoja.png 3 "${I[@]}"; grep -E "aviso|room\]|error" $S/vsrunner.log | cut -c1-200 | sort -u | head -40
