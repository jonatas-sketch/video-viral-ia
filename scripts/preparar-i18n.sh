#!/bin/sh
# Copia um projeto PT para EN e ES, para o mesmo desenho servir aos 3 idiomas.
# Uso: scripts/preparar-i18n.sh projetos/minha-historia
set -e
P=${1:-}
[ -n "$P" ] || { echo "diga a pasta do projeto em portugues"; exit 1; }
[ -f "$P/historia.cpp" ] || { echo "nao achei $P/historia.cpp"; exit 1; }

for L in en es; do
  D="$P-$L"
  if [ -e "$D" ]; then
    echo "ja existe: $D"
    continue
  fi
  mkdir -p "$D"
  cp "$P/historia.cpp" "$D/historia.cpp"
  [ -f "$P/plano.hpp" ] && cp "$P/plano.hpp" "$D/plano.hpp"
  [ -f "$P/lugares.hpp" ] && cp "$P/lugares.hpp" "$D/lugares.hpp"
  [ -f "$P/personagens.hpp" ] && cp "$P/personagens.hpp" "$D/personagens.hpp"
  [ -f "$P/som.hpp" ] && cp "$P/som.hpp" "$D/som.hpp"
  [ -f "$P/roteiro.tsv" ] && cp "$P/roteiro.tsv" "$D/roteiro.tsv"
  mkdir -p "$D/som"
  echo "criada: $D"
  echo "  traduza $D/roteiro.tsv, gere a voz e ajuste os quadros no plano.hpp"
done
