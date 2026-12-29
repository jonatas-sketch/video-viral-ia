#pragma once
// Configuracao de timing e textos 2D para PT-BR (30 FPS)
inline constexpr int NQ = 1076;
inline constexpr int QA0 = 0,   QA1 = 112; // fala q3..98
inline constexpr int QB0 = 112, QB1 = 332; // fala q120..320 (1932@139, 20mil@205)
inline constexpr int QC0 = 332, QC1 = 524; // fala q342..512 (Lewis@452, 10mil@484)
inline constexpr int QD0 = 524, QD1 = 686; // fala q534..674 (50km/h@600)
inline constexpr int QE0 = 686, QE1 = 846; // fala q697..834 (travaram@712, caminhao@734)
inline constexpr int QF0 = 846, QF1 = 1076; // fala q857..1028 (recuou@920, placar@956, emas1@984, aus0@1003)

inline constexpr int Q_B_ANO    = 139;
inline constexpr int Q_B_20MIL  = 205;
inline constexpr int Q_C_LEWIS  = 452;
inline constexpr int Q_C_10MIL  = 484;
inline constexpr int Q_D_50KMH  = 600;
inline constexpr int Q_E_TRAVA  = 712;
inline constexpr int Q_E_TIRO   = 795;
inline constexpr int Q_F_RECUO  = 918;
inline constexpr int Q_F_PLACAR = 960;

inline constexpr const char* TXT_TITULO   = "GUERRA DAS EMAS";
inline constexpr const char* TXT_ANO      = "AUSTRÁLIA, 1932";
inline constexpr const char* TXT_20MIL    = "20.000 EMAS";
inline constexpr const char* TXT_10MIL    = "10.000 BALAS";
inline constexpr const char* TXT_50KMH    = "50 KM/H";
inline constexpr const char* TXT_TRAVOU   = "TRAVOU!";
inline constexpr const char* TXT_PLACAR   = "PLACAR FINAL";
inline constexpr const char* TXT_LADO_E   = "EMAS";
inline constexpr const char* TXT_LADO_A   = "AUSTRÁLIA";
