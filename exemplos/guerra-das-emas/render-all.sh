#!/bin/bash
# Renderiza o Short da Guerra das Emas nos 3 idiomas.
# Uso, na raiz do repositorio:
#   bash exemplos/guerra-das-emas/render-all.sh
set -euo pipefail
RAIZ=$(cd "$(dirname "$0")/../.." && pwd)
HIST="$RAIZ/scripts/historia.sh"
BASE="$RAIZ/exemplos/guerra-das-emas"
OUT="$BASE/saida"
mkdir -p "$OUT"

touch "$BASE/pt/historia.cpp" "$BASE/en/historia.cpp" "$BASE/es/historia.cpp"

for L in pt en es; do
  echo "=== render $L ==="
  "$HIST" som "$BASE/$L"
  "$HIST" rascunho "$BASE/$L" --saida "$OUT/guerra-das-emas-$L-rascunho.mp4"
  echo "pronto: $OUT/guerra-das-emas-$L-rascunho.mp4"
done
