#!/bin/bash
# Una prueba en el Vita3K propio con fotos hechas por el juego: v3kzona.sh <mando.txt> <pruebas.txt> <etiqueta> <segundos maximo>. Acaba con la ultima foto. Hoja en build/cap/v3k_<etiqueta>.png
cd "$(dirname "$0")/.."; S=build/vita3k/fs/ux0/data/cone2/save; C=build/cap/v3k_$3; mkdir -p $C
[ -f $S/guion.txt ] && mv $S/guion.txt build/vita3k/guion_guardado.txt
cp $1 $S/guion.txt; cp $2 $S/pruebas.txt; rm -f $S/foto_*.bmp $C/foto_*.bmp
Y=build/vita3k/emu/config.yml; sed -i 's/^disable-surface-sync: .*/disable-surface-sync: false/' $Y   # solo para las fotos: va mucho mas lento
powershell.exe -NoProfile -ExecutionPolicy Bypass -File tools/v3k.ps1 -Seg $4 -Out 'build\cap\v3kvent' -Hasta "$S/foto_$(( $(awk '$2=="foto"&&$1>m{m=$1}END{print m}' $2) + 1 )).bmp" | tail -1
sed -i 's/^disable-surface-sync: .*/disable-surface-sync: true/' $Y
rm $S/guion.txt $S/pruebas.txt; [ -f build/vita3k/guion_guardado.txt ] && mv build/vita3k/guion_guardado.txt $S/guion.txt
cp $S/vsrunner.log $C/reg.txt; mv $S/foto_*.bmp $C/ 2>/dev/null; grep -aE "\[manual|room\] r_|aviso|error|recorridas" $C/reg.txt | grep -v '"error": 0' | cut -c1-140 | tail -${N:-12}
py -3.12 tools/hoja.py $C.png 3 $(ls $C/foto_*.bmp | sort -V)
