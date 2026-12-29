// som_longo.hpp : trilha sonora procedural e efeitos sincronizados para os 6 atos (2m59s, 5390 quadros).
#pragma once
#include "tempos.hpp"
#include "historia.hpp"

namespace audio {
inline void som_longo(Mesa& M) {
  M.pancadas = {
    {Q_S3_INVASAO, 4, .35},
    {Q_S4_MINISTRO, 4, .3},
    {Q_S6_TRAVA, 6, .65},
    {Q_S7_BATE, 6, .65},
    {Q_S10_PLACAR + 18, 4, .4}
  };
  M.cam = -11;

  // Efeitos sonoros e ambiencia (M.X)
  auto& X = M.X;
  auto seg = [](double a, double b) { return max(.3, (b - a) / 30.); };
  X.amb(norm(vento(seg(QS1_0, QS4_0), 1)), QS1_0, QS4_0, -28);
  X.amb(norm(vento(seg(QS5_0, QS8_0), 2)), QS5_0, QS8_0, -28);
  X.amb(norm(vento(seg(QS9_0, NQ), 3, 180, 520)), QS9_0, NQ, -25);

  // Grasnidos das emas & impactos chaves
  X(grasnido(.45, 108, 1), 150, -9, .2);
  X(baque(.6, 48, 2), Q_S3_INVASAO, -7);
  for (int i = 0; i < 6; i++) X(grasnido(.34, 105 + 10 * (i % 4), 10 + i), Q_S3_INVASAO + 12 + i * 24, -12, i % 2 ? .4 : -.4);
  X(madeira(240, .35, 4), Q_S4_MINISTRO, -9);
  X(tinido(1650, .45, 5), Q_S6_TRAVA, -10, -.2);
  X(clique(.14, 900, 4800, .012, 6), Q_S6_TRAVA + 2, -9, -.2);
  X(grasnido(.42, 118, 7), Q_S6_TRAVA + 28, -9, .3);
  X(baque(.7, 42, 8), Q_S7_BATE, -6);
  X(madeira(210, .45, 9), Q_S7_BATE + 1, -7);
  X(tinido(950, .5, 10), Q_S7_BATE + 3, -12);
  X(viva(2.2, 11), Q_S8_MEDALHA + 12, -19);
  X(aplauso(2.4, 12), Q_S10_PLACAR + 20, -20);
  X(brilho_({"G5", "C6", "E6", "G6"}), Q_S10_PLACAR + 18, -11, -.2);
  X(grasnido(.45, 112, 13), Q_S10_PLACAR + 24, -9, .3);

  // Musica procedural (15 quadros por batida = 120 BPM)
  auto& m = M.musica(15, 0);

  auto marcha = [&](double b0, int nb, const vector<string>& baixo, double vol = 1.0) {
    for (int i = 0; i < nb; i++) {
      const string& n = baixo[size_t(i) % baixo.size()];
      m.toca("perc", bumbo, b0 + i, {}, 0, como(vol * .85, -16));
      if (i % 2 == 1) m.toca("perc", caixa_, b0 + i, {}, 0, como(vol * .72, -19).sem(i % 7));
      m.toca("sopro", fagote, b0 + i, n, .38, como(vol * .82, -17));
    }
  };

  auto tiros = [&](int qa, int qb, int passo) {
    for (int q = qa; q < qb; q += passo) {
      m.toca("perc", caixa_, m.b(q), {}, 0, como(1.0, -11).sem(q % 11));
      m.toca("perc", bumbo, m.b(q), {}, 0, como(.7, -15));
    }
  };

  // ATO 0: GANCHO (0..645)
  m.rufo(0, 20, -16);
  m.toca("perc", timpano, m.b(18), "D3", 1.2, 1.0, -11);
  marcha(m.b(24), 40, {"D3", "A2", "F3", "A2"}, .82);
  m.mel("sopro", metal_, m.b(30), "D4:.5 F4:.5 A4:1 G4:.5 F4:.5 E4:1 D4:1", como(.9, -18));
  m.mel("dedo", pizz, m.b(240), "D4:.5 A3:.5 F4:.5 A3:.5 G4:.5 F4:.5 E4:.5 D4:.5", como(.9, -17));

  // ATO 1A: CAMPION & DEPRESSAO (645..1056)
  m.ac("cordas", arco, m.b(QS2_0), "D3 A3 F4", 8, como(.8, -19).corte(1400).at(.5).so(.8));
  m.ac("cordas", arco, m.b(QS2_0 + 140), "A2 E3 C#4", 8, como(.8, -19).corte(1300).at(.5).so(.8));
  m.ac("cordas", arco, m.b(QS2_0 + 270), "Bb2 F3 D4", 8, como(.85, -18).corte(1400).at(.5).so(.8));
  m.mel("dedo", pizz, m.b(QS2_0 + 30), "D4:1 F4:1 E4:1 D4:1 A3:1 C4:1 D4:2", como(.8, -18));

  // ATO 1B: INVASAO DAS 20 MIL EMAS (1056..1684)
  m.toca("perc", timpano, m.b(Q_S3_INVASAO), "E3", 1.0, 1.1, -10);
  marcha(m.b(Q_S3_INVASAO + 8), 36, {"E3", "B2", "G3", "B2"}, .95);
  m.mel("sopro", metal_, m.b(Q_S3_INVASAO + 16), "E4:.5 G4:.5 B4:.5 E5:.5 D5:.5 B4:.5 A4:.5 G4:.5", como(.95, -17));
  m.mel("dedo", pizz, m.b(1430), "E4:.25 G4:.25 B4:.25 E5:.25 B4:.25 G4:.25 E4:.5", como(.9, -16));

  // ATO 2: MINISTRO & PROPAGANDA (1684..2460)
  marcha(m.b(QS4_0 + 12), 50, {"C3", "G2", "C3", "G2"}, .85);
  m.mel("sopro", metal_, m.b(Q_S4_MINISTRO), "C4:.5 E4:.5 G4:1 C5:1 G4:.5 E4:.5 G4:1", como(1.0, -16));
  m.mel("sopro", assobio, m.b(2100), "G5:.5 E5:.5 C5:.5 E5:.5 G5:1 C6:1", como(.85, -21));
  m.prato(Q_S4_MINISTRO, 1.2, .01, -16);

  // ATO 3A: EMBOSCADA 1 (2460..2949)
  marcha(m.b(QS5_0 + 8), 30, {"A2", "E2", "A2", "E2"}, .88);
  tiros(Q_S5_FOGO, Q_S5_ZIG + 60, 9);
  m.mel("dedo", pizz, m.b(Q_S5_ZIG), "A4:.25 C5:.25 E5:.25 C5:.25 B4:.25 D5:.25 F5:.25 D5:.25 A4:.5", como(1.0, -15));

  // ATO 3B: EMBOSCADA 2 & TRAVA! (2949..3467)
  m.ac("cordas", arco, m.b(QS6_0 + 10), "D3 A3 F4", 12, como(.8, -19).corte(1400).at(.4).so(.6));
  tiros(Q_S6_FOGO, Q_S6_TRAVA - 2, 10);
  m.mudo.push_back({Q_S6_TRAVA, Q_S6_TRAVA + 18});
  m.mel("sopro", fagote, m.b(Q_S6_TRAVA + 18), "E3:.5 D#3:.5 D3:.5 C#3:1.2", como(1.1, -12));
  m.mel("dedo", pizz, m.b(Q_S6_TRAVA + 65), "G4:.25 A4:.25 B4:.25 C5:.25 G4:.5", como(.95, -15));

  // ATO 3C: CAMINHAO & CRASH! (3467..3913)
  marcha(m.b(QS7_0 + 6), 26, {"G2", "D3", "G2", "D3"}, .95);
  tiros(Q_S7_FOGO, Q_S7_BATE - 10, 8);
  m.toca("perc", timpano, m.b(Q_S7_BATE), "C3", 1.2, 1.3, -8);
  m.prato(Q_S7_BATE, 1.4, .01, -12);
  m.mel("sopro", fagote, m.b(Q_S7_BATE + 16), "F3:.5 E3:.5 D3:.5 C3:1", como(1.0, -13));

  // ATO 4A: PARLAMENTO & RETIRADA (3913..4558)
  m.mel("dedo", pizz, m.b(QS8_0 + 18), "C4:.5 E4:.5 G4:.5 E4:.5 F4:.5 A4:.5 G4:1", como(.95, -16));
  m.mel("sopro", fagote, m.b(Q_S8_MEDALHA), "G3:.5 C4:.5 E4:.5 G4:1", como(.95, -15));
  m.toca("perc", timpano, m.b(Q_S8_RECUA), "A2", 1.0, 1.0, -12);
  m.ac("cordas", arco, m.b(Q_S8_RECUA + 10), "A2 E3 C4", 14, como(.85, -18).corte(1500).at(.4).so(.7));

  // ATO 4B: SOLUCAO REAL (4558..4868)
  m.ac("cordas", arco, m.b(QS9_0 + 10), "F3 C4 A4", 10, como(.85, -18).corte(1800).at(.4).so(.7));
  m.mel("dedo", pizz, m.b(QS9_0 + 25), "F4:.5 A4:.5 C5:.5 A4:.5 G4:.5 B4:.5 C5:1", como(.9, -16));

  // ATO 5: FECHAMENTO EPICO & PLACAR FINAL (4868..5390)
  m.ac("cordas", arco, m.b(QS10_0 + 10), "C3 G3 E4", 14, como(.9, -17).corte(1900).at(.5).so(.8));
  m.rufo(Q_S10_PLACAR - 10, Q_S10_PLACAR + 16, -15);
  m.ac("sopro", metal_, m.b(Q_S10_PLACAR + 18), "C4 E4 G4 C5 E5", 1.4, como(1.2, -13));
  m.prato(Q_S10_PLACAR + 18, 1.8, .01, -13);
  m.toca("perc", timpano, m.b(Q_S10_PLACAR + 18), "C3", 1.2, 1.2, -9);
  m.mel("sopro", fagote, m.b(Q_S10_PLACAR + 36), "G3:.25 C3:.75", como(1.1, -12));
  m.mel("sopro", metal_, m.b(Q_S10_PLACAR + 52), "G4:.25 G4:.25 C5:.5 E5:.5 G5:1.5", como(1.0, -14));
  m.toca("perc", bumbo, m.b(NQ - 35), {}, 0, como(1.2, -10));
  m.prato(NQ - 35, 1.2, .01, -15);
}
} // namespace audio
