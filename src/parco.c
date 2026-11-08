// IL PARCO LOTTA — chi c'e'.
//
// Ci sono tutti quelli che hai battuto, e nessun altro. Non serve ricordarlo
// da nessuna parte: gli Elite battuti sono i tipi che hai aperto, i
// capipalestra caduti hanno la loro flag, e tutte e due le cose passano da
// una corsa all'altra. Il Parco legge quelle, ogni volta che ci entri.
//
// L'ordine e' quello di monta_bar.TUTTI: prima i dodici Elite, poi gli otto
// capipalestra. Lo stesso del bar, cosi' le battute restano agganciate.

#include "global.h"
#include "atti.h"
#include "elite.h"
#include "event_data.h"
#include "torneo.h"
#include "nomi_parco.h"

STATIC_ASSERT(QUANTI_AL_PARCO == TIPI_DA_APRIRE + CAPIPALESTRA, il_parco_non_torna);

static bool32 BattutoDaTe(u32 i)
{
    if (i < TIPI_DA_APRIRE)
        return TipoSbloccato(TIPI_APERTI_SUBITO + i);
    return CapoGiaBattuto(i - TIPI_DA_APRIRE);
}

// All'ingresso, prima che gli oggetti nascano: la flag ALZATA nasconde.
void PreparaParco(void)
{
    u32 i;

    for (i = 0; i < QUANTI_AL_PARCO; i++)
    {
        if (BattutoDaTe(i))
            FlagClear(sFlagParco[i]);
        else
            FlagSet(sFlagParco[i]);
    }
}

// Per il custode: quanti ne hai mandati qui. RESTITUISCE (specialvar).
u16 QuantiAlParco(void)
{
    u32 i, quanti = 0;

    for (i = 0; i < QUANTI_AL_PARCO; i++)
        if (BattutoDaTe(i))
            quanti++;
    return quanti;
}
