// tempos.hpp : marcadores de quadros (30 fps) sincronizados com a narracao PT-BR de 2m59s (5390 quadros).
#pragma once

constexpr int NQ = 5390;

// 10 cenas horizontais 16:9
constexpr int QS1_0 = 0,    QS1_1 = 645;   // 0:00.0 - 0:21.5 : Gancho (Australia 1932, 20 mil emas, 10 mil balas)
constexpr int QS2_0 = 645,  QS2_1 = 1056;  // 0:21.5 - 0:35.2 : Ato 1A (Campion, ex-soldados, Grande Depressao)
constexpr int QS3_0 = 1056, QS3_1 = 1684;  // 0:35.2 - 0:56.1 : Ato 1B (Invasao de 20 mil emas + coelhos)
constexpr int QS4_0 = 1684, QS4_1 = 2460;  // 0:56.1 - 1:22.0 : Ato 2  (Ministro Sir George Pearce, Major Meredith, Fox Movietone)
constexpr int QS5_0 = 2460, QS5_1 = 2949;  // 1:22.0 - 1:38.3 : Ato 3A (Emboscada 1 - 2 de Novembro, zigue-zague)
constexpr int QS6_0 = 2949, QS6_1 = 3467;  // 1:38.3 - 1:55.6 : Ato 3B (Emboscada 2 - 4 de Novembro, represa, TRAVA!)
constexpr int QS7_0 = 3467, QS7_1 = 3913;  // 1:55.6 - 2:10.4 : Ato 3C (Tentativa 3 - Caminhao + batida na cerca)
constexpr int QS8_0 = 3913, QS8_1 = 4558;  // 2:10.4 - 2:31.9 : Ato 4A (Parlamento "E as medalhas?" + Retirada 9.860 tiros)
constexpr int QS9_0 = 4558, QS9_1 = 4868;  // 2:31.9 - 2:42.3 : Ato 4B (Solucao real: cercas reforcadas + recompensas)
constexpr int QS10_0 = 4868, QS10_1 = 5390; // 2:42.3 - 2:59.6 : Ato 5  (Fechamento "Tanques de guerra" + Placar final)

// Eventos chave dentro das cenas (para sincronia de animacao e SFX)
constexpr int Q_S3_INVASAO = 1130;  // horizonte se mexe, 20 mil emas entram
constexpr int Q_S4_MINISTRO = 1875; // ministro bate na mesa e apresenta equipe
constexpr int Q_S5_FOGO = 2590;     // abertura de fogo em 2 de novembro
constexpr int Q_S5_ZIG = 2710;      // emas se dividem em zigue-zague
constexpr int Q_S6_FOGO = 3190;     // 3 rajadas curtas na represa
constexpr int Q_S6_TRAVA = 3238;    // metralhadora TRAVA!
constexpr int Q_S7_FOGO = 3620;     // tiros do caminhao sacudindo
constexpr int Q_S7_BATE = 3835;     // caminhao perde o controle e bate na cerca!
constexpr int Q_S8_MEDALHA = 4095;  // "E as medalhas?"
constexpr int Q_S8_RECUA = 4225;    // "Recua!" + contador 9.860 tiros
constexpr int Q_S10_PLACAR = 5210;  // Placar final EMAS 1 x 0 AUSTRALIA
