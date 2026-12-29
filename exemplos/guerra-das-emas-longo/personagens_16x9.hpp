// personagens_16x9.hpp : elenco completo e as 10 cenas animadas em 16:9 (1920x1080) da Guerra das Emas (1932).
#pragma once
#include "lugares_16x9.hpp"

inline void elenco_guerra_longo() {
  EL()["major"]      = Personagem(personagem("major")).veste(unif({"#6E86E8", "#3450C0", "#263C98", "#142262"}, "#F8F0DC", "#8A3A24")).usa("slouch");
  EL()["soldado"]    = Personagem(personagem("sold")).veste(unif({"#8AD0F8", "#3C9AE0", "#2C78B8", "#154C80"}, "#E0C088", "#8A5A34")).usa("slouch");
  EL()["soldado2"]   = Personagem(personagem("sold2")).veste(unif({"#8AD0F8", "#3C9AE0", "#2C78B8", "#154C80"}, "#E0C088", "#8A5A34")).usa("slouch");
  EL()["fazendeiro"] = Personagem(personagem("fazend")).veste(simples({"#58CC90", "#239A62", "#1A7A4C", "#0C4E2E"}, "#5A3420")).usa("aba");
  EL()["fazendeira"] = Personagem(personagem("ruiva")).veste(vestido({"#B884E0", "#8A50BC", "#6C3C98", "#45226A"}, "#F6F0F4")).usa("palheta");
  EL()["ministro"]   = Personagem(personagem("major")).veste(terno({"#D85A5A", "#A83038", "#7E2028", "#4A1018"})).usa("coco");
  EL()["cine"]       = Personagem(personagem("sold2")).veste(simples({"#F0C862", "#C89834", "#986E20", "#5A4010"}, "#3A2C24")).usa("aba");
  EL()["deputado"]   = Personagem(personagem("fazend")).veste(terno({"#6684B8", "#405C8E", "#2C426C", "#182644"})).usa("coco");
  EL()["deputado2"]  = Personagem(personagem("sold")).veste(terno({"#7C68A8", "#584484", "#3E2E62", "#241A3C"})).usa("coco");
}

inline void clarao(Quadro& Q, int q, V3 P, double t, double r, double ang) {
  if (t < 0 || t >= 5) return;
  Visto v = Q.proj(q, P); if (v.z < .3) return;
  double R = r * v.f / v.z * (1.2 - .20 * t);
  Q.brilho(v.p.x, v.p.y, R * 1.5, "#FFB040", .8);
  Q.estrela(v.p.x, v.p.y, R, "#FFEBA8", 1, ang, 6, .05);
}

inline void bala(Quadro& Q, int q, V3 A, V3 B, double t, double dur = 8) {
  if (t < 0 || t >= dur) return;
  Visto a = Q.proj(q, mistura(A, B, t / dur)), b = Q.proj(q, mistura(A, B, min(1., t / dur + .24)));
  if (a.z < .3 || b.z < .3) return;
  Q.pinta([&](Canvas& c) {
    c.drawLine(a.p.x, a.p.y, b.p.x, b.p.y, S(11, "#FFA838", .55));
    c.drawLine(a.p.x, a.p.y, b.p.x, b.p.y, S(5, "#FFF8D8"));
  });
}

// ================================================================== CENA 1: GANCHO (0..645)
struct ElencoS1 {
  static constexpr double I = QS1_0 - 10, F1 = QS1_1 + 10;
  Ator maj{"major", V3{-3.1, 1.3, 0},
           {{I, G().r(45).D(.75, -.15).E(-.42, .85)}, {160, G().r(55).D(.85, -.55).E(-.42, .85).inc(-4)}, {360, G().r(40).D(.65, -.35).E(-.60, -.20)}},
           {{I, "bravo"}, {180, "susto"}, {440, "duvida"}}, I, F1, Op().U(.62).sem(1)};
  Ator sol{"soldado", V3{-2.1, .9, 0},
           {{I, G().r(45).D(.55, .25).E(-.50, .35)}, {240, G().r(50).D(.65, -.20).E(-.55, -.15)}},
           {{I, "foco"}, {200, "susto"}}, I, F1, Op().U(.60).sem(2)};
  Ema rainha{{{I, {5.5, 1.2}}, {130, {2.1, 1.1}, FREIO}, {540, {1.8, 1.0}}},
             {{I, G()}, {145, G().cab(-.05, -.10).inc(-10).bico(.8)}, {220, G().bico(.1)}, {420, G().s(.85).bico(.9)}},
             {{I, CaraEma().pu(.030)}, {150, CaraEma().olho("feliz").lingua(true)}, {340, CaraEma().pu(.034).sobr(-.02, -8)}, {440, CaraEma().olho("feliz").lingua(true)}},
             I, F1, OpEma().U(.68).dir(-1).coroa(true).sem(1)};
  vector<Ema> bando;
  ElencoS1() {
    for (int i = 0; i < 6; i++) {
      double y = 4.2 + i * 1.4, x0 = 15 + i * 2.2, x1 = -16 - i * 1.5;
      bando.emplace_back(Caminho{{I, {x0, y}}, {F1, {x1, y + .6}}}, Gestos{{I, G().cab(.06, .04)}}, vector<CaraEmaEm>{{I, CaraEma()}}, I, F1, OpEma().U(.56 + (i % 2) * .06).dir(-1).sem(i + 10).passo(2.6));
    }
  }
};
inline void cena_S1(Quadro& Q, int q) {
  static ElencoS1 o;
  pinta(Q, q, o.maj, o.sol, o.rainha, o.bando);
  poeira(Q, q, [](double k) { return V3(6 - (k - QS1_0) * .03, 5.5, 0); }, .9, QS1_0 + 20, 12, Po().cont(QS1_0 + 20, QS1_1).vida(24).alfa(.65).seed(3));
  selo_ato(Q, q, 14, 195, "HISTÓRIA REAL", "A GUERRA DAS EMAS (1932)", 960, 142);
  chamada16(Q, q, 290, 440, "10.000 MUNIÇÕES", 148, 86, "#FFE25A");
  if (q >= 180 && q < 215) exclama(Q, q, {-3.1, 1.3, 2.35}, 182, "!", "#E8322E", .85, 28);
}

// ================================================================== CENA 2: ATO 1A - CAMPION & DEPRESSAO (645..1056)
struct ElencoS2 {
  static constexpr double I = QS2_0 - 10, F1 = QS2_1 + 10;
  Ator f1{"fazendeiro", V3{-1.6, 1.0, 0},
          {{I, G().r(20).E(-.42, .85).D(.42, .85)}, {780, G().r(25).D(.75, -.25).E(-.42, .85)}, {920, G().r(15).E(-.42, .95).D(.42, .95).cab(8)}},
          {{I, "neutro"}, {880, "triste"}, {990, "susto"}}, I, F1, Op().U(.62).sem(3)};
  Ator f2{"fazendeira", V3{1.5, 1.1, 0},
          {{I, G().r(-20).E(-.42, .85).D(.42, .85)}, {760, G().r(-25).E(-.70, -.15).D(.42, .85)}, {910, G().r(-15).E(-.50, .15).D(.50, .15).cab(-6)}},
          {{I, "feliz"}, {885, "triste"}, {995, "susto"}}, I, F1, Op().U(.60).sem(4)};
};
inline void cena_S2(Quadro& Q, int q) {
  static ElencoS2 o;
  pinta(Q, q, o.f1, o.f2);
  selo_ato(Q, q, QS2_0 + 18, QS2_0 + 210, "ATO 1 • AUSTRÁLIA OCIDENTAL", "CAMPION, 1932", 960, 140);
  if (q >= 880 && q < 1045) {
    double f = limita((q - 880) / 45., 0., 1.), al = min(1., (1045 - q) / 8.);
    Q.pinta([&](Canvas& c) {
      c.translate(1530, 240);
      c.drawPath(ret(-230, -90, 230, 90, 20), F("#18121E", .82));
      c.drawPath(ret(-230, -90, 230, 90, 20), S(4, "#FF6A48"));
      letra(c, "PREÇO DO TRIGO", 0, -54, 34, "#FFE25A", 0, .08);
      Path g; g.moveTo(-175, -18).lineTo(-60, -8).lineTo(40, 22).lineTo(165, 62);
      c.drawPath(g.trecho(f), S(10, "#FF4A40"));
      if (f > .85) letra(c, "DEPRESSÃO", 0, 56, 36, "#FF8070", 0, .08);
    }, al);
  }
}

// ================================================================== CENA 3: ATO 1B - INVASAO DE 20 MIL EMAS + COELHOS (1056..1684)
struct ElencoS3 {
  static constexpr double I = QS3_0 - 10, F1 = QS3_1 + 10;
  Ator f1{"fazendeiro", V3{-4.2, -.4, 0},
          {{I, G().r(45).D(.65, .10).E(-.42, .85)}, {Q_S3_INVASAO + 30, G().r(50).D(.80, -.68).E(-.80, -.68)}, {1450, G().r(45).D(.75, -.40).E(-.60, -.15)}},
          {{I, "foco"}, {Q_S3_INVASAO + 20, "grita"}, {1500, "bravo"}}, I, F1, Op().U(.62).sem(5)};
  Ator f2{"fazendeira", V3{4.4, -.5, 0},
          {{I, G().r(-45).E(-.42, .85).D(.42, .85)}, {Q_S3_INVASAO + 45, G().r(-50).E(-.80, -.65).D(.80, -.65)}},
          {{I, "susto"}, {Q_S3_INVASAO + 50, "grita"}}, I, F1, Op().U(.60).sem(6)};
  vector<Ema> bando;
  ElencoS3() {
    for (int i = 0; i < 10; i++) {
      double y = 1.6 + (i % 5) * 1.35;
      double t0 = Q_S3_INVASAO - 20 + i * 24;
      double x0 = -16 - (i % 3) * 3, x1 = 18 + (i % 3) * 3;
      bando.emplace_back(Caminho{{I, {x0, y}}, {t0, {x0, y}}, {t0 + 260, {x1, y + .4 * ((i % 2) ? 1 : -1)}}},
                         Gestos{{I, G().cab(.08, .05).bico(.4)}},
                         vector<CaraEmaEm>{{I, CaraEma().olho(i % 3 == 0 ? "feliz" : "anel").lingua(i % 3 == 0)}},
                         I, F1, OpEma().U(.58 + (i % 3) * .06).dir(1).sem(i + 20).passo(2.5));
    }
  }
};
inline void cena_S3(Quadro& Q, int q) {
  static ElencoS3 o;
  pinta(Q, q, o.f1, o.f2, o.bando);
  if (q >= 1430) {
    for (int i = 0; i < 4; i++) {
      double dt = (q - 1430 - i * 18) / 30.;
      if (dt > 0) coelho(Q, q, {-2.0 + dt * 2.2, .4 + i * .55, 0}, dt * 2.4 + i * .3, 1);
    }
  }
  poeira(Q, q, [](double k) { return V3(-5 + resto((k - QS3_0) * .12, 12.), 2.8, 0); }, 1.1, Q_S3_INVASAO, 10, Po().cont(Q_S3_INVASAO, QS3_1).vida(22).alfa(.75).seed(11));
  riscos16(Q, q, suav((q - Q_S3_INVASAO) / 18.) * .7, 26, false);
  chamada16(Q, q, 1140, 1280, "20.000 EMAS GIGANTES", 142, 86, "#FFE25A");
  selo_ato(Q, q, 1295, 1480, "A AMEAÇA", "1,80m • 50 kg • 50 km/h", 960, 142);
  if (q >= Q_S3_INVASAO + 20 && q < Q_S3_INVASAO + 70) exclama(Q, q, {-4.2, -.4, 2.35}, Q_S3_INVASAO + 22, "!", "#E8322E", .9, 32);
}

// ================================================================== CENA 4: ATO 2 - MINISTRO & EQUIPE MILITAR (1684..2460)
struct ElencoS4 {
  static constexpr double I = QS4_0 - 10, F1 = QS4_1 + 10;
  Ator faz{"fazendeiro", V3{-4.0, 1.3, 0},
           {{I, G().r(45).D(.75, -.15).E(-.42, .85)}, {Q_S4_MINISTRO, G().r(50).D(.80, -.45).E(-.65, -.30)}},
           {{I, "triste"}, {Q_S4_MINISTRO + 40, "susto"}}, I, F1, Op().U(.62).sem(7)};
  Ator min{"ministro", V3{-1.8, 1.8, 0},
           {{I, G().r(-20).E(-.42, .85).D(.55, .20)}, {Q_S4_MINISTRO, G().r(-15).D(.80, -.58).E(-.70, -.48)}, {2070, G().r(25).D(.75, -.25).E(-.42, .85)}},
           {{I, "foco"}, {Q_S4_MINISTRO, "feliz"}}, I, F1, Op().U(.64).sem(8)};
  Ator maj{"major", V3{2.0, 1.9, 0},
           {{I, G().r(-15).D(.55, .25).E(-.42, .85)}, {2100, G().r(-10).D(.78, -.68).E(-.42, .85)}, {2300, G().r(-10).D(.68, -.35).E(-.60, -.25)}},
           {{I, "feliz"}, {2120, Cara("feliz").b("dentes")}}, I, F1, Op().U(.62).sem(9)};
  Ator s1{"soldado", V3{3.3, 1.9, 0}, {{I, G().r(-15).E(-.55, .15).D(.42, .85)}}, {{I, "feliz"}}, I, F1, Op().U(.60).sem(10)};
  Ator cine{"cine", V3{5.0, 1.5, 0},
            {{I, G().r(-40).D(.60, -.15).E(-.42, .85)}, {2280, G().r(-45).D(.72, -.38).E(-.55, -.25)}},
            {{I, "feliz"}}, I, F1, Op().U(.60).sem(11)};
};
inline void cena_S4(Quadro& Q, int q) {
  static ElencoS4 o;
  pinta(Q, q, o.faz, o.min, o.maj, o.s1, o.cine);
  selo_ato(Q, q, QS4_0 + 25, 1920, "ATO 2 • MINISTRO DA DEFESA", "SIR GEORGE PEARCE", 960, 140);
  selo_ato(Q, q, 2085, 2275, "OPERAÇÃO MILITAR", "MAJOR MEREDITH • 2 LEWIS", 960, 140);
  chamada16(Q, q, 2285, 2445, "FOX MOVIETONE • AO VIVO", 146, 78, "#FFE25A");
}

// ================================================================== CENA 5: ATO 3A - EMBOSCADA 1 (2 DE NOVEMBRO) (2460..2949)
struct ElencoS5 {
  static constexpr double I = QS5_0 - 10, F1 = QS5_1 + 10;
  Ator maj{"major", V3{-4.1, 1.1, 0},
           {{I, G().r(50).D(.70, -.10).E(-.42, .85)}, {Q_S5_FOGO, G().r(55).D(.82, -.52).E(-.42, .85)}, {Q_S5_ZIG + 60, G().r(45).D(.78, -.68).E(-.78, -.68)}},
           {{I, "foco"}, {Q_S5_ZIG + 40, "duvida"}}, I, F1, Op().U(.62).sem(12)};
  Ator sol{"soldado", V3{-3.1, .9, 0},
           {{I, G().r(50).D(.55, .20).E(-.50, .25)}, {Q_S5_FOGO, G().r(55).D(.65, .05).E(-.55, .10)}},
           {{I, "bravo"}, {Q_S5_ZIG + 50, "susto"}}, I, F1, Op().U(.60).sem(13)};
  vector<Ema> bando;
  ElencoS5() {
    for (int i = 0; i < 8; i++) {
      double y0 = 1.0 + i * .95;
      double dirY = (i % 2 == 0) ? 1.0 : -1.0;
      bando.emplace_back(
        Caminho{
          {I, {4.5 + (i % 3) * 1.1, y0}},
          {Q_S5_FOGO, {3.8 + (i % 3) * 1.1, y0}},
          {Q_S5_ZIG, {6.5 + i * .6, y0 + dirY * 2.2}},
          {Q_S5_ZIG + 90, {11.0 + i * .7, y0 - dirY * 1.8}},
          {F1, {17.0 + i * .9, y0 + dirY * 3.0}}
        },
        Gestos{{I, G()}, {Q_S5_ZIG, G().cab(.08, -.05).s(.8)}},
        vector<CaraEmaEm>{{I, CaraEma()}, {Q_S5_ZIG, CaraEma().olho("feliz").lingua(true)}},
        I, F1, OpEma().U(.58).dir(1).sem(i + 40).passo(2.5));
    }
  }
};
inline void cena_S5(Quadro& Q, int q) {
  static ElencoS5 o;
  pinta(Q, q, o.maj, o.sol, o.bando);
  if (q >= Q_S5_FOGO && q < Q_S5_ZIG + 70) {
    int k = (q - Q_S5_FOGO) % 9;
    V3 bocaCano{-1.85, .5, 1.05};
    clarao(Q, q, bocaCano, k, .42, (q * 37) % 180);
    bala(Q, q, bocaCano, {9.0, 2.5 + std::sin(q * .7) * 4.0, 1.6 + std::cos(q * .5) * .9}, k, 7);
  }
  selo_ato(Q, q, QS5_0 + 18, QS5_0 + 185, "ATO 3 • EMBOSCADA 1", "2 DE NOVEMBRO DE 1932", 960, 140);
  chamada16(Q, q, Q_S5_ZIG - 10, Q_S5_ZIG + 135, "TÁTICA DE GUERRILHA!", 146, 84, "#FFE25A");
  if (q >= Q_S5_ZIG + 55 && q < Q_S5_ZIG + 140) {
    exclama(Q, q, {-4.1, 1.1, 2.45}, Q_S5_ZIG + 58, "?", "#FFD23E", .85, 34);
    exclama(Q, q, {-3.1, .9, 2.35}, Q_S5_ZIG + 65, "?", "#FFD23E", .80, 34);
  }
}

// ================================================================== CENA 6: ATO 3B - EMBOSCADA 2 NA REPRESA & TRAVA! (2949..3467)
struct ElencoS6 {
  static constexpr double I = QS6_0 - 10, F1 = QS6_1 + 10;
  Ator maj{"major", V3{-4.1, 1.1, 0},
           {{I, G().r(50).D(.68, -.10).E(-.42, .85)}, {Q_S6_TRAVA, G().r(45).D(.82, -.72).E(-.82, -.72)}},
           {{I, "feliz"}, {Q_S6_TRAVA, "grita"}}, I, F1, Op().U(.62).sem(14)};
  Ator sol{"soldado", V3{-3.1, .8, 0},
           {{I, G().r(50).D(.55, .20).E(-.50, .25)}, {Q_S6_TRAVA, G().r(45).D(.75, -.52).E(-.70, -.48)}},
           {{I, Cara("feliz").b("dentes")}, {Q_S6_TRAVA, "grita"}}, I, F1, Op().U(.60).sem(15)};
  vector<Ema> bando;
  ElencoS6() {
    for (int i = 0; i < 8; i++) {
      double y = 1.1 + (i % 4) * 1.15 + (i / 4) * 1.45;
      double dx = (i / 4) * 1.35;
      bando.emplace_back(
        Caminho{
          {I, {8.5 + i * .9, y}},
          {Q_S6_FOGO, {1.4 + (i % 4) * 1.05 + dx, y}},
          {Q_S6_TRAVA + 20, {1.6 + (i % 4) * 1.05 + dx, y}},
          {F1, {16.5 + i * 1.1, y + .6}}
        },
        Gestos{{I, G()}, {Q_S6_TRAVA + 12, G().bico(.95).inc(-12).s(.9)}},
        vector<CaraEmaEm>{{I, CaraEma()}, {Q_S6_TRAVA + 10, CaraEma().olho("feliz").lingua(true)}},
        I, F1, OpEma().U(.60).dir(-1).sem(i + 60).passo(2.6));
    }
  }
};
inline void cena_S6(Quadro& Q, int q) {
  static ElencoS6 o;
  pinta(Q, q, o.maj, o.sol, o.bando);
  if (q >= Q_S6_FOGO && q < Q_S6_TRAVA) {
    int k = (q - Q_S6_FOGO) % 10;
    V3 bocaCano{-1.9, .5, 1.05};
    clarao(Q, q, bocaCano, k, .45, (q * 41) % 180);
    bala(Q, q, bocaCano, {2.6, 2.5, 1.2}, k, 6);
  }
  if (q >= Q_S6_TRAVA) {
    poeira(Q, q, [](double) { return V3(-2.3, .4, 1.15); }, .55, Q_S6_TRAVA, 6, Po().cont(Q_S6_TRAVA, QS6_1).vida(24).alfa(.85).cor({"#38343E", "#524C5A"}).seed(99));
  }
  selo_ato(Q, q, QS6_0 + 18, QS6_0 + 195, "ATO 3 • EMBOSCADA 2", "4 DE NOVEMBRO • REPRESA", 960, 140);
  estouro16(Q, q, Q_S6_TRAVA, Q_S6_TRAVA + 120, "TRAVA!", 960, 320, 760);
}

// ================================================================== CENA 7: ATO 3C - CAMINHAO & BATIDA NA CERCA (3467..3913)
struct ElencoS7 {
  static constexpr double I = QS7_0 - 10, F1 = QS7_1 + 10;
  Ator maj{"major",
           [](double q) { return V3(xs7(q) + .35, .15, 1.05 + sacode7(q)); },
           {{I, G().r(50).D(.65, -.15).E(-.42, .85)}, {Q_S7_BATE, G().r(40).D(.82, -.72).E(-.82, -.72)}},
           {{I, "bravo"}, {Q_S7_BATE, "grita"}}, I, F1, Op().U(.58).sem(16)};
  Ator sol{"soldado",
           [](double q) { return V3(xs7(q) - 1.55, .05, 1.05 + sacode7(q)); },
           {{I, G().r(50).D(.55, .15).E(-.55, .15)}, {Q_S7_BATE, G().r(40).D(.80, -.68).E(-.80, -.68)}},
           {{I, "grita"}, {Q_S7_BATE, "susto"}}, I, F1, Op().U(.58).sem(17)};
  Ema alvo{[](double q) {
             double x = xs7(min(q, double(Q_S7_BATE))) + 4.4 + (q > Q_S7_BATE ? (q - Q_S7_BATE) * .22 : .4 * std::sin(q * .12));
             return V3(x, -.4, 0);
           },
           {{I, G().cab(.05, -.05)}, {Q_S7_BATE - 20, G().bico(.9).inc(-10).s(.85)}},
           {{I, CaraEma().olho("feliz").lingua(true)}}, I, F1, OpEma().U(.62).dir(1).sem(77).passo(2.8)};
};
inline void cena_S7(Quadro& Q, int q) {
  static ElencoS7 o;
  pinta(Q, q, o.maj, o.sol, o.alvo);
  if (q >= Q_S7_FOGO && q < Q_S7_BATE - 8) {
    int k = (q - Q_S7_FOGO) % 8;
    V3 boca{xs7(q) - .2, .05, 1.72 + sacode7(q)};
    clarao(Q, q, boca, k, .40, (q * 53) % 180);
    bala(Q, q, boca, {xs7(q) + 9.0, -1.0 + std::sin(q * .9) * 3.0, 2.8 + std::cos(q * 1.1) * 1.4}, k, 6);
  }
  poeira(Q, q, [](double k) { return V3(xs7(k) - 2.6, 0, 0); }, 1.0, QS7_0, 8, Po().cont(QS7_0, Q_S7_BATE + 15).vida(20).alfa(.75).seed(55));
  selo_ato(Q, q, QS7_0 + 18, QS7_0 + 150, "ATO 3 • TENTATIVA 3", "O CAMINHÃO CAÇADOR", 960, 140);
  estouro16(Q, q, Q_S7_BATE, Q_S7_BATE + 75, "CRASH!", 960, 320, 740);
}

// ================================================================== CENA 8: ATO 4A - PARLAMENTO & RETIRADA (3913..4558)
struct ElencoS8 {
  static constexpr double I = QS8_0 - 10, F1 = QS8_1 + 10;
  Ator dep1{"deputado", V3{-2.6, 1.8, 0},
            {{I, G().r(30).D(.65, -.25).E(-.42, .85)}, {Q_S8_MEDALHA, G().r(25).D(.82, -.68).E(-.78, -.60)}, {Q_S8_RECUA, G().r(25).D(.60, -.10).E(-.42, .85)}},
            {{I, "feliz"}, {Q_S8_MEDALHA - 20, Cara("feliz").b("aberta")}}, I, F1, Op().U(.62).sem(18)};
  Ator dep2{"deputado2", V3{2.6, 1.8, 0},
            {{I, G().r(-30).E(-.65, -.20).D(.42, .85)}, {Q_S8_MEDALHA, G().r(-25).D(.78, -.62).E(-.82, -.68)}},
            {{I, Cara("feliz").b("aberta")}}, I, F1, Op().U(.62).sem(19)};
  Ator min{"ministro", V3{0.0, 2.2, 0},
           {{I, G().r(0).E(-.42, .85).D(.42, .85)}, {Q_S8_MEDALHA, G().r(0).E(-.42, .95).D(.42, .95).cab(12)}},
           {{I, "duvida"}, {Q_S8_RECUA, "triste"}}, I, F1, Op().U(.62).sem(20)};
  Ator maj{"major", V3{-5.5, 1.2, 0},
           {{I, G().r(-35).E(-.42, .90).D(.42, .90)}, {Q_S8_RECUA, G().r(-45).E(-.42, .95).D(.42, .95).cab(12)}},
           {{I, "triste"}}, I, F1, Op().U(.62).sem(21)};
};
inline void cena_S8(Quadro& Q, int q) {
  static ElencoS8 o;
  pinta(Q, q, o.dep1, o.dep2, o.min, o.maj);
  selo_ato(Q, q, QS8_0 + 18, Q_S8_MEDALHA - 5, "ATO 4 • PARLAMENTO AUSTRALIANO", "VIROU PIADA NACIONAL", 960, 140);
  chamada16(Q, q, Q_S8_MEDALHA, Q_S8_RECUA - 8, "“E AS MEDALHAS PARA AS EMAS?”", 150, 74, "#FFE25A");
  estouro16(Q, q, Q_S8_RECUA, Q_S8_RECUA + 62, "RECUA!", 960, 340, 740);
  placar_tiros(Q, q, Q_S8_RECUA + 55, QS8_1 - 8);
}

// ================================================================== CENA 9: ATO 4B - CERCAS REFORCADAS & RECOMPENSAS (4558..4868)
struct ElencoS9 {
  static constexpr double I = QS9_0 - 10, F1 = QS9_1 + 10;
  Ator f1{"fazendeiro", V3{-2.2, 1.0, 0},
          {{I, G().r(30).D(.65, -.15).E(-.42, .85)}, {QS9_0 + 120, G().r(25).D(.78, -.62).E(-.72, -.58)}},
          {{I, "feliz"}, {QS9_0 + 120, Cara("feliz").b("dentes")}}, I, F1, Op().U(.62).sem(22)};
  Ator f2{"fazendeira", V3{-.3, 1.1, 0},
          {{I, G().r(-30).E(-.65, -.15).D(.42, .85)}, {QS9_0 + 130, G().r(-25).D(.72, -.55).E(-.42, .85)}},
          {{I, Cara("feliz").b("dentes")}}, I, F1, Op().U(.60).sem(23)};
  Ema barrada{{{I, {6.5, 1.3}}, {QS9_0 + 110, {2.8, 1.5}, FREIO}, {F1, {2.7, 1.5}}},
              {{I, G()}, {QS9_0 + 115, G().cab(.05, -.12).inc(-15)}},
              {{I, CaraEma()}, {QS9_0 + 115, CaraEma().pu(.036).sobr(-.02, 10)}}, I, F1, OpEma().U(.62).dir(-1).sem(88)};
};
inline void cena_S9(Quadro& Q, int q) {
  static ElencoS9 o;
  pinta(Q, q, o.f1, o.f2, o.barrada);
  selo_ato(Q, q, QS9_0 + 18, QS9_1 - 15, "A SOLUÇÃO REAL", "CERCAS REFORÇADAS + RECOMPENSAS", 960, 140);
  if (q >= QS9_0 + 115 && q < QS9_0 + 200) exclama(Q, q, {2.8, 1.5, 2.35}, QS9_0 + 118, "?", "#FFD23E", .85, 36);
}

// ================================================================== CENA 10: ATO 5 - FECHAMENTO EPICO & PLACAR FINAL (4868..5390)
struct ElencoS10 {
  static constexpr double I = QS10_0 - 10, F1 = QS10_1 + 10;
  Ator maj{"major", V3{-2.2, 1.1, 0},
           {{I, G().r(45).D(.60, -.10).E(-.42, .85)}, {QS10_0 + 90, G().r(45).D(.75, -.68).E(-.42, .85)}, {Q_S10_PLACAR, G().r(35).E(-.42, .95).D(.42, .95).cab(12)}},
           {{I, "duvida"}, {QS10_0 + 90, "foco"}, {Q_S10_PLACAR, "triste"}}, I, F1, Op().U(.62).sem(24)};
  Ema campea{{{I, {2.2, 1.2, .44}}, {F1, {2.2, 1.2, .44}}},
             {{I, G().inc(-8)}, {QS10_0 + 120, G().cab(-.05, -.10).inc(-14).bico(.8).s(.9)}, {Q_S10_PLACAR, G().bico(1.0).inc(-16).s(1.0)}},
             {{I, CaraEma().olho("feliz").lingua(true)}},
             I, F1, OpEma().U(.74).dir(-1).coroa(true).chao(.44).sem(1)};
};
inline void cena_S10(Quadro& Q, int q) {
  static ElencoS10 o;
  pinta(Q, q, o.maj, o.campea);
  chamada16(Q, q, QS10_0 + 25, Q_S10_PLACAR - 15, "“COMO TANQUES DE GUERRA” :  MAJOR MEREDITH", 146, 62, "#FFE25A");
  placar16(Q, q, Q_S10_PLACAR, "EMAS", "AUSTRÁLIA");
}
