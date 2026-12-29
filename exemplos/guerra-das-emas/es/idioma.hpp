#pragma once
// Configuracion de timing y textos 2D para ES (30 FPS)
inline constexpr int NQ = 1075;
inline constexpr int QA0 = 0,   QA1 = 122; // fala q4..108
inline constexpr int QB0 = 122, QB1 = 335; // fala q132..322 (1932@148, 20mil@213)
inline constexpr int QC0 = 335, QC1 = 514; // fala q346..501 (Lewis@444, 10mil@477)
inline constexpr int QD0 = 514, QD1 = 685; // fala q525..673 (50km/h@589)
inline constexpr int QE0 = 685, QE1 = 836; // fala q696..822 (trabaron@713, camion@728)
inline constexpr int QF0 = 836, QF1 = 1075; // fala q848..1027 (retiro@909, marcador@945, emues1@976, aus0@1002)

inline constexpr int Q_B_ANO    = 148;
inline constexpr int Q_B_20MIL  = 213;
inline constexpr int Q_C_LEWIS  = 444;
inline constexpr int Q_C_10MIL  = 477;
inline constexpr int Q_D_50KMH  = 589;
inline constexpr int Q_E_TRAVA  = 713;
inline constexpr int Q_E_TIRO   = 797;
inline constexpr int Q_F_RECUO  = 909;
inline constexpr int Q_F_PLACAR = 955;

inline constexpr const char* TXT_TITULO   = "GUERRA DE LOS EMÚES";
inline constexpr const char* TXT_ANO      = "AUSTRALIA, 1932";
inline constexpr const char* TXT_20MIL    = "20.000 EMÚES";
inline constexpr const char* TXT_10MIL    = "10.000 BALAS";
inline constexpr const char* TXT_50KMH    = "50 KM/H";
inline constexpr const char* TXT_TRAVOU   = "¡TRABADA!";
inline constexpr const char* TXT_PLACAR   = "MARCADOR FINAL";
inline constexpr const char* TXT_LADO_E   = "EMÚES";
inline constexpr const char* TXT_LADO_A   = "AUSTRALIA";
