#!/bin/sh
# Atalho para o motor 9:16 (Short, Reels, TikTok).
# Uso: scripts/historia.sh verificar
#      scripts/historia.sh nova projetos/minha-historia
#      scripts/historia.sh voz projetos/minha-historia gravacao.mp3
set -e
RAIZ=$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)

# O motor chama `c++` por padrao. Em algumas maquinas `c++` aponta para um
# clang que nao acha a libstdc++. Escolhe o primeiro compilador que linka.
if [ -z "${CXX:-}" ]; then
  for c in g++ clang++ c++; do
    if command -v "$c" >/dev/null 2>&1 && echo 'int main(){return 0;}' | "$c" -std=c++20 -x c++ - -o /dev/null 2>/dev/null; then
      CXX=$c
      export CXX
      break
    fi
  done
fi

exec "$RAIZ/vendor/rickclips-style-cpp/historia.sh" "$@"
