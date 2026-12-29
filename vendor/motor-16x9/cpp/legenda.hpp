// legenda.hpp : legenda horizontal 16:9 (1920x1080), limpa e legivel na base inferior, sem cobrir rostos.
#pragma once
#include "tela.hpp"
struct Legenda { int a = 0, b = 0; string t; };
typedef vector<Legenda> Legendas;
inline Legendas le_legendas(const fs::path& arquivo_tsv) { Legendas R; std::stringstream f(le_arquivo(arquivo_tsv)); string l; while (std::getline(f, l)) { while (!l.empty() && l.back() == '\r') l.pop_back(); auto c = corta(l, '\t'); if (c.size() >= 3 && !c[2].empty()) R.push_back({atoi(c[0].c_str()), atoi(c[1].c_str()), c[2]}); } return R; }
inline void poe_legenda(Img& quadro_rgb, const Legendas& L, int q, double e) {
  const Legenda* l = nullptr; for (auto& k : L) if (q >= k.a && q < k.b) { l = &k; break; } if (!l) return;
  constexpr double TAM = 54, CONDENSA = .94, BASE = 998;
  const Fonte& f = fonte_legenda();
  double w = f.largura(l->t, TAM), t = q - l->a;
  double pop = (t < 6 ? 1 - .06 * std::exp(-t * .65) * std::cos(t * 1.0) : 1);
  double k = pop * min(1., 1640. / max(1., w * CONDENSA));
  double sx = CONDENSA * e * k, sy = e * k, y = (BASE - 10 * (1 - k)) * e;
  int W = int(std::ceil((w + 90) * sx)) + 8, H = int(std::ceil(116 * sy)) + 8;
  int X = int(std::floor(960 * e - W / 2.)), Y = int(std::floor(y - 72 * sy));
  Canvas C(W, H);
  // Subtle dark pill backdrop for crisp YouTube legibility over bright sand/sky
  double padX = 28 * sx, pillW = w * sx + padX * 2, pillH = 74 * sy;
  double px0 = (960 * e - X) - pillW / 2., py0 = (y - Y) - 54 * sy;
  C.drawPath(ret(px0, py0, px0 + pillW, py0 + pillH, 16 * sy), F("#140E16", .62));
  C.translate(960 * e - X, y - Y); C.scale(sx, sy);
  Path p = f.texto(l->t, -w / 2, 0, TAM);
  Paint s = S(9.5, "#000000");
  C.save(); C.translate(1, 2.5); s.borrao = 1.8; C.drawPath(p, s); C.restore();
  s.borrao = 0; C.drawPath(p, s);
  C.drawPath(p, F("#FFFFFF"));
  int c = min(3, quadro_rgb.c);
  for (int v = max(0, -Y); v < H && v + Y < quadro_rgb.h; v++)
    for (int u = max(0, -X); u < W && u + X < quadro_rgb.w; u++) {
      const float* a = &C.px[(size_t(v) * W + u) * 4];
      if (a[3] <= 0) continue;
      float* d = quadro_rgb.em(u + X, v + Y);
      for (int j = 0; j < c; j++) d[j] = d[j] * (1 - a[3]) + a[j];
    }
}
