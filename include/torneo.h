#ifndef GUARD_TORNEO_H
#define GUARD_TORNEO_H

#include "elite.h"
#include "nomi_elite.h"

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

// I tre avversari stanno tutti in una variabile sola: di variabili libere nel
// gioco non ne restano. Venti possibili vogliono cinque bit, tre turni ne
// vogliono quindici, e in una variabile ce ne stanno sedici.
//
// La larghezza sta QUI e non in due posti: chi imballa e chi spacchetta la
// leggevano ognuno per conto suo, e leggendone quattro invece di cinque il
// secondo e il terzo turno pescavano un avversario a caso.
#define BIT_PER_AVVERSARIO   5
#define MASCHERA_AVVERSARIO  ((1 << BIT_PER_AVVERSARIO) - 1)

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
void VittoriaDellaCorsa(void);
void SalvaLaPartita(void);
void TornaInPalestra(void);
void ProvaPreparaTorneo(void);
u32 TettoSquadraAvversaria(void);

#endif // GUARD_TORNEO_H
