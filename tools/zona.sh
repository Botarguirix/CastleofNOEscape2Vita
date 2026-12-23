#!/bin/bash
# Prueba una zona en la Vita: zona.sh <tienda|jefe1|final|recorre|enemigos> <etiqueta nueva>. Sube las ordenes y abre el juego con su guion.
# Al acabar: registro.sh <etiqueta> y zona.sh quitar <etiqueta> (sin ordenes activas el juego queda normal)
cd "$(dirname "$0")/.."; p=$(pwd -W); d=${p:0:1}; W=/mnt/${d,,}${p:2}; v() { bash tools/vita.sh "$@"; }; S=ux0:data/cone2/save; T=ux0:data/cone2/pruebas
if [ "$1" = quitar ]; then v fs move --yes $S/pruebas_$2.txt $T/pruebas_$2.txt; v fs move --yes $S/guion.txt $T/guion_$2.txt; exit; fi
v fs upload --yes $W/tests/zonas/$1_pruebas.txt $S/pruebas_$2.txt | grep -o '"complete":true' || { echo "ordenes no subidas"; exit 1; }
bash tools/guion.sh tests/zonas/$1_mando.txt $2
