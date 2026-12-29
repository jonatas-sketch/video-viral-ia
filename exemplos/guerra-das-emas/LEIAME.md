# Exemplo: A Guerra das Emas

Projeto de referência de um Short 9:16 em português, inglês e espanhol.

O desenho comum fica em `base/`. Cada idioma tem `historia.cpp`, `idioma.hpp`, `roteiro.tsv` e as legendas.

A mídia (voz, mix, MP4) não entra no git. Para refazer:

```bash
python3 scripts/gerar-voz.py exemplos/guerra-das-emas/pt --idioma pt
scripts/historia.sh voz exemplos/guerra-das-emas/pt exemplos/guerra-das-emas/pt/tts/narracao.mp3
```

Depois ajuste `idioma.hpp` e `base/plano.hpp` com o `NQ` e os quadros novos, porque o tempo da TTS muda.

Fontes: `fontes.md`.

Este exemplo usa o motor da LABS. Crédito: github.com/paullabs.
