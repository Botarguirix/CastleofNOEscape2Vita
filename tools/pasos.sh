#!/bin/bash
# Maneja la Vita: pasos.sh CROSS w3 cap:NOMBRE hold_LEFT pasear ... (JSON de tools/vita_input; capturas en build/vita_cap)
cd "$(dirname "$0")/.."; p=$(pwd -W); d=${p:0:1}; W=/mnt/${d,,}${p:2}; mkdir -p build/vita_cap
for s in "$@"; do case $s in w*) sleep ${s#w};; cap:*) bash tools/vita.sh screen capture --output $W/build/vita_cap/${s#cap:}.jpg | grep -oE '"status":"error.*' | cut -c1-200;;
 hold_*|pasear) bash tools/vita.sh input submit $W/tools/vita_input/$s.json | grep -oE '"status":"[a-z]*error.*' | cut -c1-300;; *) bash tools/vita.sh input submit $W/tools/vita_input/tap_$s.json | grep -oE '"status":"[a-z]*error.*' | cut -c1-300;; esac; done
