// GLI ELITE E I TIPI CHE APRONO
//
// Ogni quattro giornate il quinto della fila e' un Elite: un tipo suo, una
// squadra vera di quel tipo, e batterlo apre quel tipo per la corsa dopo.
//
// E' l'unico motivo serio per ricominciare. Una flag globale che sblocca
// tutto in un colpo non e' un motivo: e' un interruttore.

#include "global.h"
#include "constants/flags.h"
#include "config/palestra.h"
#include "elite.h"
#include "event_data.h"
#include "random.h"
#include "string_util.h"
#include "text.h"

// Una flag per tipo. La tabella invece di FLAG_TIPO_00 + i: gli indirizzi
// oggi sono consecutivi, ma nessuno lo garantisce dopo il prossimo strumento
// che cerca uno spazio libero.
static const u16 sFlagTipo[TIPI_DA_APRIRE] = {
    FLAG_TIPO_00, FLAG_TIPO_01, FLAG_TIPO_02, FLAG_TIPO_03,
    FLAG_TIPO_04, FLAG_TIPO_05, FLAG_TIPO_06, FLAG_TIPO_07,
    FLAG_TIPO_08, FLAG_TIPO_09, FLAG_TIPO_10, FLAG_TIPO_11,
};

// I nomi come li vede il giocatore, nello stesso ordine di sTipiScelti a
// partire dalla settima posizione.
static const u8 sNomiTipo[TIPI_DA_APRIRE][12] = {
    _("ERBA"), _("PSICO"), _("BUIO"), _("DRAGO"), _("LOTTA"), _("VOLANTE"),
    _("TERRA"), _("ROCCIA"), _("COLEOTTERO"), _("VELENO"), _("GHIACCIO"), _("NORMALE"),
};

// indiceTipo e' la posizione in sTipiScelti: i primi sei sono sempre aperti.
bool32 TipoSbloccato(u32 indiceTipo)
{
    if (indiceTipo < TIPI_APERTI_SUBITO)
        return TRUE;
    indiceTipo -= TIPI_APERTI_SUBITO;
    if (indiceTipo >= TIPI_DA_APRIRE)
        return FALSE;
    return FlagGet(sFlagTipo[indiceTipo]);
}

// Sceglie l'Elite di oggi fra i tipi ANCORA CHIUSI: mandarti addosso l'Elite
// di un tipo che hai gia' aperto non offrirebbe niente.
// Restituisce FALSE se li hai aperti tutti — allora tocca all'asso.
u16 SorteggiaElite(void)
{
    u32 chiusi[TIPI_DA_APRIRE], quanti = 0, i, scelto;

    for (i = 0; i < TIPI_DA_APRIRE; i++)
        if (!FlagGet(sFlagTipo[i]))
            chiusi[quanti++] = i;

    if (quanti == 0)
        return FALSE;

    // LA PRIMA E' SEMPRE JUSTINA. Finche' non hai aperto nemmeno un tipo,
    // l'Elite che arriva e' quella del Buio: una faccia che si ricorda, e un
    // muro che insegna subito che gli Elite non si abbattono a spallate.
    // Dalla seconda in poi si sorteggia.
    if (quanti == TIPI_DA_APRIRE && !FlagGet(sFlagTipo[ELITE_BUIO]))
        scelto = ELITE_BUIO;
    else
        scelto = chiusi[Random() % quanti];
    if (MODO_COLLAUDO) DebugPrintf("ELITE: oggi il tipo %d (allenatore %d)", scelto, PRIMO_ELITE + scelto);
    VarSet(VAR_ELITE_TIPO, scelto);
    VarSet(VAR_SFIDA_4, PRIMO_ELITE + scelto);
    return TRUE;
}

// L'hai battuto: quel tipo e' tuo per la prossima corsa.
void SbloccaTipoElite(void)
{
    u32 quale = VarGet(VAR_ELITE_TIPO);

    if (quale >= TIPI_DA_APRIRE)
        return;
    FlagSet(sFlagTipo[quale]);
    if (MODO_COLLAUDO) DebugPrintf("ELITE: aperto il tipo %d", quale);
    StringCopy(gStringVar1, sNomiTipo[quale]);
}

// Serve alla fine della corsa: i tipi aperti sono l'unica cosa che
// sopravvive al ricominciare.
void SbloccaTipoPerNumero(u32 i)
{
    if (i < TIPI_DA_APRIRE)
        FlagSet(sFlagTipo[i]);
}

// SOLO PER GUARDARE GLI ELITE. Il primo giorno il tutorial impone lo
// sfidante piu' facile: giusto, si impara come si fa senza perdere. Ma per
// vedere in faccia un Elite toccava vincere quattro volte. Con
// PROVA_ELITE_SUBITO spento questo non fa nulla.
void ProvaEliteInTesta(void)
{
#if PROVA_ELITE_SUBITO
    VarSet(VAR_SFIDA_0, VarGet(VAR_SFIDA_4));
#endif
}
