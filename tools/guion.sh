#!/bin/bash
# Abre el juego en la Vita con un guion: guion.sh tests/x.txt etiqueta. Aparta el guion y el registro anteriores (nunca se reescribe la misma ruta).
cd "$(dirname "$0")/.."; p=$(pwd -W); d=${p:0:1}; W=/mnt/${d,,}${p:2}; v() { bash tools/vita.sh "$@"; }; S=ux0:data/cone2/save
v app running CONE00002 2>/dev/null | grep -q '"running":true' && { v app close CONE00002 >/dev/null; sleep 2; }
v fs move --yes $S/guion.txt $S/guion_antes_$2.txt >/dev/null; v fs move --yes $S/vsrunner.log $S/log_antes_$2.txt >/dev/null
# nombre nuevo y luego mover: repetir archivo y ruta devuelve "complete" de la subida anterior sin escribir nada
v fs upload --yes $W/$1 $S/guion_$2.txt | grep -o '"complete":true' || { echo "guion no subido"; exit 1; }
v fs move --yes $S/guion_$2.txt $S/guion.txt >/dev/null; v fs list $S | grep -q '"name":"guion.txt"' || { echo "guion no colocado"; exit 1; }
v app launch CONE00002 | grep -o '"confirmed":[a-z]*'
