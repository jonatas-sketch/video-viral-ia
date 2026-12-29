# Prompt mestre

Cole isto no Claude Code, no Codex ou no Cursor, com a pasta do repositório aberta.

## Short padrão (TTS grátis)

```text
Usa a skill video-viral-ia deste repositório. Lê skills/video-viral-ia/SKILL.md e segue o passo a passo até o MP4.

Quero um Short vertical 9:16 de uma história real e absurda, com narração, legendas palavra por palavra, trilha e efeitos.

1. Confere as dependências com scripts/historia.sh verificar. O que faltar, me explica e só instala com a minha permissão.
2. Me mostra 5 ideias com pelo menos duas fontes cada. Eu escolho uma.
3. Escreve o roteiro em até 90 palavras, com gancho nos 3 primeiros segundos. Espera o meu ok.
4. Gera a narração grátis com scripts/gerar-voz.py, marca o tempo de cada palavra e monta as cenas no motor C++.
5. Me mostra a prova em imagem. Só renderiza o rascunho depois que eu aprovar.
6. Mixa o áudio perto de -14 LUFS, confere o true peak e me entrega o MP4.

Fala comigo em português do Brasil.
```

## Com a minha voz

```text
Usa a skill video-viral-ia. Quero um Short 9:16. Eu vou gravar a narração com a minha voz. Escreve o roteiro, espera eu colocar o áudio na pasta e segue até o MP4. Fala comigo em português do Brasil.
```

## Três idiomas

```text
Usa a skill video-viral-ia. Depois do Short em português aprovado, faz também as versões em inglês e espanhol, com TTS e legendas de cada idioma. Fala comigo em português do Brasil.
```

## Versão longa 16:9

```text
Usa a skill video-viral-ia. Depois do Short aprovado, escreve a versão longa 16:9 da mesma história, de 2 a 4 minutos, e renderiza com scripts/historia-16x9.sh. Fala comigo em português do Brasil.
```
