#!/bin/sh
# Atalho para o motor 16:9 (video longo horizontal).
# Os comandos sao os mesmos do historia.sh, so muda o tamanho do quadro.
set -e
RAIZ=$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)

if [ -z "${CXX:-}" ]; then
  for c in g++ clang++ c++; do
    if command -v "$c" >/dev/null 2>&1 && echo 'int main(){return 0;}' | "$c" -std=c++20 -x c++ - -o /dev/null 2>/dev/null; then
      CXX=$c
      export CXX
      break
    fi
  done
fi

exec "$RAIZ/vendor/motor-16x9/historia.sh" "$@"
