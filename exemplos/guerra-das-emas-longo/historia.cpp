// historia.cpp : A Guerra das Emas (1932) :  Formato Longo Horizontal 16:9 (1920x1080, 2m59s, 5390 quadros).
#include "historia.hpp"
#include "personagens_16x9.hpp"
#include "som_longo.hpp"

inline vector<Clipe> cenas_longo() {
  Tons manha{.csombra = "#522C58", .esc = "#785C9A", .luz = "#FFE6BA", .ar = {"#F0BC8E", 10, 140, .14}, .florada = .20, .vinheta = .18};
  Tons meio {.csombra = "#5E2B48", .esc = "#805892", .luz = "#FFF0CE", .ar = {"#F2BE94", 12, 150, .12}, .florada = .22, .vinheta = .18};
  Tons inter{.csombra = "#3C283A", .esc = "#5A4458", .luz = "#FFE4B6", .ar = {"", 0, 1, 0}, .florada = .18, .vinheta = .22};
  Tons tarde{.csombra = "#5C2042", .esc = "#86466E", .luz = "#FFBE88", .ar = {"#EC9870", 10, 130, .18}, .florada = .26, .vinheta = .22};
  Tons poente{.csombra = "#4C1D46", .esc = "#7C3B68", .luz = "#FFB07A", .ar = {"#E28C70", 10, 120, .20}, .florada = .28, .vinheta = .24};

  return {
    // S1: Gancho (0..645) :  panoramica horizontal ampla do confronto exercito vs emas
    {.nome = "S1", .q0 = QS1_0, .q1 = QS1_1 + 10,
     .cam = {
       {QS1_0 - 10., {-2.2, -8.2, 1.95}, {0.2, 1.2, 1.20}, 1140},
       {210.,        {-0.4, -6.6, 1.65}, {0.4, 1.1, 1.25}, 1220},
       {430.,        { 1.4, -6.0, 1.52}, {0.0, 1.2, 1.25}, 1260},
       {QS1_1 + 15., { 2.8, -7.2, 1.85}, {-0.4, 1.4, 1.20}, 1160}
     },
     .sol = SOL_MANHA, .tons = manha, .fo = {{QS1_0, 7.5}, {QS1_1, 7.2}}, .mundo = lugar_S1, .cena = cena_S1},

    // S2: Ato 1A (645..1056) :  fazendeiros em Campion
    {.nome = "S2", .q0 = QS2_0 - 10, .q1 = QS2_1 + 10,
     .cam = {
       {QS2_0 - 15., {-2.2, -6.4, 1.75}, {0.0, 1.1, 1.18}, 1200},
       {840.,        { 0.0, -5.6, 1.58}, {0.0, 1.1, 1.22}, 1260},
       {QS2_1 + 15., { 2.0, -6.1, 1.68}, {0.1, 1.2, 1.18}, 1210}
     },
     .sol = SOL_MANHA, .tons = manha, .fo = {{QS2_0, 6.8}, {QS2_1, 6.5}}, .mundo = lugar_S2, .cena = cena_S2},

    // S3: Ato 1B (1056..1684) :  invasao das 20.000 emas + coelhos
    {.nome = "S3", .q0 = QS3_0 - 10, .q1 = QS3_1 + 10,
     .cam = {
       {QS3_0 - 15., {-3.2, -7.4, 1.90}, {0.0, 2.0, 1.15}, 1140},
       {1280.,       {-0.6, -6.8, 1.55}, {0.5, 2.2, 1.18}, 1180},
       {1480.,       { 1.8, -6.2, 1.45}, {0.8, 1.6, 1.05}, 1220},
       {QS3_1 + 15., { 3.2, -7.2, 1.75}, {0.2, 1.8, 1.15}, 1150}
     },
     .sol = SOL_MEIO, .tons = meio,
     .treme = {{double(Q_S3_INVASAO + 20), .016, 18}, {1320., .014, 16}, {1480., .012, 14}},
     .fo = {{QS3_0, 8.0}, {QS3_1, 7.2}}, .mundo = lugar_S3, .cena = cena_S3},

    // S4: Ato 2 (1684..2460) :  Ministro Sir George Pearce -> panning para Major Meredith & Fox Movietone
    {.nome = "S4", .q0 = QS4_0 - 10, .q1 = QS4_1 + 10,
     .cam = {
       {QS4_0 - 15., {-3.2, -4.6, 1.65}, {-2.6, 1.6, 1.25}, 1260},
       {Q_S4_MINISTRO + 60., {-1.8, -4.2, 1.60}, {-1.5, 1.6, 1.28}, 1280},
       {2130.,       { 2.2, -4.6, 1.62}, { 2.8, 1.6, 1.28}, 1220},
       {QS4_1 + 15., { 3.8, -4.8, 1.68}, { 3.9, 1.5, 1.25}, 1200}
     },
     .sol = V3{-.2, .5, -.8}, .tons = inter, .fo = {{QS4_0, 6.0}, {QS4_1, 6.2}}, .mundo = lugar_S4, .cena = cena_S4},

    // S5: Ato 3A (2460..2949) :  Emboscada 1 (2 de Novembro)
    {.nome = "S5", .q0 = QS5_0 - 10, .q1 = QS5_1 + 10,
     .cam = {
       {QS5_0 - 15., {-2.8, -7.2, 1.75}, {-0.8, 1.6, 1.15}, 1150},
       {Q_S5_ZIG,    {-0.2, -7.6, 1.82}, { 1.4, 2.2, 1.18}, 1130},
       {QS5_1 + 15., { 2.2, -6.4, 1.55}, { 0.2, 1.4, 1.22}, 1200}
     },
     .sol = SOL_MEIO, .tons = meio,
     .treme = {{double(Q_S5_FOGO), .015, 10}, {double(Q_S5_FOGO + 25), .015, 10}, {double(Q_S5_FOGO + 55), .014, 10}},
     .fo = {{QS5_0, 7.6}, {QS5_1, 6.8}}, .mundo = lugar_S5, .cena = cena_S5},

    // S6: Ato 3B (2949..3467) :  Emboscada 2 na represa + TRAVA!
    {.nome = "S6", .q0 = QS6_0 - 10, .q1 = QS6_1 + 10,
     .cam = {
       {QS6_0 - 15., {-1.5, -7.5, 1.85}, { 0.8, 2.4, 1.15}, 1150},
       {Q_S6_FOGO,   {-2.4, -6.0, 1.60}, {-0.4, 1.6, 1.18}, 1220},
       {Q_S6_TRAVA + 35., {-2.9, -5.2, 1.55}, {-2.2, 1.0, 1.20}, 1290},
       {QS6_1 + 15., { 1.2, -7.6, 1.85}, { 2.4, 2.4, 1.18}, 1140}
     },
     .sol = SOL_MEIO, .tons = meio,
     .treme = {{double(Q_S6_FOGO), .014, 8}, {double(Q_S6_TRAVA), .038, 9}},
     .fo = {{QS6_0, 8.2}, {Q_S6_TRAVA, 6.0}, {QS6_1, 8.4}}, .mundo = lugar_S6, .cena = cena_S6},

    // S7: Ato 3C (3467..3913) :  Caminhao perseguindo a ema e batendo na cerca!
    {.nome = "S7", .q0 = QS7_0 - 10, .q1 = QS7_1 + 10,
     .cam = {
       {QS7_0 - 15., {-1.2, -7.5, 1.85}, { 0.6, 0.0, 1.35}, 1120},
       {3680.,       { 1.4, -6.6, 1.60}, { 1.4, 0.0, 1.32}, 1180},
       {Q_S7_BATE,   { 2.6, -6.8, 1.65}, { 1.8, 0.0, 1.30}, 1160},
       {QS7_1 + 15., { 4.2, -7.6, 1.90}, { 2.2, 0.0, 1.25}, 1140}
     },
     .sol = SOL_TARDE, .tons = tarde,
     .treme = {{double(Q_S7_FOGO), .014, 14}, {double(Q_S7_FOGO + 50), .016, 16}, {double(Q_S7_BATE), .055, 16}},
     .segue = [](double q) { return V3(xs7(q), 0, 0); },
     .fo = {{QS7_0, 7.2}, {QS7_1, 7.6}}, .mundo = lugar_S7, .cena = cena_S7},

    // S8: Ato 4A (3913..4558) :  Parlamento rindo + Retirada 9.860 tiros
    {.nome = "S8", .q0 = QS8_0 - 10, .q1 = QS8_1 + 10,
     .cam = {
       {QS8_0 - 15., { 2.0, -5.8, 1.85}, { 0.6, 1.8, 1.28}, 1180},
       {Q_S8_MEDALHA + 20., { 0.2, -5.0, 1.68}, { 0.0, 1.8, 1.30}, 1240},
       {Q_S8_RECUA + 30., {-2.2, -5.4, 1.72}, {-2.0, 1.5, 1.25}, 1210},
       {QS8_1 + 15., {-5.2, -6.6, 1.88}, {-3.4, 1.6, 1.28}, 1140}
     },
     .sol = V3{0, .5, -.85}, .tons = inter, .fo = {{QS8_0, 7.2}, {QS8_1, 7.0}}, .mundo = lugar_S8, .cena = cena_S8},

    // S9: Ato 4B (4558..4868) :  Cercas reforcadas & Recompensas
    {.nome = "S9", .q0 = QS9_0 - 10, .q1 = QS9_1 + 10,
     .cam = {
       {QS9_0 - 15., {-2.0, -6.4, 1.72}, { 0.2, 1.5, 1.22}, 1180},
       {QS9_0 + 150., { 0.6, -5.8, 1.62}, { 0.6, 1.5, 1.24}, 1220},
       {QS9_1 + 15., { 2.0, -6.5, 1.78}, { 0.4, 1.6, 1.20}, 1180}
     },
     .sol = SOL_MANHA, .tons = manha, .fo = {{QS9_0, 7.4}, {QS9_1, 7.4}}, .mundo = lugar_S9, .cena = cena_S9},

    // S10: Ato 5 (4868..5390) :  Por do sol epico, "Tanques de guerra" & Placar Final
    {.nome = "S10", .q0 = QS10_0 - 10, .q1 = QS10_1 - 1,
     .cam = {
       {QS10_0 - 15., {-2.4, -6.4, 1.58}, {-0.2, 1.2, 1.28}, 1220},
       {5080.,        { 0.0, -5.8, 1.48}, { 0.4, 1.2, 1.38}, 1240},
       {Q_S10_PLACAR, { 1.4, -6.4, 1.55}, { 0.8, 1.2, 1.45}, 1180},
       {QS10_1 + 15., { 2.8, -7.4, 1.85}, { 0.5, 1.2, 1.42}, 1140}
     },
     .sol = SOL_POENTE, .tons = poente,
     .treme = {{double(Q_S10_PLACAR + 18), .024, 6}, {double(Q_S10_PLACAR + 36), .018, 6}},
     .fo = {{QS10_0, 7.2}, {QS10_1, 7.8}}, .mundo = lugar_S10, .cena = cena_S10},
  };
}

inline vector<Emenda> trocas_longo() {
  return {
    {"S1", "S2", double(QS2_0),  1, 0, "trigo"},
    {"S2", "S3", double(QS3_0),  1, 0, "tronco"},
    {"S3", "S4", double(QS4_0),  1, 0, "caixotes"},
    {"S4", "S5", double(QS5_0),  1, 0, "sacos"},
    {"S5", "S6", double(QS6_0),  1, 0, "tronco2"},
    {"S6", "S7", double(QS7_0),  1, 0, "sacos"},
    {"S7", "S8", double(QS8_0), -1, 0, "caixotes"},
    {"S8", "S9", double(QS9_0),  1, 0, "trigo"},
    {"S9", "S10", double(QS10_0), 1, 0, "tronco"}
  };
}

Historia historia() {
  elenco_guerra_longo();
  return {.nq = NQ, .clipes = cenas_longo(), .emendas = trocas_longo(), .som = audio::som_longo};
}
