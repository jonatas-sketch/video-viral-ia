// A Guerra das Emas (Australia, 1932). So os quadros e os textos mudam de um idioma para o outro:
//   idioma.hpp             quadros da narracao e textos na tela, deste idioma
//   ../base/               o que e comum: plano (camera), lugares (cenario), personagens, ema e som
// Mudou algo em ../base? Rode  touch historia.cpp  antes do historia.sh, porque ele so olha esta pasta.
#include "historia.hpp"
#include "idioma.hpp"
#include "../base/plano.hpp"
#include "../base/som.hpp"
Historia historia() {
  elenco_da_guerra();   // major, soldado, soldado2, fazendeiro e fazendeira entram no EL()
  return {.nq = NQ, .clipes = cenas(), .emendas = trocas(), .som = audio::som};
}
