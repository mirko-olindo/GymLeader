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
#include "nomi_elite.h"
#include "event_data.h"
#include "random.h"
#include "string_util.h"
#include "text.h"
#include "atti.h"
#include "traguardi.h"
#include "fotografo.h"
extern u8 gEliteForzato;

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

// IL PRIMO E' MIRMO. Prima erano Justina e poi Mirmo, e Justina tornava ogni
// giorno finche' non la battevi: un muro, sempre lo stesso. Adesso si comincia
// da Mirmo; chi ti batte si riposa (vedi EliteTiHaBattuto) e dopo arriva un
// altro. Lui torna piu' avanti, quando lo pesca l'urna.
static const u8 sOrdineFisso[] = { ELITE_ERBA };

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
    u32 perso = VarGet(VAR_ELITE_PERSO);   // 1+indice, 0 nessuno

    for (i = 0; i < TIPI_DA_APRIRE; i++)
        if (!FlagGet(sFlagTipo[i]))
            chiusi[quanti++] = i;

    if (quanti == 0)
        return ELITE_TUTTI_APERTI;

    // TI HA BATTUTO DA POCO: per qualche giorno soli sfidanti. Ci si allena,
    // si cresce, e l'Elite si riprova piu' avanti.
    if (VarGet(VAR_GIORNO) < VarGet(VAR_ELITE_PAUSA))
        return ELITE_A_RIPOSO;

    // prima Mirmo, se e' ancora chiuso e non e' lui che ti ha appena battuto
    scelto = TIPI_DA_APRIRE;
    // il menu di prova puo' imporne uno (src/prova.c)
    if (gEliteForzato != 0)
    {
        scelto = gEliteForzato - 1;
        gEliteForzato = 0;
        goto scelto_fatto;
    }
    for (i = 0; i < ARRAY_COUNT(sOrdineFisso); i++)
    {
        if (!FlagGet(sFlagTipo[sOrdineFisso[i]]) && perso != sOrdineFisso[i] + 1)
        {
            scelto = sOrdineFisso[i];
            break;
        }
    }
    // poi a sorte, ma non quello che ti ha appena battuto (se c'e' altro)
    if (scelto == TIPI_DA_APRIRE)
    {
        u32 j, altri = 0;

        for (j = 0; j < quanti; j++)
            if (chiusi[j] + 1 != perso)
                chiusi[altri++] = chiusi[j];
        if (altri == 0)
            altri = quanti;     // e' rimasto solo lui: tocca a lui
        scelto = chiusi[Random() % altri];
    }
scelto_fatto:
    // il prossimo dopo il riposo e' gia' un altro: il ricordo si cancella
    VarSet(VAR_ELITE_PERSO, 0);
    if (MODO_COLLAUDO) DebugPrintf("ELITE: oggi il tipo %d (allenatore %d)", scelto, PRIMO_ELITE_IN_FILA + scelto);
    VarSet(VAR_ELITE_TIPO, scelto);
    VarSet(VAR_SFIDA_4, PRIMO_ELITE_IN_FILA + scelto);
    return ELITE_OGGI;
}

// Un Elite ti ha battuto. Riposa lui e riposi tu: i prossimi giorni sono di
// sfidanti normali, e il prossimo Elite sara' un altro.
void EliteTiHaBattuto(u32 quale)
{
    if (AttoCorrente() == ATTO_LEGA)
        return;
    VarSet(VAR_ELITE_PERSO, quale + 1);
    // oggi e' gia' andato; dal giorno dopo, GIORNI_SENZA_ELITE di riposo
    VarSet(VAR_ELITE_PAUSA, VarGet(VAR_GIORNO) + 1 + GIORNI_SENZA_ELITE);
}

// L'hai battuto: quel tipo e' tuo per la prossima corsa.
// SI GUARDA CHI HAI BATTUTO, non cosa era stato sorteggiato.
//
// Prima leggeva VAR_ELITE_TIPO, che riempie SorteggiaElite. Ma alla Lega gli
// Elite non passano di li': arrivano dall'urna, e quella variabile teneva
// ancora il valore di giorni prima. Battendone uno il gioco annunciava di
// aver aperto un tipo che avevi gia', e per giunta ne diceva un altro.
//
// Il numero di chi hai appena battuto sta in VAR_0x8000, che lo script
// dell'esito riempie sempre. Restituisce FALSE se quel tipo era gia' aperto,
// cosi' l'annuncio non si fa.
u16 SbloccaTipoElite(void)
{
    u32 chi = VarGet(VAR_0x8000), quale;

    // conta per i traguardi: torneo e spedizioni (src/traguardi.c)
    EliteBattutoInCorsa();

    if (chi < PRIMO_ELITE_IN_FILA || chi >= PRIMO_ELITE_IN_FILA + TIPI_DA_APRIRE)
    {
        gSpecialVar_Result = FALSE;
        return FALSE;
    }
    quale = chi - PRIMO_ELITE_IN_FILA;
    if (FlagGet(sFlagTipo[quale]))
    {
        gSpecialVar_Result = FALSE;   // era gia' tuo
        return FALSE;
    }
    FlagSet(sFlagTipo[quale]);
    if (MODO_COLLAUDO) DebugPrintf("ELITE: aperto il tipo %d", quale);
    StringCopy(gStringVar1, sNomiTipo[quale]);
    gSpecialVar_Result = TRUE;
    return TRUE;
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
    // il fotografo, scena 3: anche il primo giorno, due Elite in testa
    if (FotografoScena() == 3)
    {
        VarSet(VAR_SFIDA_0, PRIMO_ELITE_IN_FILA + 3);    // DRAGO
        VarSet(VAR_SFIDA_1, PRIMO_ELITE_IN_FILA + 11);   // PEPO
    }
}
