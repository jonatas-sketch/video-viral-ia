#!/usr/bin/env python3
"""Normaliza um WAV ou MP4 para -14 LUFS com true peak abaixo de -1 dBTP.

O comando `historia.sh som` ja faz isso no mix. Use este script quando
remontar audio por fora, por exemplo depois de trocar a narracao.

Uso:
  python3 scripts/normalizar.py entrada.wav saida.wav
  python3 scripts/normalizar.py filme.mp4 filme-14.mp4
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path


def medir(caminho: Path) -> dict:
    r = subprocess.run(
        ["ffmpeg", "-nostdin", "-hide_banner", "-nostats", "-i", str(caminho),
         "-af", "loudnorm=I=-14:TP=-1.0:LRA=11:print_format=json", "-f", "null", "-"],
        capture_output=True, text=True,
    )
    txt = r.stderr
    bloco = txt[txt.rfind("{") : txt.rfind("}") + 1]
    if not bloco:
        raise SystemExit("nao consegui medir o audio:\n" + txt[-800:])
    return json.loads(bloco)


def main() -> None:
    p = argparse.ArgumentParser()
    p.add_argument("entrada", type=Path)
    p.add_argument("saida", type=Path)
    args = p.parse_args()
    m = medir(args.entrada)
    filtro = (
        "loudnorm=I=-14:TP=-1.0:LRA=11:"
        f"measured_I={m['input_i']}:measured_TP={m['input_tp']}:"
        f"measured_LRA={m['input_lra']}:measured_thresh={m['input_thresh']}:"
        f"offset={m['target_offset']}:linear=true"
    )
    saida = args.saida
    cmd = ["ffmpeg", "-y", "-i", str(args.entrada), "-af", filtro]
    if saida.suffix.lower() in {".mp4", ".mov", ".mkv"}:
        cmd += ["-c:v", "copy", "-c:a", "aac", "-b:a", "192k", "-ar", "48000"]
    else:
        cmd += ["-c:a", "pcm_s24le", "-ar", "48000"]
    cmd.append(str(saida))
    subprocess.run(cmd, check=True)
    print(f"pronto: {saida}")


if __name__ == "__main__":
    main()
