# Linux e GCC 14

O repositório oficial da LABS foi testado no Mac (Clang). No GCC 14, `cpp/raio.hpp` não compilava por causa de `N.push_back({});` em structs com vetores SIMD.

Nesta cópia as duas ocorrências já são `N.emplace_back();`.

Se você atualizar o motor a partir do repositório oficial, reaplique essa troca antes de compilar.
