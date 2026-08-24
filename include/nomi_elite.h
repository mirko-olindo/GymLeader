// generato da assets/tools/monta_sfidanti.py — non si tocca a mano
#ifndef GUARD_NOMI_ELITE_H
#define GUARD_NOMI_ELITE_H

#define QUANTI_ELITE 12

// Dove comincia ognuno dentro la fila. Gli script e il codice
// contano su questi numeri: scriverli a mano vuol dire che il
// giorno che si aggiunge uno sfidante smettono di tornare.
#define QUANTI_SFIDANTI     28
#define PRIMO_ELITE_IN_FILA 29
#define PRIMO_CAPO_IN_FILA  41
#define QUANTI_CAPI         8
#define QUANTI_IN_FILA      49

// Il numero di allenatore di un Elite, dal suo posto nella lista.
// Scritto a mano si rompe il giorno che si aggiunge uno sfidante:
// gli Elite slittano tutti in avanti e il numero indica qualcun altro.
#define TRAINER_ELITE(e)    (SFIDANTE_PRIMO + PRIMO_ELITE_IN_FILA - 1 + (e))

static const u8 sNomiElite[QUANTI_ELITE][12] = {
    _("MIRMO"),   // Erba
    _("ODILLA"),   // Psico
    _("JUSTINA"),   // Buio
    _("DRAGO"),   // Drago
    _("TITO"),   // Lotta
    _("ALDA"),   // Volante
    _("GERO"),   // Terra
    _("PIETRO"),   // Roccia
    _("NINO"),   // Coleottero
    _("VELA"),   // Veleno
    _("GELA"),   // Ghiaccio
    _("NORMA"),   // Normale
};

#endif // GUARD_NOMI_ELITE_H
