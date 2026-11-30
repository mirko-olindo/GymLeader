#ifndef GUARD_PREMIO_H
#define GUARD_PREMIO_H

#define PREMIO_POKEMON   0
#define PREMIO_STRUMENTO 1

// Che premio si offre: lo script lo mette in VAR_PREMIO prima di aprire la
// schermata, e la schermata lo riporta a zero.
#define PREMIO_MODO_NORMALE  0   // tre del tuo tipo (a volte un ospite)
#define PREMIO_MODO_OSPITI   1   // la spedizione: tre di altri tipi
#define PREMIO_MODO_LEGGENDA 2   // la voce: tre leggendari
#define PREMIO_MODO_RARO     3   // dopo l'asso: piu' forti, uno cromatico

// Le carte della bacheca
#define CARTA_PIENA        0
#define CARTA_ASSO         1
#define CARTA_ALLENAMENTO  2
#define CARTA_SPEDIZIONE   3
#define CARTA_VOCE         4
#define QUANTE_CARTE       5

void CB2_SchermataPremio(void);
void ApriSchermataPremio(void);
void CB2_SchermataPassivo(void);
void ApriSchermataPassivo(void);
u16 TempoDelPassivo(void);
void ApriBacheca(void);
void MettiAsso(void);
void AllenaSquadra(void);
void ModoPremioDopoLotta(void);

void DaiStrumentoAlMon(void);
void SostituisciConPremio(void);
void ConsegnaSpecie(u32 specie, u32 livello, bool32 cromatico);
u32 PescaSquadraDelTipo(const u8 *tipi, u32 quantiTipi, u16 *fuori, u32 quanti);

#endif // GUARD_PREMIO_H
