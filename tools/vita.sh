#!/bin/bash
# Una orden del agente en la Vita reservada, sin identificadores en la salida. Lanzador (WSL) en tools/local.env: VITA_LANZADOR=...
cd "$(dirname "$0")"; . ./local.env; export MSYS_NO_PATHCONV=1
timeout ${T:-100} wsl.exe -e bash -lc "$VITA_LANZADOR $*" 2>&1 | tr -d '\0' | sed -E 's/([0-9A-Fa-f]{2}[:-]){5}[0-9A-Fa-f]{2}/(oculto)/g; s/[0-9]{2}-[0-9]{6}-[0-9]{6}-[0-9]/(oculto)/g; s/\b[0-9]{14,16}\b/(oculto)/g; s/("[^"]*(imei|mac|serial|openpsid|console_id|psid)[^"]*": *)"[^"]*"/\1"(oculto)"/Ig'
