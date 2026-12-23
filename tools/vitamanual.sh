#!/bin/bash
# Prueba del manual en la Vita, por pasos: vitamanual.sh instala|paginas|lanza|recoge|partidas <etiqueta nueva> (reserva hecha antes; T largo si el agente va lento)
cd "$(dirname "$0")/.."; export T=${T:-240}; p=$(pwd -W); d=${p:0:1}; W=/mnt/${d,,}${p:2}; v() { bash tools/vita.sh "$@"; }; R=ux0:data/cone2; S=$R/save; e=$2
case $1 in
instala) bash tools/deploy.sh build/vita/vsvita.vpk $e;;
paginas) v fs mkdir --yes $R/game/Manual >/dev/null; v fs mkdir --yes $R/game/Manual/ENG >/dev/null
  for f in build/manual/ENG/*.png; do n=$(basename $f); v fs upload --yes $W/$f $R/game/Manual/ENG/$n | grep -q '"complete":true' && echo "$n ok" || echo "$n MAL"; done;;
lanza) bash tools/zona.sh vitamanual $e;;
recoge) bash tools/registro.sh $e; bash tools/zona.sh quitar $e >/dev/null; mkdir -p build/vita_cap/$e
  for f in 681 761 861 1241 2841 2901; do v fs download $S/foto_$f.bmp $W/build/vita_cap/$e/foto_$f.bmp >/dev/null; v fs move --yes $S/foto_$f.bmp $R/pruebas/${e}_$f.bmp >/dev/null; done
  grep -a "manual\]\|\[memoria\]\|error" build/vita_cap/reg_$e.txt | grep -v '"error": 0' | cut -c1-150; py -3.12 tools/hoja.py build/vita_cap/$e.png 3 $(ls build/vita_cap/$e/*.bmp | sort -V);;
partidas) P=$(ls -d build/partidas_vita/* | tail -1); for f in $(ls $P); do v fs move --yes $S/asyncsavegroup/$f $R/pruebas/${e}_$f >/dev/null; v fs upload --yes $W/$P/$f $S/asyncsavegroup/$f | grep -q '"complete":true' && echo "$f repuesta" || echo "$f MAL"; done;;
esac
