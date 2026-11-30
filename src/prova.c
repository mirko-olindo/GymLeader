// IL MENU DI PROVA — voce PROVA nel menu Start, solo con MODO_PROVA.
//
// Per arrivare in pochi secondi a quello che in gioco richiede ore: il
// rivale, la voce dei leggendari, un Elite preciso, una sorpresa. Prima di
// distribuire il gioco: MODO_PROVA a FALSE (include/config/palestra.h) e la
// voce sparisce.

#include "global.h"
#include "config/palestra.h"
#include "event_data.h"
#include "elite.h"
#include "rivale.h"
#include "sorprese.h"

EWRAM_DATA u8 gEliteForzato = 0;      // 1+indice, 0 nessuno (lo legge elite.c)
EWRAM_DATA u8 gSorpresaForzata = 0;   // SORPRESA_*, 0 nessuna (sorprese.c)
EWRAM_DATA u8 gInterruzioneForzata = 0;   // INTERRUZIONE_*, dopo la prossima lotta

static const u16 sFlagTipi[] = {
    FLAG_TIPO_00, FLAG_TIPO_01, FLAG_TIPO_02, FLAG_TIPO_03, FLAG_TIPO_04, FLAG_TIPO_05,
    FLAG_TIPO_06, FLAG_TIPO_07, FLAG_TIPO_08, FLAG_TIPO_09, FLAG_TIPO_10, FLAG_TIPO_11,
};

// il prossimo giorno in cui bussa il rivale diventa oggi
void ProvaRivale(void)
{
    u32 d = VarGet(VAR_GIORNO);

    if (d < RIVALE_DAL)
        d = RIVALE_DAL;
    while ((d - RIVALE_DAL) % RIVALE_OGNI != 0)
        d++;
    VarSet(VAR_GIORNO, d);
    FlagClear(FLAG_RIVALE_OGGI);
}

void ProvaFama(void)
{
    VarSet(VAR_FAMA, 250);
    VarSet(VAR_RISPETTO, 120);
}

void ProvaTipi(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFlagTipi); i++)
        FlagSet(sFlagTipi[i]);
}

// VAR_0x8004: quale Elite (0..11)
void ProvaElite(void)
{
    gEliteForzato = gSpecialVar_0x8004 + 1;
    VarSet(VAR_ELITE_PAUSA, 0);
    VarSet(VAR_ELITE_PERSO, 0);
}

extern u8 gPassantiForzati;

void ProvaPassanti(void)
{
    gPassantiForzati = 1;
}

// VAR_0x8004: quale interruzione (INTERRUZIONE_*)
void ProvaInterruzione(void)
{
    gInterruzioneForzata = gSpecialVar_0x8004;
    FlagClear(FLAG_INTERRUZIONE_OGGI);
}

// VAR_0x8004: quale sorpresa (SORPRESA_*)
void ProvaSorpresa(void)
{
    gSorpresaForzata = gSpecialVar_0x8004;
    FlagClear(FLAG_SORPRESA_OGGI);
}
