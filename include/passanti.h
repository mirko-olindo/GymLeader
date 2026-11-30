#ifndef GUARD_PASSANTI_H
#define GUARD_PASSANTI_H

// I PASSANTI: allenatori nuovi ogni giorno (src/passanti.c).
// Nella fila hanno il valore PASSANTE_IN_FILA, subito dopo i capipalestra.
#include "nomi_elite.h"
#define PASSANTE_IN_FILA QUANTI_IN_FILA

struct Trainer;
struct Pokemon;

bool32 TrainerEPassante(u32 trainerNum);
const struct Trainer *StrutturaPassante(u32 trainerNum);
u32 SquadraPassante(struct Pokemon *party, u32 trainerNum);
void MischiaPassanti(void);
void FacceDeiPassanti(void);
u16 DescriviPassante(void);

#endif // GUARD_PASSANTI_H
