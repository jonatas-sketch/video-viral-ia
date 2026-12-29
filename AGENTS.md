# Instruções para Codex, Cursor e outros agentes

Este repositório é a skill gratuita **video-viral-ia**. O objetivo é sair com um Short 9:16 de história real, com narração, legendas palavra por palavra, trilha, efeitos e MP4.

Leia e siga `skills/video-viral-ia/SKILL.md`. O prompt único para a pessoa colar está em `prompts/mestre.md`.

## Como trabalhar

1. Rode `scripts/historia.sh verificar`. Se faltar compilador, FFmpeg ou Python, explique e peça licença antes de instalar. O atalho é `bash scripts/instalar.sh`.
2. Pesquise fatos com pelo menos duas fontes. Grave `fontes.md` no projeto.
3. Escreva o roteiro com gancho nos 3 primeiros segundos. Espere o ok.
4. Crie o projeto com `scripts/historia.sh nova`.
5. Narração: `python3 scripts/gerar-voz.py` (grátis, edge-tts) ou a voz gravada da pessoa. Depois `scripts/historia.sh voz`.
6. Monte cenas no motor C++ da pasta `vendor/rickclips-style-cpp`. Não altere o motor sem pedido.
7. `prova`, `medir`, `som`, `rascunho`, `final`.
8. Confira áudio com `python3 scripts/verificar-audio.py`. Alvo: -14 LUFS e true peak abaixo de -1 dBTP.
9. Três idiomas e versão longa 16:9 são etapas opcionais, descritas na skill.

## Caminhos

- Motor 9:16: `vendor/rickclips-style-cpp/historia.sh` ou `scripts/historia.sh`
- Motor 16:9: `scripts/historia-16x9.sh`
- Exemplo: `exemplos/guerra-das-emas/`
- Referências de desenho: `vendor/rickclips-style-cpp/referencias/`

## Licença

Crédito obrigatório: LABS, github.com/paullabs, https://github.com/99phx/RickClips-Style

O motor não pode ser vendido. Mantenha `vendor/rickclips-style-cpp/LICENSE` e o aviso da fonte Archivo Black.

Fale em português do Brasil. Sem travessão.
