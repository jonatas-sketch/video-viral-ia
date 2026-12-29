#!/usr/bin/env python3
"""Gera narracao gratis com edge-tts a partir de um roteiro.tsv.

Uso:
  python3 scripts/gerar-voz.py projetos/minha-historia
  python3 scripts/gerar-voz.py projetos/minha-historia --idioma en
  python3 scripts/gerar-voz.py projetos/minha-historia --voz pt-BR-FranciscaNeural

O roteiro.tsv tem uma frase por linha. A terceira coluna, se existir, e o texto falado.
A saida vai para PASTA/tts/narracao.mp3. Depois rode:
  scripts/historia.sh voz PASTA PASTA/tts/narracao.mp3
"""
from __future__ import annotations

import argparse
import asyncio
import sys
from pathlib import Path

VOZES = {
    "pt": "pt-BR-AntonioNeural",
    "en": "en-US-ChristopherNeural",
    "es": "es-MX-JorgeNeural",
}


def ler_roteiro(pasta: Path) -> str:
    arq = pasta / "roteiro.tsv"
    if not arq.exists():
        raise SystemExit(f"nao achei {arq}. Escreva uma frase por linha.")
    frases = []
    for linha in arq.read_text(encoding="utf-8").splitlines():
        linha = linha.strip()
        if not linha or linha.startswith("#"):
            continue
        cols = linha.split("\t")
        frases.append(cols[2] if len(cols) > 2 else cols[-1])
    if not frases:
        raise SystemExit("o roteiro.tsv esta vazio.")
    return " ".join(frases)


async def sintetizar(texto: str, voz: str, saida: Path, taxa: str) -> None:
    try:
        import edge_tts
    except ImportError:
        raise SystemExit("falta o edge-tts. Rode: python3 -m pip install --user edge-tts")
    saida.parent.mkdir(parents=True, exist_ok=True)
    comm = edge_tts.Communicate(texto, voz, rate=taxa)
    await comm.save(str(saida))


def main() -> None:
    p = argparse.ArgumentParser(description="Gera narracao gratis com edge-tts")
    p.add_argument("pasta", type=Path)
    p.add_argument("--idioma", default="pt", choices=sorted(VOZES))
    p.add_argument("--voz", default="")
    p.add_argument("--taxa", default="+15%", help="velocidade da fala, padrao +15%%")
    p.add_argument("--saida", type=Path, default=None)
    args = p.parse_args()
    pasta = args.pasta.resolve()
    voz = args.voz or VOZES[args.idioma]
    saida = args.saida or (pasta / "tts" / "narracao.mp3")
    texto = ler_roteiro(pasta)
    print(f"voz {voz}, taxa {args.taxa}")
    print(f"texto: {texto[:120]}{'...' if len(texto) > 120 else ''}")
    asyncio.run(sintetizar(texto, voz, saida, args.taxa))
    if not saida.exists() or saida.stat().st_size < 1000:
        raise SystemExit("a narracao saiu vazia. Confira a internet e tente de novo.")
    print(f"pronto: {saida}")
    print(f"agora: scripts/historia.sh voz {pasta} {saida}")


if __name__ == "__main__":
    sys.exit(main())
