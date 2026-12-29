// ema.hpp : a ema da nossa guerra, em vetor. De lado, olhando para +x. Origem no chao, y para baixo, unidade = U metros (altura perto de 3).
//
//   static Ema e({{0, {-6, 3}}, {60, {0, 2.5}, FREIO}},                       // caminho em metros (corre sozinha, com passada certa)
//                {{0, G()}, {60, G().cab(.1, .3).inc(14)}, {66, G().bico(1)}},  // gestos
//                {{0, CaraEma()}, {60, CaraEma().olho("feliz")}},              // expressoes
//                0, 120, OpEma().U(.62).sem(4));
//   pinta(Q, q, e);
//
// Gestos: cab(dx, dy) leva a cabeca, inc inclina a cabeca (+ = para baixo), bico abre (0 a 1), ag agacha, pula, s bate a asa (0 a 1).
// No fim: titulos 2D em ate duas linhas, riscos de velocidade e o placar esportivo.
#pragma once
#include "historia.hpp"
struct TonsEma { string claro = "#C9AC96", meio = "#947868", escuro = "#5C4544", pele = "#8FC4D8", peleE = "#4F88A8", perna = "#D8B48E", pernaE = "#9C7660", bico = "#6E5A62", bicoC = "#A8939A"; };
struct CaraEma { OPCAO(string, olho, "anel") OPCAO(double, pu, .032) OPCAO(bool, lingua, false) V2 g_; CaraEma& g(double x, double y) { g_ = {x, y}; return *this; } bool temSobr = false; double sy = 0, si = 0; CaraEma& sobr(double alt, double inc) { temSobr = true; sy = alt; si = inc; return *this; } };
struct CaraEmaEm { double q; CaraEma c; template <class A> CaraEmaEm(A q_, CaraEma c_) : q(double(q_)), c(std::move(c_)) {} };
struct PoseEma { double t = 0, fase = 0, corre = 0; V2 cab; double inc = 0, bico = 0, ag = 0, asa = 0, sem = 0; CaraEma f; bool coroa = false; };
/// uma pena caida: sai de b, no angulo ang (graus, 90 = para baixo)
inline Path pluma(V2 b, double comp, double ang, double larg) { V2 d{std::cos(rad(ang)), std::sin(rad(ang))}, n{-d.y, d.x}, m = b + d * (comp * .5); return cur({b - n * (larg * .42), m - n * (larg * .56), b + d * comp, m + n * (larg * .50), b + n * (larg * .42)}, true, .85); }
inline void coroa(Canvas& c, double x, double y, double k = 1, double ang = 0) {
  c.save(); c.translate(x, y); c.rotate(ang); c.scale(k); Path p = pol({{-.20, .03}, {-.25, -.25}, {-.11, -.12}, {0, -.33}, {.11, -.12}, {.25, -.25}, {.20, .03}}); cheio(c, p, F(gl({-.2, -.3}, {.2, .05}, {"#FFF2A8", "#FFC92E", "#D98E1A"}, {0, .5, 1})), .048);
  c.drawLine(-.18, -.02, .18, -.02, S(.030, "#B8701A")); for (V2 q : {V2{-.25, -.27}, V2{0, -.35}, V2{.25, -.27}}) cheio(c, el(q.x, q.y, .036, .036), F("#FFE070"), .026); cheio(c, el(0, -.09, .036, .044), F("#E8322E"), .018); for (double s : {-1., 1.}) cheio(c, el(s * .11, -.065, .024, .030), F("#3E9CE0"), .014); c.restore();
}
/// desenha a ema inteira na pose p
inline void ema(Canvas& c, const PoseEma& p, const TonsEma& T = {}) {
  const double t = p.t, run = p.corre, by = -1.42 + run * .10 * std::cos(4 * PI * p.fase) + .016 * std::sin(t * 2.2 + p.sem) + p.ag * .30, m = min(run * 3, 1.);
  // pernas: coxa emplumada, canela fina que dobra para tras, tres dedos
  for (bool longe : {true, false}) {
    double an = 2 * PI * resto(p.fase + (longe ? .5 : 0), 1); V2 hp{longe ? -.12 : .10, by + .28}, pe = V2{.70 * run * std::cos(an) + .04, -.50 * run * std::pow(max(0., -std::sin(an)), .8)} * m + V2{longe ? -.18 : .15, 0} * (1 - m), B = pe - V2{0, .05}, J = ik2(hp, B, .60, .64, 1); const string cor = longe ? T.pernaE : T.perna, coxa = longe ? T.escuro : T.meio;
    c.drawPath(pol({J, B}, false), S(.150)); c.save(); c.translate(B.x, B.y); c.rotate(std::sin(an) < -.15 && run > .1 ? 48 : 0); for (int v = 0; v < 2; v++) for (V2 d : {V2{.29, .05}, V2{.21, -.035}, V2{-.15, .035}}) c.drawLine(0, 0, d.x, d.y, S(v ? .060 : .118, v ? cor : TR)); c.restore();
    traco(c, {hp, hp * .45 + J * .55, J}, {.46, .33, .17}, TR); c.drawPath(pol({J, B}, false), S(.085, cor)); c.drawPath(el(J.x, J.y, .062, .062), F(cor)); traco(c, {hp, hp * .45 + J * .55, J - (J - hp) * .10}, {.36, .24, .06}, coxa);
    for (double u : {.35, .62}) { V2 q = J + (B - J) * u; c.drawLine(q.x - .030, q.y, q.x + .030, q.y, S(.013, longe ? T.escuro : T.pernaE)); }
  }
  // corpo: penas em fileiras, da cauda para o peito e de baixo para cima
  struct Pl { Path p; int r, i; V2 a, b; }; vector<Pl> L; auto bal = [&](double k) { return 5 * std::sin(t * 2.3 + k * 1.7 + p.sem) + run * 13 * std::sin(4 * PI * p.fase + k * .8) + run * 14; }; auto poe = [&](V2 b, double comp, double ang, double larg, int r, int i) { L.push_back({pluma(b, comp, ang, larg), r, i, b, b + V2{std::cos(rad(ang)), std::sin(rad(ang))} * comp}); };
  for (int i = 0; i < 6; i++) poe({-.56 - .03 * (i % 3), by - .20 + i * .075}, .66 - .035 * i, 152 - i * 9 + bal(i), .21, i % 2, i);
  for (int r = 0; r < 4; r++) for (int i = 0; i < 7; i++) { double y = by + .24 - r * .175, larg = .72 * std::sqrt(max(.12, 1 - std::pow((y - by + .04) / .50, 2))), x = -larg + (2 * larg - .10) * i / 6. + (r % 2) * .07; poe({x, y}, .40 - .02 * r, 126 - 4 * i + bal(i + r * 2) * .55, .25, r, i); }
  Path tronco = cur({{-.74, by - .10}, {-.52, by - .40}, {-.05, by - .50}, {.40, by - .40}, {.66, by - .12}, {.56, by + .22}, {.12, by + .40}, {-.44, by + .30}}, true, .95);
  // pescoco: gola emplumada embaixo, pele azulada em cima
  double lag = .05 * std::sin(t * 3.1 + p.sem) + run * .08 * std::sin(4 * PI * p.fase + 1.2); V2 n0{.40, by - .16}, hd{.80 + p.cab.x + lag, by - 1.24 + p.cab.y + .02 * std::sin(t * 2.7 + p.sem)}, m1 = n0 * .62 + hd * .38 + V2{.19, .10}, m2 = n0 * .24 + hd * .76 + V2{-.04, .13};
  c.drawPath(tronco, S(.100)); for (auto& q : L) c.drawPath(q.p, S(.088)); traco(c, {n0 - V2{.12, -.14}, m1, m2, hd}, {.60, .33, .235, .21}, TR, 1, 40);
  c.drawPath(tronco, F(T.meio)); static const double cl[4] = {.05, .32, .62, .95}; for (auto& q : L) { F3 a = rgb(T.escuro), b = rgb(T.meio), d = rgb(T.claro); auto tom = [&](double k) { k = limita(k + (q.i % 2 ? .06 : -.04), 0., 1.); return hexa(k < .5 ? mistura(a, b, float(k * 2)) : mistura(b, d, float(k * 2 - 1))); }; c.drawPath(q.p, F(gl(q.a, q.b, {tom(cl[q.r] * .85), tom(cl[q.r])}))); c.drawPath(q.p, S(.015, T.escuro, .62)); c.drawPath(pol({q.a + (q.b - q.a) * .30, q.a + (q.b - q.a) * .78}, false), S(.011, T.escuro, .45)); }
  traco(c, {n0 - V2{.12, -.14}, m1, m2, hd}, {.50, .235, .145, .115}, T.meio, 1, 40); traco(c, {m1 * .55 + m2 * .45, m2, hd}, {.02, .125, .110}, T.pele, 1, 24); traco(c, {m1 * .5 + m2 * .5 - V2{.03, 0}, m2 - V2{.035, 0}, hd - V2{.03, 0}}, {.01, .040, .036}, T.peleE, .55, 24);
  for (int i = 0; i < 7; i++) { double u = i / 6.; V2 q = n0 * (1 - u) + m1 * u + V2{-.12 + .055 * (i % 4), .05}; traco(c, {q, q + V2{-.05, .16 + .02 * std::sin(t * 4 + i)}}, {.050, .008}, i % 2 ? T.claro : T.escuro, .8, 8); }
  // asinha curta, que bate quando comemora
  { double g = 74 * p.asa * (.72 + .28 * std::sin(t * 26)); c.save(); c.translate(.10, by - .16); c.rotate(g); for (int k = 0; k < 2; k++) for (int i = 0; i < 4; i++) { Path a = pluma({-.05 * i, .015 * i}, .44 - .05 * i, 150 - 12 * i, .17); if (!k) c.drawPath(a, S(.070)); else { c.drawPath(a, F(i % 2 ? T.meio : T.claro)); c.drawPath(a, S(.014, T.escuro, .7)); } } c.restore(); }
  // cabeca
  c.save(); c.translate(hd.x, hd.y); c.rotate(p.inc + run * 4 * std::sin(4 * PI * p.fase + .5)); const double ab = p.bico * .52;
  for (int i = 0; i < 6; i++) { double a = rad(-168 + i * 19), l = .25 + .06 * std::sin(i * 2.1 + p.sem) + .02 * std::sin(t * 7 + i); traco(c, {{.12 * std::cos(a), -.04 + .12 * std::sin(a)}, {l * 1.4 * std::cos(a) - .05, -.04 + l * 1.4 * std::sin(a)}}, {.085, .012}, TR, 1, 6); traco(c, {{.12 * std::cos(a), -.04 + .12 * std::sin(a)}, {l * 1.28 * std::cos(a) - .045, -.04 + l * 1.28 * std::sin(a)}}, {.040, .004}, T.meio, 1, 6); }
  cheio(c, cur({{.08, .05}, {.34, .085 + ab * .30}, {.47, .10 + ab * .42}, {.34, .165 + ab * .36}, {.06, .15}}, true, .7), F(T.bico), .034); if (p.bico > .15) c.drawPath(pol({{.10, .04}, {.38, .05}, {.36, .09 + ab * .26}, {.10, .10}}), F("#B2485A")); if (p.f.lingua_) cheio(c, cur({{.22, .09 + ab * .14}, {.44, .12 + ab * .30}, {.52, .24 + ab * .34 + .015 * std::sin(t * 14)}, {.42, .27 + ab * .32}, {.32, .17 + ab * .24}}, true, .9), F("#F2788C"), .026);
  cheio(c, el(0, 0, .215, .185), F(gl({-.05, -.19}, {.05, .19}, {T.meio, T.pele, T.peleE}, {0, .52, 1})), .048); c.drawPath(cur({{-.19, -.05}, {-.09, -.155}, {.05, -.165}, {.15, -.115}}), S(.055, T.escuro));
  cheio(c, cur({{.10, -.10}, {.30, -.075}, {.53, .045}, {.49, .095}, {.28, .065}, {.10, .065}}, true, .8), F(gl({0, -.09}, {0, .09}, {T.bicoC, T.bico})), .034); c.drawPath(el(.29, -.018, .016, .009), F(TR));
  if (p.f.olho_ == "feliz") c.drawPath(el(-.02, .075, .052, .030), F("#F08A8A", .7));
  for (V2 o : {V2{.175, .88}, V2{-.025, 1.04}}) { double sg = o.x > .1 ? 1 : -1; c.save(); c.translate(o.x, -.105); c.scale(1.25 * o.y); olho(c, p.f.olho_, 0, 0, sg, p.f.g_, 0, 1, p.f.pu_); c.restore(); if (p.f.temSobr) sobr(c, o.x, -.262 + p.f.sy, sg, p.f.si); }
  if (p.coroa) coroa(c, -.03, -.20, 1.12, -8); c.restore();
}
struct OpEma { OPCAO(double, U, .62) OPCAO(int, sem, 0) OPCAO(int, dir, 1) OPCAO(double, passo, 2.4) OPCAO(double, f, 3.0) OPCAO(bool, coroa, false) OPCAO(double, chao, -1e9) OPCAO(double, sombra, .55) OPCAO(TonsEma, tons, {}) };   // dir = para que lado olha parada; passo = metros por passada
struct Ema : EmPe {
  OpEma o; vector<CaraEmaEm> caras; double q0 = 0; int n = 0; vector<V3> W, V, cab; Serie vel, fase, run, inc, bi, ag, pu, asa; vector<int> pis;
  Ema(Caminho P, const Gestos& K_, vector<CaraEmaEm> caras_, double q0_, double q1, OpEma o_ = {}) : o(std::move(o_)), caras(std::move(caras_)) {
    q0 = q0_ - 20; n = int(q1 - q0 + 4); for (int i = 0; i < n; i++) W.push_back(P.em(max(q0 + i, q0_ - 2))); V = muda(W); double s = o.sem_ * .37; for (auto& v : V) { v = v * 30.; vel.push_back(std::hypot(v.x, v.y)); fase.push_back(s += vel.back() / 30 / o.passo_); }
    for (int i = 0; i < n; i++) { double a = 0; for (int k = -3; k <= 3; k++) a += vel[limita(i + k, 0, n - 1)] / 7; run.push_back(limita(a / 3.2, 0., 1.)); }
    Gestos K = K_; if (K.empty()) K[q0_] = G(); auto um = [&](const char* g, double f, double z, double r, bool rep = true) { return mola(coluna(alvo(K, g, q0, n, {}, 4, rep), 0), f, z, r); }; double f = o.f_; cab = mola(alvo(K, "cab", q0, n, {}, 4), f, .38, -.8); inc = um("inc", f * 1.1, .40, -.5); bi = um("bico", 5, .5, 0, false); ag = um("ag", f, .42, -.6); asa = um("s", 4, .6, 0); pu = coluna(alvo(K, "pula", q0, n, {}, 4), 0);
    if (caras.empty()) caras.push_back({q0_, CaraEma()}); Dado r(o.sem_ + 17); for (double q = q0_ + r.inteiro(14, 60); q < q1; q += r.inteiro(44, 84)) pis.push_back(int(q));
  }
  int indice(double q) const { return int(std::lround(limita(q - q0, 0., n - 1.))); } V3 onde(double q) const override { return W[indice(q)]; } using EmPe::desenha;
  void desenha(Quadro& Q, double q, const Sp& s) const override {
    int i = indice(q); V3 dir = Mat(Q, q, W[i], o.U_).dir; double dx = ponto(V[i], dir), d = vel[i] < .4 ? o.dir_ : dx > 0 ? 1 : -1, est = 1 - .32 * (vel[i] > .4 ? 1 - min(1., std::fabs(dx) / (vel[i] + 1e-6)) : 0);
    PoseEma p; p.t = q / 30; p.fase = fase[i]; p.corre = run[i]; p.cab = {cab[i].x, cab[i].y}; p.inc = inc[i]; p.bico = limita(bi[i], 0., 1.2); p.ag = ag[i]; p.asa = max(0., asa[i]); p.sem = o.sem_; p.coroa = o.coroa_; for (auto& k : caras) if (q >= k.q) p.f = k.c; if (p.f.olho_ != "feliz") for (int a : pis) if (a <= q && q < a + 3) p.f.olho_ = "fecho";
    Sp k = s; k.chao(o.chao_ > -1e8 ? o.chao_ : W[i].z).sombra(o.sombra_); sprite(Q, q, W[i] + V3(0, 0, pu[i]), o.U_, [&](Canvas& c) { c.scale(d * est, 1); ema(c, p, o.tons_); }, {-1.9, 2.1, -4.0, .4}, k);
  }
};
// ------------------------------------------------------------------ letreiros de tela
/// parte o texto em ate duas linhas, equilibradas, quando ele nao cabe grande numa so
inline vector<string> parte(const string& s, double t, double larg) { const Fonte& f = fonte_letreiro(); if (f.largura(s, t) <= larg) return {s}; vector<string> R{s}; double m = f.largura(s, t); for (size_t i = 0; i < s.size(); i++) if (s[i] == ' ') { string a = s.substr(0, i), b = s.substr(i + 1); double w = max(f.largura(a, t), f.largura(b, t)); if (w < m) { m = w; R = {a, b}; } } return R; }
/// titulo preso na tela, centrado em (540, y), que salta em q0 e some em q1
inline void chamada(Quadro& Q, double q, double q0, double q1, const string& txt, double y, double t = 170, const string& cor = "#FFD23E", double larg = 940) {
  if (q < q0 || q >= q1) return; double k = salta(q - q0, .7, .35, .55); auto L = parte(txt, t, larg); double w = 0; for (auto& s : L) w = max(w, fonte_letreiro().largura(s, t)); t = min(t, t * larg / w); k = min(k, 1010 / min(w, larg)); Q.pinta([&](Canvas& c) { c.translate(540, y); c.scale(k); c.rotate(1.6 * std::sin((q - q0) * .5) * std::exp(-(q - q0) * .10)); for (size_t i = 0; i < L.size(); i++) letra(c, L[i], 0, (double(i) - (L.size() - 1) / 2.) * t * 1.02, t, cor, 0, .17); }, min(1., (q1 - q) / 6));
}
/// riscos de velocidade. Com centro, saem dele para as bordas; sem, correm na horizontal
inline void riscos(Quadro& Q, int q, double f, int n = 14, bool raio = false, V2 ce = {540, 900}) { if (f <= 0) return; Dado r(q / 2 + 77); Q.pinta([&](Canvas& c) { for (int i = 0; i < n; i++) { if (raio) { double a = 2 * PI * (i + r.entre(-.3, .3)) / n, d = r.entre(620, 820), l = r.entre(160, 420); V2 u{std::cos(a), std::sin(a) * 1.35}; V2 p = ce + u * d, s = ce + u * (d + l), z{-u.y * 7, u.x * 7}; c.drawPath(pol({p, s + z, s - z}), F("#FFF6DC", .75 * f)); } else { double x = r.entre(-160, 1040), y = r.entre(240, 1720), w = r.entre(140, 460); c.drawPath(pol({{x, y}, {x + w, y - 3}, {x + w, y + 3}}), F("#FFF6DC", .50 * f)); } } }); }
// ------------------------------------------------------------------ placar
/// placar esportivo pendurado, centrado em (x, y), 920 x 470 px. e, a = gols; pe, pa = quadros desde que cada numero mudou (negativo = ainda nao)
inline void placar(Canvas& c, double x, double y, double k, const string& tit, const string& ladoE, const string& ladoA, int e, int a, double pe, double pa) {
  c.save(); c.translate(x, y); c.scale(k); for (double s : {-1., 1.}) { c.drawLine(s * 330, -230, s * 330, -1400, S(20)); c.drawLine(s * 330, -230, s * 330, -1400, S(10, "#C8965A")); }
  cheio(c, ret(-460, -235, 460, 235, 40), F(gl({0, -235}, {0, 235}, {"#C98A4A", "#8E5630"})), 13); cheio(c, ret(-434, -209, 434, 209, 26), F(gl({0, -209}, {0, 209}, {"#24476E", "#162C4C"})), 6);
  Path f = ret(-434, -209, 434, -105, 26); cheio(c, f, F(gl({0, -209}, {0, -105}, {"#F0523E", "#C42E2A"})), 6); letra(c, tit, 0, -157, 76, "#FFFFFF", 800, .14);
  auto lado = [&](double cx, const string& nome, int v, double t, bool ganha) { bool on = t >= 0; double s = on ? salta(t, .75, .30, .55) : 1;
    if (ganha && on) { double b = .5 + .5 * std::sin(t * .28); c.drawPath(ret(cx - 205, -90, cx + 205, 196, 30), S(26 + 8 * b, "#FFE680", .35)); }
    cheio(c, ret(cx - 195, -80, cx + 195, 186, 24), F(ganha && on ? gl({0, -80}, {0, 186}, {"#FFE06A", "#F5A81E"}) : gl({0, -80}, {0, 186}, {"#3E6390", "#2A4870"})), 8); letra(c, nome, cx, -38, 60, "#FFFFFF", 350, .17);
    c.save(); c.translate(cx, 86); c.scale(s); letra(c, std::to_string(v), 0, 0, 205, ganha && on ? "#FFFFFF" : "#C6D4E4", 0, .13); c.restore(); };
  lado(-222, ladoE, e, pe, true); lado(222, ladoA, a, pa, false); letra(c, "x", 0, 62, 92, "#FFD23E", 0, .18); c.restore();
}

// ------------------------------------------------------------------ 2D Widescreen (1920 x 1080)
inline void chamada16(Quadro& Q, int q, double q0, double q1, const string& txt, double y = 148, double tm = 92, const string& cor = "#FFE25A", double x = 960) {
  if (q < q0 || q >= q1) return;
  double t = q - q0, k = salta(t, .82, .32, .52), al = min(1., (q1 - q) / 7.);
  double w = fonte_letreiro().largura(txt, tm);
  if (w > 1660) tm *= 1660 / w;
  Q.pinta([&](Canvas& c) {
    c.translate(x, y); c.scale(k);
    letra(c, txt, 0, 0, tm, cor, 0, .14);
  }, al);
}

inline void selo_ato(Quadro& Q, int q, double q0, double q1, const string& topo, const string& baixo, double x = 960, double y = 145) {
  if (q < q0 || q >= q1) return;
  double t = q - q0, k = salta(t, .84, .34, .50), al = min(1., (q1 - q) / 8.);
  Q.pinta([&](Canvas& c) {
    c.translate(x, y); c.scale(k);
    double w1 = fonte_letreiro().largura(topo, 46), w2 = fonte_letreiro().largura(baixo, 78);
    double bw = max(w1, w2) + 84, bh = 148;
    c.drawPath(ret(-bw / 2, -bh / 2, bw / 2, bh / 2, 22), F("#18121E", .78));
    c.drawPath(ret(-bw / 2, -bh / 2, bw / 2, bh / 2, 22), S(5, "#FFD858", .9));
    letra(c, topo, 0, -34, 46, "#FFD858", 0, .10);
    letra(c, baixo, 0, 30, 78, "#FFFFFF", 0, .12);
  }, al);
}

inline void estouro16(Quadro& Q, int q, double q0, double q1, const string& txt, double x = 960, double y = 380, double larg = 980) {
  if (q < q0 || q >= q1) return;
  double t = q - q0, k = salta(t, .82, .28, .55), tm = 140;
  double w = fonte_letreiro().largura(txt, tm);
  if (w > larg * .82) { tm *= larg * .82 / w; w = larg * .82; }
  double rx = w / 2 + 108, ry = tm * .5 + 80;
  Q.pinta([&](Canvas& c) {
    c.translate(x, y); c.scale(k); c.rotate(-3.5 + 2.8 * std::sin(t * .9) * std::exp(-t * .08));
    for (int v = 0; v < 2; v++) {
      Linha P;
      for (int i = 0; i < 36; i++) {
        double a = i * PI / 18, r = (i % 2 ? .82 : 1.05 + .05 * std::sin(i * 2.3)) * (v ? .88 : 1);
        P.push_back({rx * r * std::cos(a), ry * r * std::sin(a)});
      }
      if (v) c.drawPath(pol(P), F("#FFFFFF", .16));
      else cheio(c, pol(P), F(gl({0, -ry}, {0, ry}, {"#FF6A48", "#D42A2A"})), 11);
    }
    letra(c, txt, 0, 0, tm, "#FFE25A", 0, .15);
  }, min(1., (q1 - q) / 6.));
}

inline void riscos16(Quadro& Q, int q, double f, int n = 34, bool radial = true, V2 cen = {960, 540}) {
  if (f <= .02) return;
  Q.pinta([&](Canvas& c) {
    for (int i = 0; i < n; i++) {
      double s = i * 1.6180339 + (q / 2) * .37;
      if (radial) {
        double a = 2 * PI * (i / double(n) + .012 * std::sin(s * 7)), r0 = 560 + 180 * std::sin(s * 13), r1 = 1180;
        c.drawLine(cen.x + std::cos(a) * r0, cen.y + std::sin(a) * r0, cen.x + std::cos(a) * r1, cen.y + std::sin(a) * r1, S(4 + 5 * f, "#FFF8E4", .40 * f));
      } else {
        double y = resto(s * 317, 1080), x0 = resto(s * 711 + q * 48, 2200) - 240, l = 140 + 220 * std::fabs(std::sin(s * 5));
        c.drawLine(x0, y, x0 + l, y, S(3 + 4 * f, "#FFF8E4", .36 * f));
      }
    }
  });
}

/// placar esportivo horizontal 16:9: EMAS 1 x 0 AUSTRALIA
inline void placar16(Quadro& Q, int q, double q0, const string& esq = "EMAS", const string& dir = "AUSTRÁLIA") {
  if (q < q0) return;
  double t = q - q0, k = salta(t, .85, .32, .52);
  bool g1 = t >= 18, g2 = t >= 36;
  Q.pinta([&](Canvas& c) {
    c.translate(960, 210); c.scale(k);
    double W = 1040, H = 196;
    c.drawPath(ret(-W / 2, -H / 2, W / 2, H / 2, 28), F("#181422", .88));
    c.drawPath(ret(-W / 2, -H / 2, W / 2, H / 2, 28), S(7, "#FFD858"));
    c.drawLine(0, -H / 2 + 18, 0, H / 2 - 18, S(5, "#FFFFFF", .30));
    letra(c, esq, -295, -34, 54, "#FFE25A", 0, .10);
    letra(c, dir,  295, -34, 54, "#8AD0F8", 0, .10);
    if (g1) {
      double s1 = salta(t - 18, .9, .26, .55);
      c.save(); c.translate(-295, 42); c.scale(s1);
      letra(c, "1", 0, 0, 96, "#66F08A", 0, .14);
      c.restore();
    }
    if (g2) {
      double s2 = salta(t - 36, .9, .26, .55);
      c.save(); c.translate(295, 42); c.scale(s2);
      letra(c, "0", 0, 0, 96, "#FF6458", 0, .14);
      c.restore();
    }
    letra(c, "X", 0, 12, 62, "#FFFFFF", 0, .10);
  });
}

/// contador de tiros vs emas no Ato 4
inline void placar_tiros(Quadro& Q, int q, double q0, double q1) {
  if (q < q0 || q >= q1) return;
  double f = limita((q - q0) / 55., 0., 1.), al = min(1., (q1 - q) / 8.);
  int tiros = int(std::lround(9860 * f));
  int emas = int(std::lround(986 * f));
  auto fmt_mil = [](int n) {
    if (n < 1000) return std::to_string(n);
    char b[32]; snprintf(b, sizeof(b), "%d.%03d", n / 1000, n % 1000); return string(b);
  };
  Q.pinta([&](Canvas& c) {
    c.translate(960, 178);
    double W = 1120, H = 164;
    c.drawPath(ret(-W / 2, -H / 2, W / 2, H / 2, 24), F("#18121E", .84));
    c.drawPath(ret(-W / 2, -H / 2, W / 2, H / 2, 24), S(5, "#FF6A48"));
    letra(c, fmt_mil(tiros) + " TIROS", -280, -14, 68, "#FFE25A", 0, .11);
    letra(c, "< " + fmt_mil(emas) + " EMAS", 280, -14, 68, "#FF7868", 0, .11);
    if (q > q0 + 48) letra(c, "~10 BALAS POR PÁSSARO", 0, 52, 40, "#FFFFFF", 0, .09);
  }, al);
}

/// pequeno coelho saltitando (Ato 1B: praga de coelhos pelas cercas quebradas)
inline void coelho(Quadro& Q, int q, V3 P, double fase, double dir = 1) {
  Visto v = Q.proj(q, P); if (v.z < .8) return;
  double esc = v.f / v.z * .26;
  double pulo = std::fabs(std::sin(fase * 2 * PI)) * esc * .95;
  Q.pinta([&](Canvas& c) {
    c.translate(v.p.x, v.p.y - pulo); c.scale(esc * dir, esc);
    cheio(c, el(0, -.32, .48, .34), F("#D6C6B8"), .09);
    cheio(c, el(-.48, -.28, .15, .15), F("#FFF8F2"), .08); // rabinho
    cheio(c, el(.42, -.55, .26, .22), F("#D6C6B8"), .08); // cabeca
    cheio(c, el(.30, -1.02, .10, .36), F("#D6C6B8"), .07); // orelha 1
    cheio(c, el(.44, -.98, .09, .34), F("#E8B4B4"), .06); // orelha 2
    c.drawPath(el(.52, -.58, .05, .05), F("#1E1820")); // olho
  });
}
