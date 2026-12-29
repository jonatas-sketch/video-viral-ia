// lugares_16x9.hpp : dez cenarios widescreen (16:9) para o video longo da Guerra das Emas (1932).
#pragma once
#include "tempos.hpp"
#include "ema_16x9.hpp"

inline const V3 SOL_MANHA(-.70, .46, -.54), SOL_MEIO(-.42, .52, -.80), SOL_TARDE(-.84, .34, -.36), SOL_POENTE(.30, -.86, -.34);
inline const vector<string> VERMELHA{"#9E4A2E", "#C87048", "#E59A68", "#F7CC9A"};
inline const vector<string> ROCA{"#A8683A", "#CE9450", "#E8BC7A", "#F8DCA6"};
inline const vector<string> BRASA{"#8E3C2A", "#B8563A", "#DA8454", "#F2B07A"};

// Movimento do caminhao na Cena 7 (S7): corre para +x e para seco quando bate na cerca em Q_S7_BATE
constexpr double VEL_S7 = 5.2;
inline double xs7(double q) {
  double dq = min(q, double(Q_S7_BATE)) - QS7_0;
  double base = VEL_S7 * max(0., dq) / 30.;
  if (q > Q_S7_BATE) {
    double dt = q - Q_S7_BATE;
    base += .35 * (1 - std::exp(-dt * .28)) * std::cos(dt * .65); // recuo da batida
  }
  return base;
}
inline double buraco7(double q) {
  double t = q - QS7_0;
  double b1 = .14 * std::sin(t * .26) * std::sin(t * .11);
  double crash = q > Q_S7_BATE ? .28 * std::exp(-(q - Q_S7_BATE) * .12) * std::sin((q - Q_S7_BATE) * 1.1) : 0;
  return b1 + crash;
}
inline double sacode7(double q) {
  if (q > Q_S7_BATE + 18) return 0;
  double t = q / 30.;
  return .034 * (std::sin(t * 18) + .6 * std::sin(t * 31 + 1)) + .16 * std::fabs(buraco7(q));
}
inline double empina7(double q) {
  if (q > Q_S7_BATE + 24) return -.06; // frente afundada na cerca
  return .022 * std::sin(q / 30. * 20 + .4) + .12 * buraco7(q);
}

// ------------------------------------------------------------------ pecas reutilizaveis
typedef function<bool(double, double)> Fora;

inline void terra(Mundo& m, const vector<string>& cores, double tom = 1, const string& nevoa = "#F0B080") {
  auto t = chao4(cores, {.esc = 1.03, .tom = tom, .nevoa = {nevoa, 55, 620, .78}});
  constexpr int n = 56;
  vector<double> r;
  for (double x : faixa(-1, 1, n)) r.push_back(std::copysign(std::pow(std::fabs(x), 2.3), x) * 850);
  vector<V3> V; vector<Face> F; vector<V2> uv;
  for (double y : r) for (double x : r)
    V.push_back({x, y, 3.2 * suav(std::hypot(x, y), 60, 260) * std::sin(x * .019 + 1) * std::cos(y * .015)});
  for (int j = 0; j + 1 < n; j++) for (int i = 0; i + 1 < n; i++) {
    Face f{j * n + i, j * n + i + 1, (j + 1) * n + i + 1, (j + 1) * n + i};
    F.push_back(f);
    for (int k : f) uv.push_back({V[k].x, V[k].y});
  }
  m.malha(V, F, t, {.liso = 1, .uv = uv});
}

inline void tufos(Mundo& m, array<double, 4> a, int n, int seed, Fora fora = nullptr, pair<double, double> alt = {.08, .30}) {
  Sorte r(uint64_t(seed) + 51); vector<V3> P; vector<double> h;
  for (int i = 0; i < n; i++) {
    double x = r.entre(a[0], a[1]), y = r.entre(a[2], a[3]);
    if (fora && fora(x, y)) continue;
    P.push_back({x, y, 0});
    h.push_back(r.entre(alt.first, alt.second) * limita(std::hypot(x, y) / 16, 1., 2.1));
  }
  capim(m, P, h, seed, {"#D2AE58", "#B09A4C", "#E2C878", "#8E9A56"}, P.size() < 400 ? pair{10, 18} : pair{6, 11});
}

inline void cascalho(Mundo& m, array<double, 4> a, int n, int seed) {
  Sorte r(uint64_t(seed) + 81); vector<V3> P; vector<double> h;
  for (int i = 0; i < n; i++) {
    P.push_back({r.entre(a[0], a[1]), r.entre(a[2], a[3]), -.005});
    h.push_back(r.entre(.012, .065) * r.entre(.4, 1));
  }
  pedras(m, P, h, seed, {.pal = {"#B4583A", "#D8895C", "#86402E", "#E8B088", "#A06050"}});
}

inline void horizonte(Mundo& m, int seed, const string& a = "#8E86C4", const string& b = "#6E78AC") {
  serra(m, a, 820, 46, 0, 360, seed);
  serra(m, b, 560, 20, 0, 360, seed + 1);
}

inline void silo(Mundo& m, V3 p, double h = 5.5, double r = 1.3) {
  auto z = mtex("zinco", {3, 1.2}, {.fb = .4, .rug = .45, .esp = .4, .tinta = "#DCE4EE", .mul = 1.4});
  auto t = mat("#B8452E", {.rug = .5});
  m.cil(r, h, p + V3(0, 0, h / 2), z, {.n = 36});
  for (double k : {.25, .5, .75}) m.cil(r * 1.02, .07, p + V3(0, 0, h * k), t, {.n = 36});
  m.cil(r * 1.12, 1.1, p + V3(0, 0, h + .55), t, {.n = 36, .r2 = .08});
}

inline void caixa_agua(Mundo& m, V3 p, double h = 3.4) {
  auto md = mtex("dormente", {1, 1}, {.alt = "dormente_alt", .rug = .9, .tinta = "#C89A72"});
  for (int a : {-1, 1}) for (int b : {-1, 1}) m.tubo({p + V3(a * .95, b * .95, 0), p + V3(a * .7, b * .7, h)}, .07, md, {.n = 8});
  m.caixa({2.0, 2.0, .12}, p + V3(0, 0, h), md);
  m.cil(.95, 1.5, p + V3(0, 0, h + .8), mtex("zinco", {3, 1}, {.rug = .5, .tinta = "#C8D4DC", .mul = 1.3}));
  m.cil(1.05, .45, p + V3(0, 0, h + 1.75), mat("#8E5A3E"), {.r2 = .1});
}

inline void fazenda(Mundo& m, V3 p, double lado = 1) {
  casa(m, p, 1.15, .18 * lado, "#F0DCB4", "#B8402C");
  silo(m, p + V3(6.6 * lado, 3, 0));
  caixa_agua(m, p + V3(-6.2 * lado, 2.5, 0));
}

inline void bandeira_au(Mundo& m, V3 p, double h, double larg = 1.9) {
  m.cil(.045, h, p + V3(0, 0, h / 2), mat("#F0EAF0", {.rug = .35, .met = .3}), {.n = 10});
  m.cil(.08, .10, p + V3(0, 0, h + .03), LATAO(), {.n = 14});
  auto pano = mdesenho(480, 240, [](Canvas& c, int) {
    c.drawRect(0, 0, 480, 240, F("#24409A")); c.save(); c.clipRect(0, 0, 240, 120);
    for (auto& k : {pair<double, const char*>{30, "#FFFFFF"}, {12, "#D8303A"}}) {
      c.drawLine(0, 0, 240, 120, S(k.first, k.second, 1, true));
      c.drawLine(0, 120, 240, 0, S(k.first, k.second, 1, true));
    }
    for (auto& k : {pair<double, const char*>{44, "#FFFFFF"}, {26, "#D8303A"}}) {
      c.drawLine(120, -5, 120, 125, S(k.first, k.second, 1, true));
      c.drawLine(-5, 60, 245, 60, S(k.first, k.second, 1, true));
    }
    c.restore();
    auto est = [&](double x, double y, double r) {
      Linha P;
      for (int i = 0; i < 14; i++) {
        double a = i * PI / 7 - PI / 2, k = i % 2 ? r * .45 : r;
        P.push_back({x + k * std::cos(a), y + k * std::sin(a)});
      }
      c.drawPath(pol(P), F("#FFFFFF"));
    };
    est(120, 180, 32); est(360, 200, 18); est(360, 44, 18); est(312, 108, 18); est(414, 92, 18); est(384, 136, 11);
  }, .85);
  m.viva([p, h, larg](double q, Malha& M) {
    constexpr int nx = 14, ny = 4; vector<V3> V; vector<Face> F; vector<V2> uv;
    for (int i = 0; i <= nx; i++) for (int j = 0; j <= ny; j++) {
      double u = double(i) / nx, v = double(j) / ny;
      V.push_back(p + V3(.05 + larg * u * .96, .26 * u * std::sin(q * .22 - u * 6), h - .08 - v * larg * .5 - .10 * u + .05 * u * std::sin(q * .19 - u * 5)));
    }
    for (int i = 0; i < nx; i++) for (int j = 0; j < ny; j++) {
      int a = i * (ny + 1) + j;
      F.push_back({a, a + 1, a + ny + 2, a + ny + 1});
      for (V2 k : {V2(i, j), V2(i, j + 1), V2(i + 1, j + 1), V2(i + 1, j)}) uv.push_back({k.x / nx, 1 - k.y / ny});
    }
    Mundo::malha_em(M, V, F, uv, 1);
  }, {pano});
}

inline void barraca(Mundo& m, V3 p, double rot) {
  No* v = m.vazio(p); v->l = lugar(p, {0, 0, rot});
  auto t = mtex("lona", {.6, .6}, {.rug = .95, .tinta = "#EFE0B8", .mul = 1.3}), e = mat("#4E3038", {.rug = .95}), pa = mat("#7E4C32");
  constexpr double w = 1.45, l = 1.8, h = 2.15;
  m.malha({{-w, -l, 0}, {0, -l, h}, {0, l, h}, {-w, l, 0}, {w, -l, 0}, {w, l, 0}}, {{0, 1, 2, 3}, {1, 4, 5, 2}}, t, {.pai = v, .uv = {{0, 0}, {0, 2.5}, {3.6, 2.5}, {3.6, 0}, {0, 2.5}, {0, 0}, {3.6, 0}, {3.6, 2.5}}});
  m.malha({{-w, l, 0}, {w, l, 0}, {0, l, h}}, {{0, 1, 2}}, e, {.pai = v});
  for (int s : {-1, 1}) m.malha({{0, -l, h}, {s * w, -l, 0}, {s * .6, -l - .3, 0}}, {{0, 1, 2}}, t, {.pai = v, .uv = {{1, 2}, {0, 0}, {1, 0}}});
  m.tubo({{0, -l, 0}, {0, -l, h + .3}}, .035, pa, {.pai = v, .n = 8});
  m.tubo({{0, l, 0}, {0, l, h + .3}}, .035, pa, {.pai = v, .n = 8});
}

inline void saco_areia(Mundo& m, V3 p, double rot) {
  static const Tinta t = mtex("lona", {2.4, 2.4}, {.rug = .95, .tinta = "#EAD6A8", .mul = 1.5});
  vector<V2> pf;
  for (double a : faixa(-PI / 2, PI / 2, 9))
    pf.push_back({max(.002, .10 + .10 * std::cos(a)) * (std::fabs(std::fabs(a) - PI / 2) < .01 ? .02 : 1), .088 * std::sin(a)});
  No* n = m.torno(pf, p, t, {.n = 22});
  n->l = lugar(p, {0, 0, rot}, {1.12, .72, 1});
}

inline void trincheira(Mundo& m, double x0, double x1, double y) {
  Sorte r(uint64_t(int(x0 * 100) + 5000));
  for (int j = 0; j < 3; j++)
    for (double x = x0 + (j % 2) * .20; x <= x1; x += .41)
      saco_areia(m, {x, y + r.entre(-.02, .02), .085 + j * .150}, r.entre(-.12, .12));
}

/// camera de cinema vintage (Fox Movietone, 1932) em tripe de madeira
inline void camera_cinema(Mundo& m, V3 p, double rot = 0) {
  No* v = m.vazio(p); v->l = lugar(p, {0, 0, rot});
  auto md = MADE("#7A4A2E"), mt = mat("#2A2630", {.rug = .35, .met = .65}), lt = LATAO();
  for (int i = 0; i < 3; i++) {
    double a = i * 2 * PI / 3 + .3;
    m.tubo({{std::cos(a) * .42, std::sin(a) * .42, 0}, {0, 0, 1.32}}, .024, md, {.pai = v, .n = 8});
  }
  m.caixa({.26, .42, .26}, {0, 0, 1.48}, mt, {.bis = .02, .pai = v});
  m.cil(.055, .24, {0, .28, 1.48}, lt, {.r = {PI / 2, 0, 0}, .pai = v, .n = 18});
  // dois rolos de filme no topo
  m.cil(.13, .06, {0, -.09, 1.72}, mt, {.r = {0, PI / 2, 0}, .pai = v, .n = 22});
  m.cil(.13, .06, {0,  .09, 1.72}, mt, {.r = {0, PI / 2, 0}, .pai = v, .n = 22});
}

/// cerca alta reforcada a prova de emas (Ato 4B)
inline void cerca_reforcada(Mundo& m, V3 a, V3 b, double h = 2.05) {
  auto aco = mat("#646E78", {.rug = .4, .met = .65});
  auto arame = mat("#9EA8B4", {.rug = .35, .met = .7});
  double dist = tam(b - a);
  int n = max(2, int(dist / 2.2));
  for (int i = 0; i <= n; i++) {
    V3 p = mistura(a, b, double(i) / n);
    m.cil(.055, h, p + V3(0, 0, h / 2), aco, {.n = 10});
    // topo inclinado anti-salto
    m.tubo({p + V3(0, 0, h), p + V3(0, -.25, h + .25)}, .035, aco, {.n = 8});
  }
  for (double z : {.25, .55, .85, 1.15, 1.45, 1.75, 2.0}) {
    m.tubo({a + V3(0, 0, z), b + V3(0, 0, z)}, .016, arame, {.n = 6});
  }
}

/// mesa de escritorio ministerial (Ato 2)
inline void mesa_ministro(Mundo& m, V3 p) {
  auto md = LAMBRI();
  m.caixa({2.4, 1.05, .10}, p + V3(0, 0, .82), md, {.bis = .02});
  m.caixa({2.2, .92, .78}, p + V3(0, 0, .40), LAMBRI2(), {.bis = .02});
  // papeis e lampada dourada
  m.caixa({.32, .24, .015}, p + V3(-.45, -.12, .88), mat("#F8F4E6", {.rug = .9}));
  m.cil(.08, .22, p + V3(.75, .15, .98), OURO(), {.n = 16});
}

// ------------------------------------------------------------------ AS 10 CENAS 16:9

/// S1 (Gancho): Confronto epico horizontal na manha australiana
inline void lugar_S1(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .72, .rot = 45, .chao = "#C98050"});
  m.sol(SOL_MANHA, 4.7, "#FFDFAA");
  terra(m, VERMELHA);
  horizonte(m, 3);
  trincheira(m, -3.6, -1.0, .6);
  metralha(m, {-2.15, .25, 0}, -PI / 2 + .18, nullptr, 1.25);
  bandeira_au(m, {-4.6, 3.8, 0}, 4.8);
  barraca(m, {-6.2, 6.5, 0}, .25);
  trigo(m, {2, 22, 6, 26}, 16000, 2);
  fazenda(m, {10, 32, 0}, -1);
  caixote(m, {-3.4, -.5, 0}, {.70, .46, .42}, .2);
  caixote(m, {-3.3, -.5, .42}, {.66, .44, .40}, -.15);
  cartuchos(m, {-1.8, -.4, 0}, 14, 5, 1.2, .45);
  cascalho(m, {-8, 8, -4, 14}, 2200, 2);
  tufos(m, {-18, 20, 4, 34}, 420, 3, [](double x, double y) { return std::fabs(x) < 4 && y < 6; });
  passaros(m, {{{-9, 36, 14}, {.06, 0, .004}}, {{7, 42, 16}, {-.05, 0, .004}}});
}

/// S2 (Ato 1A): Fazenda em Campion, ex-soldados e Grande Depressao
inline void lugar_S2(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .70, .rot = 95, .chao = "#C98050"});
  m.sol(SOL_MANHA, 4.6, "#FFE2B2");
  terra(m, ROCA);
  horizonte(m, 7);
  trigo(m, {-18, 18, 2.8, 26}, 32000, 4, [](double x, double y) { return std::fabs(x) < 2.2 && y < 8; });
  fazenda(m, {-7.5, 22, 0}, 1);
  cata(m, {7.8, 18, 0}, 9.5, 0, .07);
  cerca(m, {-18, 2.6, 0}, {-2.6, 2.6, 0}, 2.2);
  cerca(m, {2.6, 2.6, 0}, {18, 2.6, 0}, 2.2, 1.15, 4);
  arvore(m, {14, 16, 0}, 2.1, 3);
  arvore(m, {-14, 18, 0}, 2.0, 6);
  caixote(m, {-2.2, -.8, 0}, {.65, .45, .40}, .15);
  cascalho(m, {-8, 8, -4, 4}, 1400, 5);
  tufos(m, {-10, 10, -2, 4}, 80, 6, [](double x, double y) { return std::fabs(x) < 3 && y < 3; });
}

/// S3 (Ato 1B): A invasao das 20.000 emas + cerca quebrada + coelhos
inline void lugar_S3(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .72, .rot = 135, .chao = "#C98050"});
  m.sol(SOL_MEIO, 4.8, "#FFE6BA");
  terra(m, ROCA);
  horizonte(m, 11);
  trigo(m, {-20, 20, 1.5, 28}, 34000, 9, [](double x, double y) { return std::fabs(y - 3.0) < 2.2; }); // corredor pisoteado
  cerca(m, {-18, 1.3, 0}, {-3.2, 1.3, 0}, 2.2);
  cerca(m, {3.8, 1.3, 0}, {18, 1.3, 0}, 2.2, 1.15, 6); // rombo aberto no meio!
  // mourao quebrado caido no chao
  m.cil(.08, 1.3, {-1.6, 1.3, .08}, MADE("#8C5A38"), {.r = {0, PI / 2, .4}, .n = 10});
  m.cil(.08, 1.2, {1.4, 1.4, .08}, MADE("#8C5A38"), {.r = {0, PI / 2, -.5}, .n = 10});
  fazenda(m, {9, 28, 0}, -1);
  cata(m, {-9, 22, 0}, 9.5, 0, .08);
  arvore(m, {-15, 25, 0}, 2.2, 4);
  cascalho(m, {-10, 10, -4, 8}, 1800, 8);
}

/// S4 (Ato 2): Gabinete do Ministro Sir George Pearce + Equipe do Major Meredith & Fox Movietone
inline void lugar_S4(Mundo& m) {
  galeria(m, 18, 5.0, 5.8, false);
  mesa_ministro(m, {-1.8, 1.2, 0});
  bandeira_au(m, {-5.2, 3.8, 0}, 4.2, 1.6);
  // lado direito do salao: equipamentos militares & camera Fox Movietone
  metralha(m, {2.3, 1.3, 0}, PI + .35, nullptr, 1.18);
  metralha(m, {4.1, 1.5, 0}, PI - .25, nullptr, 1.18);
  caixote(m, {3.2, 2.7, 0}, {.76, .48, .44}, .05);
  caixote(m, {3.2, 2.7, .44}, {.72, .46, .42}, -.08);
  caixote(m, {4.0, 2.7, 0}, {.76, .48, .44}, -.05);
  camera_cinema(m, {5.5, .9, 0}, -.65);
  quadros(m, {{-2.4, 2.8, 1.6, 1.1, {}}, {0.5, 2.8, 1.4, 1.0, {}}, {3.6, 2.8, 1.6, 1.1, {}}}, 4.88);
}

/// S5 (Ato 3A): Emboscada 1 (2 de Novembro) - Tatica de guerrilha em zigue-zague
inline void lugar_S5(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .74, .rot = 210, .chao = "#C9724E"});
  m.sol(SOL_MEIO, 4.9, "#FFE8BE");
  terra(m, VERMELHA);
  horizonte(m, 15);
  for (auto& k : {pair<V3, double>{{-110, 280, -2}, 42}, {{130, 340, -2}, 58}})
    mesa(m, k.first, k.second, k.second * .62, estrato("estratos_fogo", {.02, .05}, {"#F2B08C", 80, 640, .62}), int(k.second));
  trincheira(m, -4.4, -2.0, .8);
  No* gun = metralha(m, {}, 0, nullptr, 1.22);
  gun->move = [](double q) {
    double t = max(0., q - Q_S5_FOGO);
    double pan = -PI / 2 + .15 + .45 * std::sin(t * .18) * suav(t / 12.);
    return lugar({-3.0, .4, 0}, {0, 0, pan}, {1.22, 1.22, 1.22});
  };
  caixote(m, {-4.6, -.3, 0}, {.70, .46, .42}, .2);
  cartuchos(m, {-2.8, -.2, 0}, 18, 7, 1.15, .5);
  arvore(m, {-9, 14, 0}, 2.0, 2);
  arvore(m, {10, 16, 0}, 2.1, 5);
  cascalho(m, {-10, 12, -5, 18}, 2600, 9);
  tufos(m, {-22, 24, 5, 40}, 600, 10, [](double x, double) { return std::fabs(x) < 4; });
}

/// S6 (Ato 3B): Emboscada 2 (4 de Novembro) na represa + metralhadora TRAVA!
inline void lugar_S6(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .72, .rot = 260, .chao = "#C9724E"});
  m.sol(SOL_MEIO, 4.8, "#FFE6B8");
  terra(m, VERMELHA);
  horizonte(m, 19);
  // represa (espelho d'agua azul no centro-direita)
  auto agua = mat("#3A82B8", {.rug = .12, .esp = .9});
  m.cil(4.6, .06, {2.6, 4.8, .01}, agua, {.n = 48});
  // barranco de pedra/terra ao redor da represa
  pedras(m, {{-1.6, 4.2, 0}, {-.4, 1.4, 0}, {2.4, .6, 0}, {6.2, 2.0, 0}, {7.0, 5.2, 0}}, {.26, .20, .18, .25, .30}, 12);
  trincheira(m, -4.6, -2.0, .6);
  metralha(m, {-3.1, .35, 0}, -PI / 2 + .22, nullptr, 1.24);
  caixote(m, {-4.8, -.4, 0}, {.72, .48, .44}, -.18);
  arvore(m, {-7.5, 10, 0}, 2.1, 3);
  arvore(m, {9.5, 12, 0}, 2.2, 7);
  cascalho(m, {-9, 10, -4, 12}, 2000, 14);
  tufos(m, {-18, 18, 3, 30}, 450, 15, [](double x, double y) { return std::hypot(x - 2.6, y - 4.8) < 5.4; });
}

/// S7 (Ato 3C): O caminhao com metralhadora perseguindo uma ema e batendo na cerca!
inline void lugar_S7(Mundo& m) {
  m.ceu("ceu_festa", {.amb = "#F09E86", .forca = .72, .rot = 20, .chao = "#B8523A"});
  m.sol(SOL_TARDE, 4.7, "#FFB474");
  terra(m, BRASA, .95, "#ECA074");
  horizonte(m, 25, "#9A74B0", "#765B94");
  // estrada de terra longa ao longo de +x
  double xmax = xs7(Q_S7_BATE) + 28;
  auto estrada = mat("#A8543A", {.rug = .98});
  for (double s : {-.82, .82}) m.caixa({xmax + 20, .34, .012}, {(xmax - 10) / 2, s, .002}, estrada, {.bis = 0});
  // cercas e postes passando ao fundo
  cerca(m, {-12, 5.2, 0}, {xmax + 10, 5.2, 0}, 3.2);
  // A CERCA TRANSVERSAL onde o caminhao BATE em Q_S7_BATE!
  double xc = xs7(Q_S7_BATE) + 2.45;
  cerca(m, {xc, -3.5, 0}, {xc, 4.5, 0}, 1.8);
  // caminhao militar andando junto com xs7(q)
  Caminhao cami = caminhao(m, "#3F8FA0", false);
  move_cam(cami, [](double q) { return Marcha{xs7(q), .10 * buraco7(q), 0, sacode7(q), empina7(q)}; }, m.q0, m.q1);
  No* mg = metralha(m, {}, 0, cami.carroceria, 1.10);
  mg->move = [](double q) {
    double aim = PI / 2 + .18 + .15 * std::sin(q * .17);
    return lugar({-1.32, -.10, 1.03}, {0, 0, aim}, {1.10, 1.10, 1.10});
  };
  for (int i = 0; i < 16; i++) arvore(m, {i * 7.5 - 6, 9 + (i % 3) * 4, 0}, 1.9 + (i % 2) * .3, i + 30);
  cascalho(m, {-8, xmax + 4, -3.5, 4.5}, 2400, 22);
}

/// S8 (Ato 4A): Parlamento Australiano (plenaria de madeira e bancos de veludo)
inline void lugar_S8(Mundo& m) {
  galeria(m, 20, 5.2, 6.0, false);
  // bancadas de veludo dos dois lados
  for (double x : {-5.2, -2.8, 2.8, 5.2}) banco(m, {x, 2.4, 0}, 1.9);
  for (double x : {-4.2, -1.6, 1.6, 4.2}) banco(m, {x, 3.8, 0}, 1.9);
  // mesa/pulpito central do Parlamento
  auto md = LAMBRI();
  m.caixa({1.8, .9, 1.05}, {0, 1.4, .52}, md, {.bis = .03});
  m.caixa({1.9, 1.0, .08}, {0, 1.4, 1.06}, OURO2(), {.bis = .02});
  bandeira_au(m, {-7.2, 4.2, 0}, 4.5, 1.8);
  bandeira_au(m, {5.4, 4.2, 0}, 4.5, 1.8);
  quadros(m, {{-3.5, 3.1, 1.8, 1.2, {}}, {0, 3.2, 2.0, 1.3, {}}, {3.5, 3.1, 1.8, 1.2, {}}}, 5.08);
}

/// S9 (Ato 4B): A solucao real :  cercas reforcadas altas & lavoura salva
inline void lugar_S9(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .74, .rot = 65, .chao = "#C98050"});
  m.sol(SOL_MANHA, 4.8, "#FFE6BA");
  terra(m, ROCA);
  horizonte(m, 31);
  // cerca alta de aco dividindo o cenario (trigo salvo atras, terra seca na frente)
  cerca_reforcada(m, {-14, 2.4, 0}, {14, 2.4, 0}, 2.15);
  trigo(m, {-18, 18, 3.0, 26}, 36000, 19);
  fazenda(m, {7.5, 24, 0}, -1);
  cata(m, {-7.5, 20, 0}, 9.5, 0, .06);
  arvore(m, {-13, 18, 0}, 2.1, 4);
  arvore(m, {14, 19, 0}, 2.0, 9);
  caixote(m, {-3.4, -.5, 0}, {.7, .46, .42}, .1);
  cascalho(m, {-9, 9, -4, 2.2}, 1600, 27);
  tufos(m, {-12, 12, -2, 2.2}, 70, 28);
}

/// S10 (Ato 5): Por do sol epico :  A ema campea coroada + Major Meredith batendo continencia
inline void lugar_S10(Mundo& m) {
  m.ceu("ceu4_por", {.amb = "#E89080", .forca = .68, .rot = 160, .chao = "#9A4A36"});
  m.sol(SOL_POENTE, 4.6, "#FF9E64");
  terra(m, BRASA, .88, "#E48E6A");
  horizonte(m, 40, "#865E9C", "#64487C");
  // morrinho da vitoria a direita para a ema campea
  auto pe = mat("#B85838", {.rug = .95});
  m.torno({{2.0, -.02}, {1.75, .16}, {1.35, .32}, {.95, .42}, {.001, .45}}, {2.2, 1.2, 0}, pe, {.n = 32});
  pedras(m, {{.7, .8, 0}, {3.6, .9, 0}, {3.2, .1, 0}, {1.1, 2.0, 0}}, {.22, .26, .18, .16}, 33);
  // metralhadora abandonada e cartuchos espalhados a esquerda
  No* g = metralha(m, {}, 0, nullptr, 1.15, false);
  g->l = lugar({-1.1, -.6, .18}, {.15, .55, -1.0}, {1.15, 1.15, 1.15});
  cartuchos(m, {-1.6, -.9, 0}, 16, 4, 1.2, .55);
  chapeu(m, {-.3, -1.1, 0}, {0, .06, .5}, 1.2);
  bandeira_au(m, {-5.8, 5.2, 0}, 4.8);
  trigo(m, {-18, 20, 14, 26}, 14000, 17);
  fazenda(m, {10, 30, 0}, -1);
  arvore(m, {-9, 14, 0}, 2.1, 5);
  arvore(m, {9, 15, 0}, 2.0, 8);
  cascalho(m, {-8, 8, -4, 16}, 2200, 35);
  passaros(m, {{{-8, 36, 14}, {.05, 0, .005}}, {{9, 42, 16}, {-.04, 0, .004}}});
}
