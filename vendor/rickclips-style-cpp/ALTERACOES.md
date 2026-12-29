# Alterações nesta cópia

Motor original: RickClips Style C++, LABS (github.com/paullabs)
https://github.com/99phx/RickClips-Style

A licença original está em LICENSE, nesta pasta. Não retire esse aviso.

Mudanças feitas para esta skill gratuita:

1. Em `cpp/raio.hpp`, as duas ocorrências de `N.push_back({});` viraram `N.emplace_back();`, para compilar no GCC 14.
2. Em `historia.sh`, o compilador também olha `../base` quando essa pasta existe, para projetos com arquivos compartilhados.

O restante do motor permanece o da LABS.
