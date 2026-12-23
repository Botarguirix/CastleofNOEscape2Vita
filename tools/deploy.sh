#!/bin/bash
# Instala una version en la Vita: deploy.sh <vpk> <etiqueta nueva>. Se para al primer fallo. No lanza el juego.
cd "$(dirname "$0")/.."; p=$(pwd -W); d=${p:0:1}; W=/mnt/${d,,}${p:2}; V=$1; E=ux0:data/cone2/cone2-$2.vpk; P=build/partidas_vita/$(date +%m%d_%H%M); v() { bash tools/vita.sh "$@"; }
mal() { echo "PARADO: $*"; exit 1; }
v system snapshot > build/snap.txt; . tools/local.env; grep -q "\"ip_address\":\"$VITA_IP\"" build/snap.txt || mal "no es la consola prevista o no responde"
grep -oE '"foreground":\{[^}]*\}' build/snap.txt | grep -qE '"kind":"none"|CONE00002' || mal "hay otra aplicacion abierta"
grep -q '"title_id":"CONE00002"' build/snap.txt && { v app close CONE00002 >/dev/null; sleep 2; }
mkdir -p $P; for f in $(v fs list ux0:data/cone2/save/asyncsavegroup | grep -oE '"name":"[^"]*"' | cut -d'"' -f4); do
  v fs download ux0:data/cone2/save/asyncsavegroup/$f $W/$P/$f >/dev/null; [ -s $P/$f ] || mal "partida $f sin copiar"; done; echo "partidas: $(ls $P | tr '\n' ' ')"
v fs upload --yes $W/$V $E | grep -q '"complete":true' || mal "subida"
v app install --yes $E --timeout 90 | grep -q '"installed":true' || mal "instalacion"
a=$(unzip -l $V | awk '/eboot.bin/{print $1}'); b=$(v fs list ux0:app/CONE00002 | grep -oE '"name":"eboot.bin"[^}]*' | grep -oE '"bytes":"[0-9]*' | grep -oE '[0-9]+$'); [ "$a" = "$b" ] || mal "eboot $b, deberia ser $a"
echo "instalado: eboot $b"
