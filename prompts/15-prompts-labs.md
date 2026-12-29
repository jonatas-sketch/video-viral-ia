# Os 15 prompts do curso da LABS

Estes 15 prompts vêm do vídeo da LABS e do repositório oficial:

- Vídeo: https://www.youtube.com/watch?v=bcSQOIU7Jrk
- Repositório: https://github.com/99phx/RickClips-Style
- Página com botão de copiar: https://paullabs.github.io/historias-em-codigo/
- Crédito: github.com/paullabs

A licença da LABS está em `vendor/rickclips-style-cpp/LICENSE`. Pode usar e compartilhar de graça, com crédito. Não pode vender.

Eles descrevem o caminho do zero: a IA escreve o desenho em C++ sem a skill pronta. Para sair direto com o visual já medido, use `prompts/mestre.md` e `skills/video-viral-ia/SKILL.md`.

O texto dos 15 prompts abaixo é o do material oficial, na ordem do vídeo.

## Passo 1: Preparar o computador

**1. Preparar o computador**

```text
Verifica se o meu computador tem um compilador de C++ e o FFmpeg. Se não tiver, instala para mim e faz um teste.
```

## Passo 2: Copiar o estilo

**2. Medir o estilo**

```text
Extraia os quadros desse vídeo com o FFmpeg. Analisa as cores, os traços, a luz, a câmera e o tempo de cada corte. Me entrega tudo em números e salva em um arquivo chamado estilo.
```

Antes, coloque três vídeos do canal de referência dentro da pasta. No lugar de "desse vídeo", você pode dizer o nome do arquivo.

## Passo 3: Acertar o traço

**3. Um quadro só**

```text
Seguindo o arquivo estilo, desenha um quadro em C++, com personagens e cenários originais. Coloca lado a lado com o quadro da referência e me fala o que está diferente.
```

Para luz de desenho animado, acrescente: usa toon shading.

**4. Guardar o visual**

```text
Aprovado. Salva esse visual e cria uma biblioteca com cada personagem e cada objeto num arquivo separado.
```

## Passo 4: Dar expressão

**5. Expressões**

```text
Crie a ficha do personagem, de frente e de três quartos. Faz 6 expressões: neutro, feliz, bravo, assustado, triste, desconfiado. Deixa o olho, a sobrancelha e a boca em peças separadas.
```

Para cada movimento de rosto: muda a expressão com efeito bounce.

## Passo 5: Escrever a história

**6. Achar a história**

```text
Acha 10 histórias reais absurdas do Brasil. Manda a fonte, uma de cada vez. A que eu escolher, a gente vai escrever em até 90 palavras: com um absurdo na primeira frase, lugar e ano, problema crescendo, virada e final surpresa.
```

**7. Virar cena**

```text
Divide esse roteiro em cenas de 2 a 3 segundos. Para cada uma, me fala o que aparece, a expressão do personagem e o movimento da câmera.
```

## Passo 6: Gravar a voz

**8. Tempo da voz**

```text
Transcreve esse áudio e marca o segundo de cada palavra.
```

Nesta skill, o caminho grátis é `python3 scripts/gerar-voz.py`. A voz própria continua valendo: grave e passe o arquivo no comando `voz`.

## Passo 7: Animar o rascunho

**9. Rascunho**

```text
Montar as cenas em C++, no tempo do áudio, usando a biblioteca. Me entrega um rascunho com a metade do tamanho.
```

**10. Movimento**

```text
Claude, aprenda a movimentação de câmera contínua com esse gráfico aqui: https://paullabs.github.io/historias-em-codigo/movimento.md
```

A cópia local do guia está em `docs/movimento.md`.

**11. Crítica**

```text
Olha os quadros, dá zoom e corrige o que está mais feio. Depois chama outro agente para criticar como um diretor de animação bem chato. Faça no máximo duas rodadas.
```

**12. Vários agentes**

```text
Faça uma tarefa multiagentes para avaliar a qualidade desse rascunho desse vídeo.
```

## Passo 8: Renderizar

**13. Renderizar rápido**

```text
Compila no modo otimizado, usa todos os núcleos do processador e renderiza cada cena num arquivo separado.
```

**14. Vídeo final**

```text
Renderiza na vertical em 1080 por 1920, com 24 FPS. Cria os efeitos sonoros e a música por código, com a música bem mais baixa do que a minha voz. Evite utilizar efeitos sonoros genéricos, tem que parecer mais natural.
```

Na skill pronta, o padrão do motor é 1080 x 1920 a 30 fps, com mix perto de -14 LUFS.

## Passo 9: Criar a sua skill

**15. Criar a skill**

```text
/skill-creator Transforma tudo o que a gente fez numa skill: o estilo, a biblioteca, as expressões, as regras, os movimentos, a estrutura da história, as correções que eu pedi.
```
