# Motor 16:9

Esta pasta é uma adaptação do motor RickClips Style C++ da LABS (github.com/paullabs) para quadro horizontal 1920 x 1080.

A licença da LABS continua valendo. O aviso está em LICENSE.

Mudanças principais em relação ao motor 9:16:

- Tamanho do quadro, centro da câmera e vinheta passam a 1920 x 1080
- Legenda na base, com fundo escuro para leitura no YouTube
- Folha de prova em miniaturas 640 x 360
- `raio.hpp` já usa `emplace_back` para o GCC 14

Texturas, transições e fontes são as mesmas do motor 9:16 (atalhos para `../rickclips-style-cpp`).
