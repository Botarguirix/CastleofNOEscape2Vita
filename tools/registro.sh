#!/bin/bash
# Cierra el juego, aparta su registro y lo resume: registro.sh etiqueta (sin espacios, nueva cada vez)
cd "$(dirname "$0")/.."; p=$(pwd -W); d=${p:0:1}; W=/mnt/${d,,}${p:2}; v() { bash tools/vita.sh "$@"; }; S=ux0:data/cone2/save
v app close CONE00002 >/dev/null; sleep 2; v fs move --yes $S/vsrunner.log $S/reg_$1.txt >/dev/null
v fs download $S/reg_$1.txt $W/build/vita_cap/reg_$1.txt >/dev/null; PYTHONUTF8=1 py -3.12 -I tools/medir.py build/vita_cap/reg_$1.txt
