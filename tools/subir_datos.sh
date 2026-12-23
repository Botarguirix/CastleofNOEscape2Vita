#!/bin/bash
# (WSL) Sube la copia del juego a la Vita, un archivo detras de otro. subir_datos.sh <lanzador> <carpeta local /mnt/...> <destino ux0:...>
L=$1; O=$2; D=$3; ok=0; mal=0
$L fs mkdir --yes "${D%/*}" >/dev/null 2>&1; $L fs mkdir --yes "$D" >/dev/null 2>&1
cd "$O" || exit 1
while IFS= read -r d; do $L fs mkdir --yes "$D/${d#./}" >/dev/null 2>&1; done < <(find . -mindepth 1 -type d)
while IFS= read -r f; do f=${f#./}
  r=$($L fs upload --yes "$O/$f" "$D/$f" </dev/null 2>&1); case "$r" in *'"phase":"complete'*|*'"status":"ok"'*|*'"status": "ok"'*) ok=$((ok+1));; *already*|*exists*) ok=$((ok+1));; *) mal=$((mal+1)); echo "MAL $f: ${r:0:200}";; esac
done < <(find . -type f | sort)
echo "subidos $ok, mal $mal"
