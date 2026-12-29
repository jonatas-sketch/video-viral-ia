// som.hpp : a trilha e os efeitos da Guerra das Emas. 120 batidas por minuto (15 quadros por batida).
// Tudo sai das constantes do idioma.hpp: a mesma partitura estica ou encolhe com a narracao de cada idioma.
#pragma once
#include <som.hpp>   // o motor de som, da pasta cpp/ da skill
namespace audio {
/// patas correndo entre dois quadros
inline void bando(Efeitos& X, double q0, double q1, double g, double pas = 3, int sem = 0) { Sorte r(uint64_t(sem) + 900); for (double q = q0; q < q1; q += pas * r.entre(.7, 1.3)) { Som p = passo(int(q * 7) % 50, r.entre(105, 165)); double v = g + r.entre(-4, 1); X(p, q, v, r.entre(-.6, .6), -20); } }
inline void efeitos_da_guerra(Efeitos& X) {
  auto em = [](int a, int b, double u) { return a + (b - a) * u; }; auto seg = [](double a, double b) { return max(.3, (b - a) / 30); };
  // o lugar de cada cena
  X.amb(norm(vento(seg(QA0, QC0), 1)), QA0, QC0, -27); X.amb(cigarra(seg(QA0, QC0), 3), QA0, QC0, -38); X.amb(norm(vento(seg(QC0, QE0), 2)), QC0, QE0, -28); X.amb(cigarra(seg(QC0, QD0), 5), QC0, QD0, -39); X.amb(norm(vento(seg(QF0, NQ), 6, 180, 520)), QF0, NQ, -22);
  // A: a ema grita, o soldado larga o fuzil
  const double a = em(QA0, QA1, .42); X(grasnido(.5, 100, 1), a, -7, -.2); X(pop(420, 980), a + 1, -12, .3); X(espanto(.6, 2), a + 4, -20, .3); X(madeira(320, .2, 2), a + 24, -13, .3); X(baque(.3, 70, 3), a + 24, -14, .3); X(grasnido(.3, 122, 2), em(QA0, QA1, .91), -12, -.2); X(pop(500, 1300), em(QA0, QA1, .13), -14);
  for (int i = 0; i < 9; i++) X(madeira(640 + 40 * (i % 3), .09, i), a + 30 + i * 4, -19, .3);   // joelhos batendo
  // B: vinte mil emas
  const int N = Q_B_20MIL; X(pop(420, 1000), Q_B_ANO, -13); X(baque(.6, 45, 4), N, -6); X(pop(500, 1300), N + 1, -13); bando(X, N - 30, N, -22, 3, 1); bando(X, N, QB1 + 4, -15, 2.1, 2); X(capim(seg(N, QB1 - 10), 3), N, -17); X(espanto(.7, 5), N + 2, -17, .1);
  for (int i = 0; i < 6; i++) X(grasnido(.34, 108 + 9 * (i % 4), 10 + i), N + 6 + i * 16, -12 - (i % 3), i % 2 ? .45 : -.45); for (int i = 0; i < 3; i++) X(estalo(600, 1400, .05), N + 28 + i * 14, -17, -.4); X(passa(.7, .4, 300, 1500, .7, 3), em(QB0, QB1, .60), -13);
  // C: marcha, armas no chao, caixotes
  for (int i = 0; em(QC0, QC1, .06) + i * 7.5 < em(QC0, QC1, .53); i++) X(passo(i, 105), em(QC0, QC1, .06) + i * 7.5, -17 + min(5., i * .5), i % 2 ? -.2 : .2);
  for (auto& k : {pair<int, double>{Q_C_LEWIS, -.45}, {Q_C_LEWIS + 8, .45}}) { X(baque(.5, 50, k.first), k.first, -6, k.second); X(tinido(1700, .5, k.first), k.first, -15, k.second); X(clique(.12, 900, 5000, .012, k.first), k.first + 6, -13, k.second); }
  for (int i = 0; i < 10; i++) X(madeira(240 + 25 * (i % 4), .3, i), Q_C_10MIL + i * 2, -11 + i % 3, -.6 + .13 * i); X(baque(.7, 45, 9), Q_C_10MIL + 2, -8); X(viva(seg(Q_C_10MIL, QC1), 3), Q_C_LEWIS + 14, -21, .4);
  // D: a disparada
  const int V = Q_D_50KMH; for (double u : {.05, .14}) X(grasnido(.25, 140, int(u * 100)), em(QD0, QD1, u), -19, u > .1 ? .4 : -.4); X(grasnido(.4, 104, 21), V - 24, -9); bando(X, V - 26, QD1 + 4, -12, 1.7, 4); X.amb(norm(rolar(seg(V - 24, QD1), 4, 50, 200)), V - 24, QD1, -20); X(baque(.6, 45, 6), V, -7); X(passa(.6, .4, 400, 2600, .8, 6), V - 8, -9, -.5); X(passa(.6, .4, 400, 2600, .8, 7), V + 4, -9, .5); X(passa(.7, .5, 300, 2000, .8, 8), V + 34, -12, -.4); X(espanto(.7, 7), V + 8, -16); X(grasnido(.3, 128, 23), V + 28, -12, .5); X(grasnido(.3, 118, 24), V + 50, -13, -.5);
  // E: caminhao, trava, tiros ao vento
  const int T = Q_E_TRAVA, Y = Q_E_TIRO; X(motor(seg(QE0, QE1), 28, 2, {22, 30, 36, 32, 40, 34, 42, 34}), QE0, -16, .1, -24); X(rolar(seg(QE0, QE1), 3, 60, 260), QE0, -20); bando(X, QE0, QE1, -18, 2.6, 7); for (int i = 0; QE0 + 6 + i * 24 < QE1; i++) { X(roda(i), QE0 + 6 + i * 24, -17, .1); X(madeira(210, .25, i), QE0 + 8 + i * 24, -19); }
  int i = 0; for (int k = QE0 - 4; k < T - 1; k += 6, i++) { X(tiro(i), k, -8, -.25); X(zunido(.3, 1800, 3800, i), k + 3, -21, -.6); }
  X(estalo(700, 300, .08), T, -6); X(tinido(1500, .3, 3), T + 1, -7); X(clique(.12, 700, 6000, .012, 3), T, -6); X(baque(.4, 80, 12), T, -8); X(tinido(1150, .3, 4), T + 8, -10); X(tinido(900, .3, 5), T + 15, -12); X(vapor(1.1, 5, .05, .35), T + 2, -13); X(boing(.5), T + 6, -13); for (double k : {24., 30., 36.}) X(clique(.1, 900, 5000, .012, int(k)), T + k, -9, -.2);
  X(baque(.5, 48, 14), T + 42, -8); X(madeira(190, .35, 9), T + 43, -9); X(risada(.9, 3), T + 50, -17, -.3); X(grasnido(.35, 134, 31), T + 26, -11, -.4); X(grasnido(.35, 120, 32), T + 58, -11, -.2);
  i = 0; for (int k = Y; k < QE1 + 2; k += 5, i++) { X(tiro(i + 20), k, -9, -.2); X(zunido(.3, 1600 + 200 * (i % 4), 3800, i), k + 3, -17, i % 2 ? .6 : -.6); } X(assobio_cai(.7, 1000, 280), Y + 20, -18, -.3);
  // F: retirada e placar
  const int R = Q_F_RECUO, P = Q_F_PLACAR; X(gemido(.7, 92, 1.2, 3), QF0 + 14, -17, -.2); for (i = 0; R - 10 + i * 13 < P + 14; i++) X(passo(i, 120), R - 10 + i * 13, -19 - i * .4, -.3); X(grasnido(.5, 98, 41), P - 14, -13, .3);
  X(passa(.4, .5, 300, 1200, .6, 9), P - 1, -14); X(madeira(230, .4, 6), P + 6, -8); X(tinido(700, .4, 8), P + 7, -17);
  X(brilho_({"G5", "C6", "E6", "G6"}), P + 23, -11, -.3); X(baque(.6, 48, 15), P + 23, -7, -.2); X(viva(2.6, 5), P + 24, -17); X(aplauso(2.9, 2), P + 26, -21); X(grasnido(.45, 112, 42), P + 24, -9, .3); X(baque(.6, 44, 16), P + 44, -8, .3); X(grasnido(.35, 130, 43), P + 46, -11, .4); X(grasnido(.35, 142, 44), P + 60, -13, -.4); X(grasnido(.45, 104, 45), P + 84, -11, .2);
}
inline void som(Mesa& M) {
  const int N = Q_B_20MIL, L = Q_C_LEWIS, V = Q_D_50KMH, T = Q_E_TRAVA, Y = Q_E_TIRO, R = Q_F_RECUO, P = Q_F_PLACAR;
  M.pancadas = {{N, 4, .3}, {L, 4, .4}, {L + 8, 4, .4}, {V, 4, .4}, {T, 6, .6}, {P + 23, 4, .4}}; M.cam = -10; efeitos_da_guerra(M.X);
  auto& m = M.musica(15, 0); typedef pair<const char*, const char*> Ac; const Ac C_{"C3", "E4 G4 C5"}, F_{"F2", "F4 A4 C5"}, G_{"G2", "F4 G4 B4"}, Am{"A2", "E4 A4 C5"};
  auto bat = [&](double b, double q) { return max(1, int(std::floor(m.b(q) - b + .05))); };   // quantas batidas cabem ate o quadro q
  auto marcha = [&](double b0, int nb, vector<Ac> CH, double g = 0, bool caixa = true) {
    for (int i = 0; i < nb; i++) { auto& c = CH[size_t(i / 4) % CH.size()]; int r = mid(c.first), k = (r > 47 ? r - 12 : r) + (i % 2 ? 7 : 0); double b = b0 + i; m.toca("sopro", fagote, b, k, .5, como(1, -10 + g, 0, -18)); m.toca("baixo", baixo, b, k, .6, como(.9, -13 + g, 0, -26)); m.ac("dedo", pizz, b + .5, c.second, .3, como(.8, -17 + g, .2)); m.toca("perc", bumbo, b, {}, 0, como(i % 2 ? .55 : .9, -14 + g, 0, -24));
      if (caixa) for (auto& x : vector<pair<double, double>>{{0, .8}, {.5, .5}, {.75, .42}}) m.toca("perc", caixa_, b + x.first, {}, 0, como(x.second, -18 + g, .12, -18).sem(int(i * 4 + x.first * 4) % 5)); else m.toca("perc", bloco, b + .5, {}, 0, como(.6, -20 + g, .25).sem(i % 4)); }
  };
  // A: marchinha ironica, assobiada
  double b = 0; marcha(b, bat(b, QB0), {C_, G_, C_}, 0, false); m.mel("sopro", assobio, b, "G4:.5! G4:.25 G4:.25 C5:1! E5:.5 C5:.5 G5:1! F5:.5 D5:.5 B4:.5 D5:.5 G5:1!", como(1, -18, .15, -10));
  // B: roca em paz no banjo, depois as patas chegando
  b = m.bi(QB0); { int n = bat(b, N - 4); for (int i = 0; i < n; i++) { const Ac& c = i % 4 < 2 ? F_ : C_; int r = mid(c.first); m.toca("baixo", baixo, b + i, r > 47 ? r - 12 : r, .6, .8, -14); m.ac("dedo", banjo, b + i + .5, c.second, .3, como(.8, -18, -.25)); } } m.mel("dedo", pizz, b, "A4:.5 C5:.5 F5:.5 C5:.5 E5:.5 C5:.5 G4:.5 C5:.5", como(1, -12, .2)); m.rufo(N - 26, N, -18);
  b = m.b(N); { const char* B[] = {"A2", "A2", "C3", "A2", "D3", "A2", "D#3", "E3"}; int n = 2 * bat(b, QC0); for (int i = 0; i < n; i++) { m.toca("cordas", arco, b + i * .5, B[i % 8], .3, como(.75 + .02 * i, -12, -.2).corte(1600).at(.012).so(.05)); if (i % 4 == 0) m.toca("perc", timpano, b + i * .5, "A1", 1.2, .8, -12); if (i % 2) m.toca("perc", ganza, b + i * .5, {}, 0, como(.8, -21).sem(i % 4)); } } m.mel("sopro", fagote, b, "A3:1 C4:.5 D#4:.5 E4:1.5 D#4:.5 D4:.5 C4:.5 B3:.5 E3:1", como(1, -12)); m.mel("sopro", metal_, b, "A3+E4:.5! -:3.5 A3+D#4:.5!", como(1, -15));
  // C: o exercito, grave e tenso; as armas caem com acorde
  b = m.bi(QC0); { int n = bat(b, L); for (int i = 0; i < n; i++) { m.toca("cordas", arco, b + i, i % 4 == 3 ? "G2" : "A2", .7, como(.7 + .03 * i, -12, -.2).corte(1300).at(.03).so(.1)); m.toca("perc", timpano, b + i, i % 2 ? "E2" : "A1", .8, .5 + .05 * i, -14); for (double x : {0., .5, .75}) m.toca("perc", caixa_, b + i + x, {}, 0, como(x ? .45 : .8, -17, .12).sem(int(i * 4 + x * 4) % 5)); } } m.mel("sopro", metal_, b + 1, "A3:.75! A3:.25 C4:.5 E4:1! D4:.5 C4:.5 B3:.5 A3:1 E4:.5!", como(1, -14, .2, -10));
  for (int i = 0; i < 2; i++) { m.ac("sopro", metal_, m.b(L + i * 8), i ? "C4 E4 G4 C5" : "G3 B3 D4 G4", i ? .9 : .4, como(1, -14)); m.toca("perc", bumbo, m.b(L + i * 8), {}, 0, 1., -9); }
  b = m.b(Q_C_10MIL); m.mel("sopro", metal_, b, "C5:.5! E5:.25 E5:.25 G5:.5! C5:.5", como(1, -14, .2)); m.ac("dedo", pizz, b, "C4 E4 G4", .4, como(1, -13)); m.prato(Q_C_10MIL, .8, .01, -19);
  // D: silencio que coca, e o galope que so para quando a arma trava
  b = m.bi(QD0); m.mel("dedo", pizz, b, "C4:.5 D#4:.5 C4:.5 F#4:.5 C4:.5 D#4:.5", como(.9, -13, .15)); m.rufo(QD0 + 20, V - 24, -21);
  b = m.b(V - 24); { const Ac W[] = {Am, Am, F_, G_, Am, Am, F_, G_, Am, G_}; int n = bat(b, T); for (int i = 0; i < n; i++) { const Ac& c = W[i % 10]; int r = mid(c.first); m.toca("baixo", baixo, b + i, r < 48 ? r : r - 12, .5, 1.1, -9); m.ac("dedo", banjo, b + i + .5, c.second, .3, como(.9, -14, -.25)); const double F[] = {1, .4, .7, .6}; for (int k = 0; k < 4; k++) { m.toca("perc", vassoura, b + i + k * .25, {}, 0, como(F[k], -14, .2).sem(k)); m.toca("cordas", arco, b + i + k * .25, c.first, .15, como(.6 + .3 * (k == 0), -15, -.2).corte(2200).at(.01).so(.04)); } m.toca("perc", caixa_, b + i + .5, {}, 0, como(.9, -16).sem(i % 5)); m.toca("perc", bumbo, b + i, {}, 0, .9, -12); } }
  m.mel("sopro", assobio, b, "A5:.25! A5:.25 A5:.5 E5:.5! A5:.25 B5:.25 C6:.5 A5:.5 F5:.25 A5:.25 C6:.5 B5:.5! G5:.5 A5:.25 A5:.25 A5:.5 E5:.5! A5:.25 B5:.25 C6:.5 A5:.5", como(1, -18, .15, -12));
  // E: a musica engasga junto com a arma
  m.mudo.push_back({T + 1, T + 20}); b = m.b(T + 22); m.mel("sopro", fagote, b, "E3:.5 D#3:.5 D3:.5 C#3:1", como(1, -10)); m.mel("dedo", pizz, b + 2.5, "C4:.25 -:.25 C4:.25 -:.25 G3:.5", como(1, -11, .2));
  b = m.b(Y); { int n = bat(b, QF0); for (int i = 0; i < n * 2; i++) { m.toca("cordas", arco, b + i * .5, i % 2 ? "D#3" : "A2", .27, como(1, -11, -.2).corte(2200).at(.01).so(.05)); m.toca("perc", caixa_, b + i * .5, {}, 0, como(.8, -16).sem(i % 5)); } } m.mel("sopro", metal_, b, "A3+E4:.5! D#4:.25 D4:.25 C#4:.5 C4:.5", como(1, -14));
  // F: retirada
  b = m.b(QF0 + 8); m.mel("sopro", metal_, b, "G4:.75 G4:.25 C5:1.5! G4:.5 D#5:1.5 D5:.5 C5:1", como(.9, -16, 0, -6)); m.ac("cordas", arco, b, "C3 G3 D#4", 3, como(.8, -15, 0, -7).corte(1500).at(.4).so(.7)); m.ac("cordas", arco, b + 3, "G2 D3 B3", m.b(P - 6) - b - 3, como(.8, -15, 0, -7).corte(1500).at(.4).so(.6)); for (int i = 0; i < 4; i++) m.toca("perc", caixa_, m.b(R) + i, {}, 0, como(.5, -20).sem(i));
  // placar: rufo, gol das emas, zero da Australia, fanfarra
  m.rufo(P, P + 22, -15); m.mel("dedo", pizz, m.b(P), "G3:.5 A3:.5 B3:.5", como(1, -10));
  b = m.b(P + 23); m.ac("sopro", metal_, b, "C4 E4 G4 C5 E5", 1.1, como(1.2, -13)); m.prato(P + 23, 1.6, .01, -14); m.toca("perc", timpano, b, "C3", 1.2, 1.1, -8);
  b = m.b(P + 44); m.mel("sopro", fagote, b, "G3:.25! C3:.5!", como(1.1, -9)); { double f = m.b(QF1) - b, c = b + .75; int n = max(1, int(f - 1.6)); marcha(c, n, {C_}, 1); m.mel("sopro", metal_, c, "G4:.25 G4:.25 C5:.5! E5:.5 G5:.5 C5:.25 E5:.25", como(1, -12, .2)); m.mel("sopro", assobio, c, "G5:.5 A5:.25 B5:.25 C6:.5 G5:.5 A5:.25 B5:.25", como(1, -19)); c += n; m.ac("sopro", metal_, c, "C3 G3 C4 E4 G4 C5", .9, como(1.2, -11, 0, -9)); m.toca("perc", timpano, c, "C3", 1., 1.2, -7); m.toca("perc", bumbo, c, {}, 0, 1.2, -7); m.prato(m.q0 + 15 * c, .6, .01, -15); }
}
}  // namespace audio
