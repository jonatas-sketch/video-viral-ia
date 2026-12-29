#!/usr/bin/env python3
"""Confere se o MP4 ou WAV esta perto de -14 LUFS e com true peak abaixo de -1 dBTP.

Uso:
  python3 scripts/verificar-audio.py projetos/minha-historia/saida.mp4
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path


def medir(caminho: Path) -> tuple[float, float, float]:
    probe = subprocess.run(
        [
            "ffprobe", "-v", "error", "-show_entries", "format=duration",
            "-of", "default=noprint_wrappers=1:nokey=1", str(caminho),
        ],
        capture_output=True, text=True, check=True,
    )
    dur = float(probe.stdout.strip())
    r = subprocess.run(
        ["ffmpeg", "-nostdin", "-hide_banner", "-nostats", "-i", str(caminho),
         "-af", "ebur128=peak=true", "-f", "null", "-"],
        capture_output=True, text=True,
    )
    txt = r.stderr
    I = re.findall(r"I:\s+(-?[\d.]+)\s+LUFS", txt)
    TP = re.findall(r"Peak:\s+(-?[\d.]+)\s+dBFS", txt)
    if not I or not TP:
        raise SystemExit("nao consegui medir loudness. O arquivo tem audio?\n" + txt[-800:])
    return dur, float(I[-1]), float(TP[-1])


def main() -> None:
    p = argparse.ArgumentParser()
    p.add_argument("arquivo", type=Path)
    p.add_argument("--lufs", type=float, default=-14.0)
    p.add_argument("--folga", type=float, default=1.0)
    p.add_argument("--tp", type=float, default=-1.0)
    args = p.parse_args()
    if not args.arquivo.exists():
        raise SystemExit(f"nao achei {args.arquivo}")
    dur, lufs, tp = medir(args.arquivo)
    print(f"duracao  {dur:.2f} s")
    print(f"loudness {lufs:.1f} LUFS  (alvo {args.lufs:.1f})")
    print(f"pico     {tp:.1f} dBTP   (teto {args.tp:.1f})")
    ok = abs(lufs - args.lufs) <= args.folga and tp <= args.tp + 0.05
    if ok:
        print("ok: audio dentro do alvo.")
        return
    print("fora do alvo: rode scripts/normalizar.py no arquivo e meca de novo.")
    sys.exit(1)


if __name__ == "__main__":
    main()
