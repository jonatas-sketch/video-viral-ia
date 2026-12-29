# video-viral-ia

Skill gratuita, em português do Brasil, para a sua IA montar um Short de história de ponta a ponta: roteiro, narração, cenas em C++, legendas palavra por palavra, trilha, efeitos e o MP4 final.

Você cola um prompt. A IA pesquisa o fato, escreve o texto, gera a voz (ou usa a sua), desenha o vídeo e te entrega o arquivo.

![Exemplo do resultado](assets/exemplo.gif)

Um quadro do Short de exemplo, **A Guerra das Emas**:

![Quadro do Short de exemplo](assets/exemplo-frame.jpg)

## O que sai no final

- Short vertical 9:16, 1080 x 1920, 30 fps
- Narração, legenda palavra por palavra, trilha e efeitos feitos por código
- Mix perto de -14 LUFS, com a música abaixando quando a voz entra
- Opcional: a mesma história em português, inglês e espanhol
- Opcional: versão longa 16:9 para YouTube

Não usa gerador de vídeo, Blender nem crédito de render. O desenho é C++ no seu computador. O FFmpeg junta quadro e som.

## Crédito e licença

O método e o motor `rickclips-style-cpp` vêm do curso da **LABS**, de [github.com/paullabs](https://github.com/paullabs), repositório [99phx/RickClips-Style](https://github.com/99phx/RickClips-Style), vídeo [OPUS 5.6 agora cria qualquer ESTILO de VIDEO](https://www.youtube.com/watch?v=bcSQOIU7Jrk).

A licença deles permite usar, modificar e compartilhar de graça, com crédito. Não permite vender o material. O aviso completo está em [vendor/rickclips-style-cpp/LICENSE](vendor/rickclips-style-cpp/LICENSE).

Esta skill **vendoriza** o motor, em vez de pedir um segundo clone. Assim um `git clone` já basta, a correção do GCC 14 já vem aplicada, e o teste de ponta a ponta roda sem passo extra. O motor 16:9 em `vendor/motor-16x9` é uma adaptação desse mesmo motor.

O conteúdo original deste repositório (skill, prompts daqui, scripts e histórias de exemplo) está sob MIT. As partes da LABS continuam sob a licença deles. A fonte Archivo Black segue a SIL OFL 1.1. Detalhes em [NOTICE](NOTICE) e [LICENSE](LICENSE).

Este material é gratuito. Não há plano pago, curso fechado nem arquivo para comprar.

## Requisitos

- Claude Code com modelo Opus (recomendado). Codex e Cursor também leem o [AGENTS.md](AGENTS.md)
- Compilador C++20 (`g++` ou `clang++`)
- FFmpeg
- Python 3, se for usar a narração grátis (`edge-tts`)
- Cerca de 1,5 GB livres durante o render de um Short de 40 segundos
- Internet na hora de gerar a voz TTS

Não precisa de placa de vídeo.

## Instalar em 1 comando

**Linux**

```bash
git clone https://github.com/jonatas-sketch/video-viral-ia.git && cd video-viral-ia && bash scripts/instalar.sh
```

**Mac**

```bash
git clone https://github.com/jonatas-sketch/video-viral-ia.git && cd video-viral-ia && bash scripts/instalar.sh
```

**Windows (pelo WSL)**

No PowerShell, se ainda não tiver o Ubuntu:

```powershell
wsl --install
```

Depois, no terminal do Ubuntu:

```bash
git clone https://github.com/jonatas-sketch/video-viral-ia.git && cd video-viral-ia && bash scripts/instalar.sh
```

O script instala compilador, FFmpeg, Python e `edge-tts`. O Claude Code, o Codex ou o Cursor você instala à parte.

## Como usar

1. Abra o Claude Code (ou Codex / Cursor) na pasta do repositório.
2. Cole o prompt mestre:

```text
Usa a skill video-viral-ia deste repositório. Lê skills/video-viral-ia/SKILL.md e segue o passo a passo até o MP4. Quero um Short 9:16 de uma história real e absurda. Primeiro confere as dependências. Depois me mostra 5 ideias com fonte, eu escolho uma, e só então você escreve o roteiro, gera a narração, monta as cenas, faz a prova em imagem, mixa o áudio e renderiza. Fala comigo em português do Brasil.
```

O texto completo, com as variantes de voz própria, 3 idiomas e versão longa, está em [prompts/mestre.md](prompts/mestre.md).

3. Escolha a história. A IA espera o seu ok nos pontos marcados.
4. No fim, o MP4 fica na pasta do projeto.

Para um teste rápido, peça o modelo `simples` da LABS, que já vem no motor, com um roteiro de 9 segundos.

## Pastas

| Pasta | Conteúdo |
|---|---|
| `skills/video-viral-ia/` | Skill do Claude Code |
| `prompts/` | Prompt mestre e os 15 prompts do curso, com crédito |
| `scripts/` | Instalar, gerar voz, conferir áudio, atalhos do motor |
| `vendor/` | Motor da LABS e a versão 16:9 |
| `exemplos/guerra-das-emas/` | Projeto real de referência, sem mídia pesada |
| `assets/` | GIF e quadro do Short de exemplo |

## Comandos úteis

```bash
scripts/historia.sh verificar
scripts/historia.sh nova projetos/minha-historia
python3 scripts/gerar-voz.py projetos/minha-historia
scripts/historia.sh voz projetos/minha-historia projetos/minha-historia/tts/narracao.mp3
scripts/historia.sh prova projetos/minha-historia A:20,60 B:150
scripts/historia.sh som projetos/minha-historia
scripts/historia.sh rascunho projetos/minha-historia
scripts/historia.sh final projetos/minha-historia
python3 scripts/verificar-audio.py projetos/minha-historia/minha-historia.mp4
```

O nome do MP4 final segue o nome da pasta. Se o render cair, rode o mesmo comando de novo: ele continua de onde parou.

## Voz

O caminho grátis é o `edge-tts`, sem chave. Vozes padrão: `pt-BR-AntonioNeural`, `en-US-ChristopherNeural`, `es-MX-JorgeNeural`.

Se quiser a sua voz, grave falando um pouco mais rápido que o normal, sem pausa longa, e passe o arquivo no comando `voz`.

## Linux e GCC 14

O motor oficial foi testado no Mac. No GCC 14, `N.push_back({})` em `raio.hpp` não compilava. Nesta cópia as duas ocorrências viraram `N.emplace_back()`.

## Exemplo

O projeto [exemplos/guerra-das-emas](exemplos/guerra-das-emas/) mostra uma história trilíngue completa: ema 2D própria, 6 cenas, câmera, som e roteiro. A mídia não vai no git. Para refazer a voz e o render, siga a skill e use o `roteiro.tsv` de cada idioma.

As fontes históricas dessa história estão em `exemplos/guerra-das-emas/fontes.md`. Outras ideias com fonte ficam em `exemplos/fontes/`.
