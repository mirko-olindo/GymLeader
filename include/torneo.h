#ifndef GUARD_TORNEO_H
#define GUARD_TORNEO_H

#include "elite.h"

// IL TORNEO DEI CAPIPALESTRA
//
// Quando il tuo Pokemon piu' forte arriva a un certo livello, la Lega ti
// invita. Otto partecipanti, tu e sette degli otto capipalestra di Hoenn:
// tre turni, e chi perde e' fuori. Fuori sul serio — la corsa finisce li'.
//
// Vincere promuove: la palestra sale di grado e comincia il secondo atto.

#define CAPIPALESTRA   8
#define IN_TABELLONE  (CAPIPALESTRA + TIPI_DA_APRIRE)
#define TURNI_TORNEO   3

// dove sta il torneo: 0 non invitato, 1 invitato, 2 in corso, 3 vinto
#define TORNEO_NIENTE   0
#define TORNEO_INVITATO 1
#define TORNEO_IN_CORSO 2
#define TORNEO_VINTO    3

u16 TempoDelTorneo(void);
void SorteggiaTorneo(void);
void AvversarioDelTurno(void);
void PremioPromozione(void);
void FineDellaCorsa(void);
void SalvaLaPartita(void);
void TornaInPalestra(void);

#endif // GUARD_TORNEO_H
