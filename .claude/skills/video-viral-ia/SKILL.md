---
name: video-viral-ia
description: Cria Shorts 9:16 de histórias reais e absurdas, do zero até o MP4, com narração, legendas palavra por palavra, trilha e efeitos. Usa o motor C++ da LABS (rickclips-style-cpp), FFmpeg e TTS grátis. Também cobre 3 idiomas (PT, EN, ES) e versão longa 16:9. Use quando a pessoa pedir um vídeo viral de história, um Short animado, bonequinho 2D em cenário 3D, estilo Ricks Clips, ou para renderizar e corrigir uma cena.
---

# video-viral-ia

`RAIZ` é a pasta deste repositório. `SKILL_LABS` é `RAIZ/vendor/rickclips-style-cpp`. O comando do Short é `RAIZ/scripts/historia.sh`. O da versão longa é `RAIZ/scripts/historia-16x9.sh`.

Fale com a pessoa em português do Brasil, tom informal e claro. Sem travessão.

O motor, o traço, a legenda e a luz vêm da LABS (github.com/paullabs). Não mude o motor sem a pessoa pedir. O seu trabalho é história, lugares, gestos, câmera e o acabamento.

Leia antes de desenhar:

- `vendor/rickclips-style-cpp/referencias/PADRAO.md`
- `vendor/rickclips-style-cpp/referencias/PECAS.md`
- `vendor/rickclips-style-cpp/referencias/ROTEIRO.md`
- `docs/movimento.md`

Mostre o resultado e espere o "pode" nos passos com ✋.

## 1. Dependências

Rode `scripts/historia.sh verificar`. O atalho escolhe `g++` quando `c++` existe mas não consegue linkar.

Precisa de compilador C++20 e FFmpeg. Para TTS grátis, Python 3 e `edge-tts`.

Se faltar algo, diga o que é, que é grátis, e peça licença antes de instalar. No Linux e no Mac: `bash scripts/instalar.sh`. No Windows, o mesmo script dentro do WSL.

Não peça chave de API para a narração padrão.

## 2. Tema e fatos ✋

Se a pessoa não trouxe história, ache 5 histórias reais e absurdas. Uma de cada vez, com pelo menos duas fontes. Confira nome, data e número.

Guarde as fontes em `fontes.md` dentro do projeto. O que não confirmar, corte.

Só história verdadeira entra como verdade. Não copie roteiro, personagem, quadro nem áudio de outro canal.

Ideias com fonte já conferida estão em `exemplos/fontes/` e em `exemplos/guerra-das-emas/fontes.md`.

## 3. Roteiro ✋

Até 90 palavras, uns 35 a 40 segundos, fala rápida (200 a 230 palavras por minuto).

Molde:

1. Absurdo na primeira frase, imagem concreta, sem enrolar. O gancho cabe nos 3 primeiros segundos.
2. Lugar e ano.
3. Ninguém acredita.
4. O problema cresce.
5. Virada ("Só que...") perto da metade.
6. O porquê, simples e visual.
7. Final surpresa. O vídeo acaba seco, sem pedido de inscrição.

Cada frase precisa virar imagem. Número só se der para ver.

Grave o texto em `roteiro.tsv`, uma frase por linha.

Mostre o roteiro e espere o ok. Editar texto agora é barato.

## 4. Projeto

```bash
scripts/historia.sh nova projetos/NOME
```

O modelo `simples` é o melhor ponto de partida. `otis` e `emus` servem para copiar gesto, objeto ou câmera.

Edite nesta ordem: `roteiro.tsv`, `plano.hpp`, `lugares.hpp`, `personagens.hpp`, `som.hpp`.

Se o include sair da pasta (`../base/`), rode `touch historia.cpp` depois de mudar a base. O atalho deste repo já recompila quando `../base` muda.

## 5. Narração ✋

Dois caminhos.

**Grátis, TTS.** Padrão quando a pessoa não quer gravar:

```bash
python3 scripts/gerar-voz.py projetos/NOME --idioma pt
scripts/historia.sh voz projetos/NOME projetos/NOME/tts/narracao.mp3
```

Vozes padrão: `pt-BR-AntonioNeural`, `en-US-ChristopherNeural`, `es-MX-JorgeNeural`. Taxa padrão `+15%`.

**Voz própria.** Peça para gravar um pouco mais rápido que o normal, sem pausa longa. Depois:

```bash
scripts/historia.sh voz projetos/NOME gravacao.m4a
```

O comando `voz` trata o áudio, marca o quadro de cada palavra e escreve `som/voz.wav`, `som/tempo.json` e `som/legendas.tsv`. Anote o `NQ` que ele devolver e coloque no `plano.hpp`.

Legenda: 1 a 4 palavras por vez, centro da tela, linha de base perto de y = 1376 no Short.

Não use serviço pago a menos que a pessoa peça e já tenha a chave. Mesmo assim, o MP3 pronto entra no mesmo comando `voz`.

## 6. Cenas, personagens, câmera

Uma ideia por cena, 2 a 5 segundos. No gancho, cortes perto de 1,2 s ajudam.

Personagem é desenho 2D dentro de cenário 3D. Nunca modele o boneco em 3D.

A câmera nunca para. `scripts/historia.sh medir PASTA` acusa trecho parado. O movimento chega na palavra importante. Curvas em `docs/movimento.md`.

Troca de cena: um objeto passa rente à lente (`EMENDAS`).

Protagonista com uma cor que não existe no fundo. Pé no chão. Sombra de contato. Algo vivo em toda cena. Três camadas: perto da lente, ação no meio, paisagem ao fundo.

O exemplo completo está em `exemplos/guerra-das-emas/`.

## 7. Prova em imagem ✋

```bash
scripts/historia.sh prova projetos/NOME A:20,60 B:150
```

Abra `prova.jpg`. Peça também o quadro de cada troca de cena.

Confira:

- Dá para entender a cena sem som, no celular?
- A cabeça está longe da borda de cima e da legenda?
- Tem algo perto da lente, algo no meio e algo longe?
- A mão encosta no objeto? Os pés estão no chão?
- A câmera veio de outro ângulo? O letreiro está inteiro?

Corrija e repita. Prova leva segundos. Filme inteiro leva muito mais.

No máximo duas rodadas de crítica visual antes do rascunho.

## 8. Som, rascunho e final

```bash
scripts/historia.sh medir projetos/NOME
scripts/historia.sh som projetos/NOME
scripts/historia.sh rascunho projetos/NOME
```

`som` gera música e efeitos por código, abaixa a trilha quando há fala e deixa o mix perto de -14 LUFS.

Assista o rascunho em folhas de quadros, com atenção nas trocas.

Quando a pessoa aprovar:

```bash
scripts/historia.sh final projetos/NOME
```

Errou uma cena? `--so B` refaz só ela. Render longo: rode em segundo plano. Se cair, o mesmo comando continua.

Para deixar núcleos livres: `NUCLEOS=6 scripts/historia.sh final projetos/NOME`.

## 9. Conferir áudio e quadros

```bash
python3 scripts/verificar-audio.py CAMINHO/DO/VIDEO.mp4
```

Alvo: perto de -14 LUFS, true peak abaixo de -1 dBTP. Se sair fora, `python3 scripts/normalizar.py entrada saida` e meça de novo.

Extraia alguns quadros com FFmpeg e olhe legenda, corte e se a boca mexe na fala.

O MP4 final é 1080 x 1920, 30 fps, H.264 + AAC.

## 10. Três idiomas (opcional)

1. Feche o Short em português.
2. `scripts/preparar-i18n.sh projetos/NOME`
3. Traduza `roteiro.tsv` em `projetos/NOME-en` e `projetos/NOME-es`.
4. Gere a voz de cada idioma e rode `voz`.
5. Recalcule os quadros do `plano.hpp` com o `tempo.json` novo. Câmera, gesto e efeito caem na palavra, não no relógio antigo.
6. `medir`, `som`, `prova`, `rascunho`, `final` em cada pasta.

O exemplo trilíngue com `idioma.hpp` compartilhado está em `exemplos/guerra-das-emas/`.

## 11. Versão longa 16:9 (opcional)

Só depois do Short aprovado.

- Roteiro de 2 a 4 minutos, com atos, microganchos e fatos conferidos. Modelo: `exemplos/guerra-das-emas-longo/roteiro-estruturado.md`
- Motor: `scripts/historia-16x9.sh` (quadro 1920 x 1080, legenda na base)
- Cenas mais largas, câmera horizontal, texto longe da borda
- Mesmo fluxo: voz, prova, som, rascunho, final, conferência de áudio

Não estique o Short. Reescreva para o tempo longo.

## Regras que não mudam

- Mostre antes de explicar.
- Expressão troca seco e exagerada. A tela é pequena.
- Olho primeiro, cabeça depois.
- Efeito sonoro cai no quadro da ação que aparece.
- Uma letra só do começo ao fim. Sem a Rockwell do Mac, entra a Archivo Black do motor.
- Termine o filme no computador em que começou.
- Não venda este material. Crédito da LABS: github.com/paullabs.

## Quando algo sai errado

| Sinal | O que fazer |
|---|---|
| Não compilou | Leia `PASTA/_obra/erro.txt`. Corrija a história, não o motor |
| Câmera quase parada | Aproxime as chaves no `plano.hpp` e rode `medir` de novo |
| Filme mudo | Falta `som/mix.wav`. Rode `som` antes do render |
| TTS falhou | Confira internet e `python3 -m pip install --user edge-tts` |
| GCC 14 e `push_back` | Esta cópia já usa `emplace_back` em `raio.hpp` |
| Falta disco | Depois de aprovado, apague `PASTA/_obra` |
