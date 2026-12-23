#!/bin/bash
# Una zona entera en la Vita: zonav.sh <zona> <etiqueta nueva> <segundos> <pausa entre capturas> [primera captura]. Lanza, captura, cierra, mide y retira las ordenes
cd "$(dirname "$0")/.."; bash tools/zona.sh $1 $2 || exit 1; t0=$SECONDS; sleep ${5:-20}; i=10
while [ $((SECONDS-t0)) -lt $3 ]; do bash tools/pasos.sh cap:$2_$i; i=$((i+1)); sleep $4; done
bash tools/registro.sh $2; bash tools/zona.sh quitar $2 >/dev/null
grep -a "enemigos\|aviso\|room\] r_\|recorridas" build/vita_cap/reg_$2.txt | cut -c1-125 | awk '/room|aviso|recorr/||NR%7==0' | tail -22; py -3.12 tools/hoja.py build/vita_cap/$2.png 4 $(ls build/vita_cap/$2_*.jpg)
