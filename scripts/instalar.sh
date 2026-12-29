#!/bin/sh
# Instala o que da para instalar sozinho: compilador C++, FFmpeg, Python e edge-tts.
# Pede sudo so quando o sistema precisa. Nao instala o Claude.
set -e

echo "video-viral-ia: conferindo o computador..."

tem() { command -v "$1" >/dev/null 2>&1; }

SO=$(uname -s)
INSTALOU=0

instalar_linux() {
  if tem apt-get; then
    sudo apt-get update
    sudo apt-get install -y g++ ffmpeg python3 python3-pip python3-venv
  elif tem dnf; then
    sudo dnf install -y gcc-c++ ffmpeg python3 python3-pip
  elif tem pacman; then
    sudo pacman -Sy --noconfirm gcc ffmpeg python python-pip
  else
    echo "Nao achei apt, dnf nem pacman. Instale g++, ffmpeg e python3 na mao."
    exit 1
  fi
}

instalar_mac() {
  if ! tem c++; then
    echo "Vou pedir as ferramentas de C++ da Apple (xcode-select)."
    xcode-select --install || true
  fi
  if ! tem brew; then
    echo "Falta o Homebrew. Instale em https://brew.sh e rode este script de novo."
    exit 1
  fi
  tem ffmpeg || brew install ffmpeg
  tem python3 || brew install python
}

case "$SO" in
  Linux) 
    if ! tem g++ || ! tem ffmpeg || ! tem python3; then
      instalar_linux
      INSTALOU=1
    fi
    ;;
  Darwin)
    instalar_mac
    INSTALOU=1
    ;;
  *)
    echo "No Windows, abra o Ubuntu do WSL e rode este mesmo script la dentro."
    exit 1
    ;;
esac

if tem python3; then
  python3 -m pip install --user --upgrade edge-tts >/dev/null
fi

echo
echo "Resultado:"
if tem g++ || tem c++; then echo "  ok     compilador de C++"; else echo "  FALTA  compilador de C++"; fi
if tem ffmpeg; then echo "  ok     FFmpeg"; else echo "  FALTA  FFmpeg"; fi
if tem python3; then echo "  ok     Python 3"; else echo "  FALTA  Python 3"; fi
if python3 -c "import edge_tts" >/dev/null 2>&1 || tem edge-tts; then
  echo "  ok     edge-tts (narracao gratis)"
else
  echo "  aviso  edge-tts ainda nao importou. Tente: python3 -m pip install --user edge-tts"
fi
echo
echo "Pronto. Abra o Claude Code, o Codex ou o Cursor nesta pasta e cole o prompt mestre de prompts/mestre.md"
