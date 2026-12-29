// lugares.hpp : seis cenarios da Australia Ocidental, 1932. Metros; x direita, y fundo, z cima. A acao fica perto da origem.
// A luz conta a hora: manha (A, B), meio-dia (C, D), fim de tarde (E), por do sol (F). Os quadros vem do idioma.hpp, incluido antes pelo historia.cpp.
#pragma once
#include "ema.hpp"
inline const V3 SOL_MANHA(-.70, .46, -.54), SOL_MEIO(-.42, .52, -.80), SOL_TARDE(-.84, .34, -.36), SOL_POENTE(.30, -.86, -.34);
inline const vector<string> VERMELHA{"#9E4A2E", "#C87048", "#E59A68", "#F7CC9A"}, ROCA{"#A8683A", "#CE9450", "#E8BC7A", "#F8DCA6"}, BRASA{"#8E3C2A", "#B8563A", "#DA8454", "#F2B07A"};
// o caminhao da cena E: anda para +x e sacode mais quando sai da linha
constexpr double VEL_E = 6.4;
inline double xe(double q) { return VEL_E * (q - QE0) / 30; }
inline double buraco(double q) { double d = q - (Q_E_TRAVA + 40); return d < 0 ? 0 : std::exp(-d * .055) * std::sin(d * .62); }          // o tranco grande, depois da trava
inline double sacode(double q) { double t = q / 30; return .028 * (std::sin(t * 17) + .6 * std::sin(t * 29 + 1)) + .17 * std::fabs(buraco(q)); }
inline double empina(double q) { return .016 * std::sin(q / 30 * 21 + .5) + .10 * buraco(q); }
// ------------------------------------------------------------------ pecas
typedef function<bool(double, double)> Fora;
/// chao de terra que ondula ao longe
inline void terra(Mundo& m, const vector<string>& cores, double tom = 1, const string& nevoa = "#F0B080") {
  auto t = chao4(cores, {.esc = 1.03, .tom = tom, .nevoa = {nevoa, 50, 620, .78}}); constexpr int n = 56; vector<double> r; for (double x : faixa(-1, 1, n)) r.push_back(std::copysign(std::pow(std::fabs(x), 2.3), x) * 850);
  vector<V3> V; vector<Face> F; vector<V2> uv; for (double y : r) for (double x : r) V.push_back({x, y, 3.2 * suav(std::hypot(x, y), 60, 260) * std::sin(x * .019 + 1) * std::cos(y * .015)}); for (int j = 0; j + 1 < n; j++) for (int i = 0; i + 1 < n; i++) { Face f{j * n + i, j * n + i + 1, (j + 1) * n + i + 1, (j + 1) * n + i}; F.push_back(f); for (int k : f) uv.push_back({V[k].x, V[k].y}); } m.malha(V, F, t, {.liso = 1, .uv = uv});
}
inline void tufos(Mundo& m, array<double, 4> a, int n, int seed, Fora fora = nullptr, pair<double, double> alt = {.08, .30}) { Sorte r(uint64_t(seed) + 51); vector<V3> P; vector<double> h; for (int i = 0; i < n; i++) { double x = r.entre(a[0], a[1]), y = r.entre(a[2], a[3]); if (fora && fora(x, y)) continue; P.push_back({x, y, 0}); h.push_back(r.entre(alt.first, alt.second) * limita(std::hypot(x, y) / 16, 1., 2.1)); } capim(m, P, h, seed, {"#D2AE58", "#B09A4C", "#E2C878", "#8E9A56"}, P.size() < 400 ? pair{10, 18} : pair{6, 11}); }
inline void cascalho(Mundo& m, array<double, 4> a, int n, int seed) { Sorte r(uint64_t(seed) + 81); vector<V3> P; vector<double> h; for (int i = 0; i < n; i++) { P.push_back({r.entre(a[0], a[1]), r.entre(a[2], a[3]), -.005}); h.push_back(r.entre(.012, .065) * r.entre(.4, 1)); } pedras(m, P, h, seed, {.pal = {"#B4583A", "#D8895C", "#86402E", "#E8B088", "#A06050"}}); }
inline void horizonte(Mundo& m, int seed, const string& a = "#8E86C4", const string& b = "#6E78AC") { serra(m, a, 820, 46, 0, 360, seed); serra(m, b, 560, 20, 0, 360, seed + 1); }
/// silo de zinco com telhado de cone
inline void silo(Mundo& m, V3 p, double h = 5.5, double r = 1.3) { auto z = mtex("zinco", {3, 1.2}, {.fb = .4, .rug = .45, .esp = .4, .tinta = "#DCE4EE", .mul = 1.4}), t = mat("#B8452E", {.rug = .5}); m.cil(r, h, p + V3(0, 0, h / 2), z, {.n = 36}); for (double k : {.25, .5, .75}) m.cil(r * 1.02, .07, p + V3(0, 0, h * k), t, {.n = 36}); m.cil(r * 1.12, 1.1, p + V3(0, 0, h + .55), t, {.n = 36, .r2 = .08}); }
/// caixa d'agua em cima de quatro pernas
inline void caixa_agua(Mundo& m, V3 p, double h = 3.4) { auto md = mtex("dormente", {1, 1}, {.alt = "dormente_alt", .rug = .9, .tinta = "#C89A72"}); for (int a : {-1, 1}) for (int b : {-1, 1}) m.tubo({p + V3(a * .95, b * .95, 0), p + V3(a * .7, b * .7, h)}, .07, md, {.n = 8}); m.caixa({2.0, 2.0, .12}, p + V3(0, 0, h), md); m.cil(.95, 1.5, p + V3(0, 0, h + .8), mtex("zinco", {3, 1}, {.rug = .5, .tinta = "#C8D4DC", .mul = 1.3})); m.cil(1.05, .45, p + V3(0, 0, h + 1.75), mat("#8E5A3E"), {.r2 = .1}); }
inline void fazenda(Mundo& m, V3 p, double lado = 1) { casa(m, p, 1.15, .18 * lado, "#F0DCB4", "#B8402C"); silo(m, p + V3(6.6 * lado, 3, 0)); caixa_agua(m, p + V3(-6.2 * lado, 2.5, 0)); }
/// bandeira azul com o Cruzeiro do Sul, de pano, no mastro
inline void bandeira_au(Mundo& m, V3 p, double h, double larg = 1.9) {
  m.cil(.045, h, p + V3(0, 0, h / 2), mat("#F0EAF0", {.rug = .35, .met = .3}), {.n = 10}); m.cil(.08, .10, p + V3(0, 0, h + .03), LATAO(), {.n = 14});
  auto pano = mdesenho(480, 240, [](Canvas& c, int) {
    c.drawRect(0, 0, 480, 240, F("#24409A")); c.save(); c.clipRect(0, 0, 240, 120); for (auto& k : {pair<double, const char*>{30, "#FFFFFF"}, {12, "#D8303A"}}) { c.drawLine(0, 0, 240, 120, S(k.first, k.second, 1, true)); c.drawLine(0, 120, 240, 0, S(k.first, k.second, 1, true)); } for (auto& k : {pair<double, const char*>{44, "#FFFFFF"}, {26, "#D8303A"}}) { c.drawLine(120, -5, 120, 125, S(k.first, k.second, 1, true)); c.drawLine(-5, 60, 245, 60, S(k.first, k.second, 1, true)); } c.restore();
    auto est = [&](double x, double y, double r) { Linha P; for (int i = 0; i < 14; i++) { double a = i * PI / 7 - PI / 2, k = i % 2 ? r * .45 : r; P.push_back({x + k * std::cos(a), y + k * std::sin(a)}); } c.drawPath(pol(P), F("#FFFFFF")); }; est(120, 180, 32); est(360, 200, 18); est(360, 44, 18); est(312, 108, 18); est(414, 92, 18); est(384, 136, 11); }, .85);
  m.viva([p, h, larg](double q, Malha& M) { constexpr int nx = 14, ny = 4; vector<V3> V; vector<Face> F; vector<V2> uv; for (int i = 0; i <= nx; i++) for (int j = 0; j <= ny; j++) { double u = double(i) / nx, v = double(j) / ny; V.push_back(p + V3(.05 + larg * u * .96, .26 * u * std::sin(q * .22 - u * 6), h - .08 - v * larg * .5 - .10 * u + .05 * u * std::sin(q * .19 - u * 5))); } for (int i = 0; i < nx; i++) for (int j = 0; j < ny; j++) { int a = i * (ny + 1) + j; F.push_back({a, a + 1, a + ny + 2, a + ny + 1}); for (V2 k : {V2(i, j), V2(i, j + 1), V2(i + 1, j + 1), V2(i + 1, j)}) uv.push_back({k.x / nx, 1 - k.y / ny}); } Mundo::malha_em(M, V, F, uv, 1); }, {pano});
}
/// barraca de lona, aberta para a camera
inline void barraca(Mundo& m, V3 p, double rot) {
  No* v = m.vazio(p); v->l = lugar(p, {0, 0, rot}); auto t = mtex("lona", {.6, .6}, {.rug = .95, .tinta = "#EFE0B8", .mul = 1.3}), e = mat("#4E3038", {.rug = .95}), pa = mat("#7E4C32"); constexpr double w = 1.45, l = 1.8, h = 2.15;
  m.malha({{-w, -l, 0}, {0, -l, h}, {0, l, h}, {-w, l, 0}, {w, -l, 0}, {w, l, 0}}, {{0, 1, 2, 3}, {1, 4, 5, 2}}, t, {.pai = v, .uv = {{0, 0}, {0, 2.5}, {3.6, 2.5}, {3.6, 0}, {0, 2.5}, {0, 0}, {3.6, 0}, {3.6, 2.5}}}); m.malha({{-w, l, 0}, {w, l, 0}, {0, l, h}}, {{0, 1, 2}}, e, {.pai = v}); for (int s : {-1, 1}) m.malha({{0, -l, h}, {s * w, -l, 0}, {s * .6, -l - .3, 0}}, {{0, 1, 2}}, t, {.pai = v, .uv = {{1, 2}, {0, 0}, {1, 0}}}); m.tubo({{0, -l, 0}, {0, -l, h + .3}}, .035, pa, {.pai = v, .n = 8}); m.tubo({{0, l, 0}, {0, l, h + .3}}, .035, pa, {.pai = v, .n = 8});
}
/// saco de areia: almofada de lona achatada
inline void saco_areia(Mundo& m, V3 p, double rot) { static const Tinta t = mtex("lona", {2.4, 2.4}, {.rug = .95, .tinta = "#EAD6A8", .mul = 1.5}); vector<V2> pf; for (double a : faixa(-PI / 2, PI / 2, 9)) pf.push_back({max(.002, .10 + .10 * std::cos(a)) * (std::fabs(std::fabs(a) - PI / 2) < .01 ? .02 : 1), .088 * std::sin(a)}); No* n = m.torno(pf, p, t, {.n = 22}); n->l = lugar(p, {0, 0, rot}, {1.12, .72, 1}); }
inline void trincheira(Mundo& m, double x0, double x1, double y) { Sorte r(uint64_t(int(x0 * 100) + 5000)); for (int j = 0; j < 3; j++) for (double x = x0 + (j % 2) * .20; x <= x1; x += .41) saco_areia(m, {x, y + r.entre(-.02, .02), .085 + j * .150}, r.entre(-.12, .12)); }
inline void trilha(Mundo& m, double x0, double x1, const string& cor) { auto t = mat(cor, {.rug = .98}); for (double s : {-.78, .78}) m.caixa({x1 - x0, .32, .012}, {(x0 + x1) / 2, s, .002}, t, {.bis = 0}); }
// ------------------------------------------------------------------ cenas
/// A: beira da lavoura, sol de manha
inline void lugar_A(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .70, .rot = 40, .chao = "#C98050"}); m.sol(SOL_MANHA, 4.6, "#FFDDAA"); terra(m, ROCA); horizonte(m, 3);
  trigo(m, {-14, 14, 3.4, 26}, 34000, 2, [](double x, double y) { return std::fabs(x - .4) < 1.0 + .2 * std::sin(y * 1.7) && y < 12; }); fazenda(m, {-6.5, 30, 0}); cata(m, {6.2, 25, 0}, 9, 0, .07); cerca(m, {-14, 3.1, 0}, {-1.6, 3.1, 0}, 2.2); cerca(m, {2.6, 3.1, 0}, {15, 3.1, 0}, 2.2, 1.15, 4); arvore(m, {12.5, 24, 0}, 2, 4); arvore(m, {-15, 27, 0}, 2.1, 7); cascalho(m, {-6, 6, -4, 3.4}, 1300, 2); tufos(m, {-7, 7, -2, 3.2}, 60, 3, [](double x, double y) { return std::fabs(x) < 2.6 && y < 2.6; });
  caixote(m, {-1.45, -1.35, 0}, {.62, .46, .40}, .2); binoculo(m, {-1.47, -1.40, .405}, {0, 0, -.35}, 1.15); cantil(m, {1.42, -1.25, 0}, {0, .05, -.3}, 1.2); frente(m, "trigo", {{1.75, -1.5, .75}, {2.0, -1.1, .9}, {-2.1, -1.0, .85}, {-1.95, -1.6, .6}}); passaros(m, {{{-9, 34, 13}, {.06, 0, .004}}, {{-6, 36, 14.5}, {.055, 0, .003}}, {{8, 40, 15}, {-.04, 0, .004}}});
}
/// B: a plantacao invadida
inline void lugar_B(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .70, .rot = 110, .chao = "#C98050"}); m.sol(SOL_MANHA, 4.7, "#FFE0B0"); terra(m, ROCA); horizonte(m, 8);
  trigo(m, {-15, 15, .4, 28}, 44000, 4, [](double x, double y) { return std::hypot((x - .1) / 1.9, (y - 1.9) / 1.15) < 1 || (std::fabs(x - .1) < 1.5 && y < 1.6) || std::fabs(y - 4.3 - .3 * std::sin(x * 1.3)) < .45; }); trigo(m, {-8, 8, -4.6, .4}, 10000, 6, [](double x, double y) { return std::fabs(x - .1) < 2.1 + .25 * std::sin(y * 3); });
  fazenda(m, {5.5, 29, 0}, -1); cata(m, {-5.8, 23, 0}, 9.5, 0, .08); arvore(m, {-12, 30, 0}, 2.2, 3); arvore(m, {14, 27, 0}, 2.0, 5); arvore(m, {-1, 44, 0}, 2.3, 8); cerca(m, {-18, 20, 0}, {18, 20, 0}); cascalho(m, {-3, 3, -5, 4}, 900, 5);
  frente(m, "trigo", {{-1.75, -1.7, .7}, {-2.0, -1.3, .9}, {1.95, -1.5, .8}, {2.2, -1.0, .95}, {2.0, -.6, .8}}); int i = 0; for (V2 k : {V2{-1.3, .1}, V2{1.35, .2}, V2{1.5, -.1}}) flor(m, {k.x, k.y, 0}, 1.1, "#E8524A", i++); auto md = MADE("#B87A4A"); m.tubo({{1.05, -.55, .03}, {.35, -.85, .03}}, .022, md, {.n = 8}); m.caixa({.30, .06, .05}, {1.12, -.52, .04}, ACO(), {.r = {0, 0, 1.1}}); chapeu(m, {-.95, -.7, 0}, {0, .06, .5}, 1.1, "#D9B45C");
}
/// C: o acampamento do exercito, sol do meio-dia
inline void lugar_C(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .74, .rot = 190, .chao = "#C9724E"}); m.sol(SOL_MEIO, 4.9, "#FFEBC8"); terra(m, VERMELHA); horizonte(m, 14);
  barraca(m, {-3.1, 6.2, 0}, .18); barraca(m, {3.5, 6.8, 0}, -.2); bandeira_au(m, {-1.75, 4.6, 0}, 4.5); trigo(m, {-20, 20, 15, 26}, 12000, 3); cerca(m, {-20, 14, 0}, {20, 14, 0}); fazenda(m, {8, 34, 0}, -1); arvore(m, {-7, 13, 0}, 1.9, 2); arvore(m, {8, 14.5, 0}, 1.8, 6); cascalho(m, {-7, 7, -6, 12}, 2300, 4); tufos(m, {-24, 24, 7, 40}, 500, 5);
  cai(metralha(m, {-.98, .05, 0}, PI + .42, nullptr, 1.28), Q_C_LEWIS - 9, 3.8); cai(metralha(m, {.98, .05, 0}, PI - .42, nullptr, 1.28), Q_C_LEWIS - 1, 3.8);
  Sorte r(9); int k = 0; for (double x : {-1.9, -1.1, 1.1, 1.9, -1.5, 1.5}) { int n = k < 4 ? 3 : 2; for (int a = 0; a < n; a++) { double z = a * .44, y = k < 4 ? 2.75 : 3.3; cai(caixote(m, {x + r.entre(-.04, .04), y, z}, {.74, .46, .42}, r.entre(-.08, .08)), Q_C_10MIL - 7 + a * 4 + k * 2, 3.4 + a * .5, z, 8); } k++; }
  caixote(m, {-1.72, -1.55, 0}, {.70, .46, .40}, -.2); lampiao(m, {-1.72, -1.57, .405}, {}, 1.15); caixote(m, {1.85, -1.75, 0}, {.62, .46, .38}, .25); chapeu(m, {1.85, -1.77, .385}, {0, 0, .4}, 1.1); cartuchos(m, {.95, -1.35, 0}, 12, 5, 1.2, .42);
}
/// D: o descampado onde as emas disparam
inline void lugar_D(Mundo& m) {
  m.ceu("ceu4_dia", {.amb = "#8AA0F4", .forca = .72, .rot = 285, .chao = "#C9724E"}); m.sol(SOL_MEIO, 4.8, "#FFE4B8"); terra(m, VERMELHA); horizonte(m, 21); for (auto& k : {pair<V3, double>{{-120, 300, -2}, 44}, {{140, 360, -2}, 60}, {{20, 480, -2}, 52}}) mesa(m, k.first, k.second, k.second * .62, estrato("estratos_fogo", {.02, .05}, {"#F2B08C", 80, 640, .62}), int(k.second));
  trincheira(m, -1.35, -.35, 1.45); trincheira(m, .35, 1.35, 1.45); for (int s : {-1, 1}) { No* a = metralha(m, {}, 0, nullptr, 1.2); a->move = [s](double q) { double t = max(0., q - (Q_D_50KMH - 6)), k = suav(t / 10); return lugar({s * .52, 1.05, 0}, {0, 0, s * (.05 + k * (-1.9 + 1.0 * std::sin(t * .17 + s)))}, {1.2, 1.2, 1.2}); }; }
  cascalho(m, {-9, 9, -6, 18}, 3400, 6); tufos(m, {-30, 30, 9, 60}, 800, 7, [](double x, double) { return std::fabs(x) < 4; }); tufos(m, {-8, 8, -3, 9}, 40, 8, [](double x, double) { return std::fabs(x) < 4.4; }); int i = 0; for (V3 k : {V3(-9, 17, 1.9), V3(9.5, 21, 2.1), V3(-17, 33, 2.2), V3(18, 38, 2.2), V3(-4, 52, 2.2), V3(5.5, 60, 2.3)}) arvore(m, {k.x, k.y, 0}, k.z, i++); cerca(m, {-26, 27, 0}, {26, 27, 0});
  caixote(m, {-1.55, -1.75, 0}, {.66, .46, .40}, .25); binoculo(m, {-1.55, -1.80, .405}, {0, 0, .3}, 1.15); cartuchos(m, {.3, -.9, 0}, 16, 7, 1.15, .6); cantil(m, {1.35, -1.6, 0}, {0, 0, -.3}, 1.15); frente(m, "seco", {{1.9, -1.9, .45}, {-2.2, -1.5, .5}});
}
/// E: a estrada de terra, fim de tarde. Tudo passa enquanto o caminhao anda
inline void lugar_E(Mundo& m) {
  m.ceu("ceu_festa", {.amb = "#9A8CE0", .forca = .66, .rot = 60, .chao = "#D07A48"}); m.sol(SOL_TARDE, 4.6, "#FFC078"); terra(m, VERMELHA, .96, "#F4B070"); horizonte(m, 27, "#A87CA8", "#8A6A9C"); constexpr double x0 = -14, x1 = 54; Sorte r(12); trilha(m, x0 - 8, x1 + 14, "#A8502F");
  trigo(m, {x0 - 6, x1 + 16, 7.4, 13}, 15000, 3); cerca(m, {x0 - 10, 6.7, 0}, {x1 + 20, 6.7, 0}); cascalho(m, {x0, x1, -7, 6.5}, 6200, 8); tufos(m, {x0, x1, 2.8, 6.4}, 240, 9); tufos(m, {x0, x1, -3.5, -2.5}, 110, 10, nullptr, {.06, .16}); for (int i = 0; i < 11; i++) arvore(m, {x0 - 6 + i * 7.3 + r.entre(-1.5, 1.5), r.entre(15, 25), 0}, r.entre(1.6, 2.2), i); casa(m, {7, 24, 0}, 1.1, .1, "#F0DCB4", "#B8402C"); cata(m, {17, 21, 0}, 9, 0, .08); silo(m, {31, 24, 0}); casa(m, {40, 26, 0}, 1.1, -.1, "#E8CDA0", "#8E4A3A"); for (double x = x0; x < x1 + 10; x += 9) poste(m, {x, 5.6, 0}, 4.4);
  Caminhao c = caminhao(m, "#3F8FA0", false); move_cam(c, [](double q) { return Marcha{xe(q), .10 * buraco(q), 0, sacode(q), empina(q)}; }, m.q0, m.q1); No* g = metralha(m, {}, 0, c.carroceria, 1.1); g->move = [](double q) { double t = q - Q_E_TRAVA, k = t > 0 && t < 40 ? .10 * std::sin(t * 1.4) * std::exp(-t * .08) : 0; return lugar({-1.32, -.10, 1.03}, {0, 0, PI / 2 + .20 + k + .12 * std::sin(q * .11)}, {1.1, 1.1, 1.1}); }; caixote(m, {-.42, .52, 1.03}, {.52, .36, .32}, .1, c.carroceria);
  for (int i = 0; i < 3; i++) { No* e = engrenagem(m, {}, .15 - .03 * i, 12 - 2 * i, .05, {PI / 2, 0, 0}, LATAO()); e->move = [i](double q) { double t = max(0., q - Q_E_TRAVA) / 30, x = xe(Q_E_TRAVA) - 1.32 + (VEL_E * .93 - .5 + i * .75) * t, z = 1.80 + (3.9 - .5 * i) * t - 4.6 * t * t; return lugar({x, -.35 - .5 * t, max(z, .06)}, {PI / 2, t * (9 + 3 * i), 0}); }; e->vis = [](double q) { return q >= Q_E_TRAVA && q < Q_E_TRAVA + 44; }; }
  vector<V3> L; for (int i = 0; i < 46; i++) L.push_back({x0 + i * 1.5 + r.entre(-.5, .5), -4.3 + r.entre(-.6, .4), r.entre(.28, .60)}); frente(m, "seco", L, 4);
}
/// F: por do sol da derrota
inline void lugar_F(Mundo& m) {
  m.ceu("ceu4_por", {.amb = "#9A78C8", .forca = .80, .rot = 0, .brilho = 1.05, .chao = "#D8743E", .sol = {-.33, .93, .10}, .clarao = {{7, .80, "#FFB45A"}, {60, .75, "#FFE08A"}, {900, 1, "#FFF6CC"}}}); m.sol(SOL_POENTE, 4.4, "#FFB268"); terra(m, BRASA, .86, "#FFA860"); horizonte(m, 33, "#B85A6A", "#8E4A78");
  auto pe = mat("#C0603E", {.rug = .95}); m.torno({{1.75, -.02}, {1.55, .12}, {1.25, .26}, {.95, .34}, {.001, .36}}, {2.2, .6, 0}, pe, {.n = 30}); pedras(m, {{1.0, .1, 0}, {3.4, .3, 0}, {3.0, -.55, 0}, {1.35, -.45, 0}, {.8, .9, 0}}, {.22, .28, .16, .13, .15}, 5);
  trigo(m, {-16, 18, 17, 27}, 11000, 7); cerca(m, {-4.2, 4, 0}, {-6.5, 34, 0}, 2.4, 1.15, 3); cerca(m, {4.6, 6, 0}, {7, 34, 0}, 2.4, 1.15, 9); casa(m, {9, 32, 0}, 1.15, -.2); cata(m, {-8, 24, 0}, 9.5, 0, .04); arvore(m, {6.8, 14, 0}, 2.0, 2); arvore(m, {-9, 16, 0}, 2.1, 5); cascalho(m, {-7, 8, -5, 22}, 2600, 11); tufos(m, {-24, 26, 6, 50}, 700, 12, [](double x, double) { return std::fabs(x + 1.4) < 2; }); passaros(m, {{{-7, 40, 15}, {.05, 0, .006}}, {{-4.5, 42, 16.4}, {.05, 0, .005}}, {{10, 46, 18}, {-.04, 0, .004}}});
  No* g = metralha(m, {}, 0, nullptr, 1.15, false); g->l = lugar({.35, -1.0, -.42}, {.10, .55, -1.1}, {1.15, 1.15, 1.15}); chapeu(m, {3.05, -1.75, 0}, {0, .06, .6}, 1.2); cartuchos(m, {.9, -1.6, 0}, 12, 4, 1.2, .45); caixote(m, {-.75, .75, 0}, {.70, .46, .42}, .35); frente(m, "seco", {{-1.0, -2.0, .5}, {3.7, -1.5, .55}, {4.0, -1.0, .65}, {-2.6, -.4, .5}});
}
