#pragma once
// Timing and 2D localized text config for EN (30 FPS)
inline constexpr int NQ = 1086;
inline constexpr int QA0 = 0,   QA1 = 130; // fala q3..117
inline constexpr int QB0 = 130, QB1 = 344; // fala q140..329 (1932@148, 20k@207)
inline constexpr int QC0 = 344, QC1 = 530; // fala q355..517 (Lewis@450, 10k@485)
inline constexpr int QD0 = 530, QD1 = 708; // fala q540..696 (50km/h@602)
inline constexpr int QE0 = 708, QE1 = 848; // fala q720..836 (jammed@733, truck@751)
inline constexpr int QF0 = 848, QF1 = 1086; // fala q859..1037 (retreated@917, score@959, emus1@986, aus0@1010)

inline constexpr int Q_B_ANO    = 148;
inline constexpr int Q_B_20MIL  = 207;
inline constexpr int Q_C_LEWIS  = 450;
inline constexpr int Q_C_10MIL  = 485;
inline constexpr int Q_D_50KMH  = 602;
inline constexpr int Q_E_TRAVA  = 733;
inline constexpr int Q_E_TIRO   = 808;
inline constexpr int Q_F_RECUO  = 917;
inline constexpr int Q_F_PLACAR = 964;

inline constexpr const char* TXT_TITULO   = "THE EMU WAR";
inline constexpr const char* TXT_ANO      = "AUSTRALIA, 1932";
inline constexpr const char* TXT_20MIL    = "20,000 EMUS";
inline constexpr const char* TXT_10MIL    = "10,000 ROUNDS";
inline constexpr const char* TXT_50KMH    = "50 KM/H";
inline constexpr const char* TXT_TRAVOU   = "JAMMED!";
inline constexpr const char* TXT_PLACAR   = "FINAL SCORE";
inline constexpr const char* TXT_LADO_E   = "EMUS";
inline constexpr const char* TXT_LADO_A   = "AUSTRALIA";
