// I TRE ATTI — chi bussa alla porta, e quanto costa perdere.
//
// La giornata e' sempre la stessa: cinque nomi in fila, uno dietro l'altro.
// A cambiare e' chi sono, e cosa succede se cadi.
//
// L'atto non e' una variabile: si legge dalle flag che gia' esistono, cosi'
// non c'e' un terzo posto dove puo' andare fuori sincrono.

#include "global.h"
#include "atti.h"
#include "bar.h"
#include "config/palestra.h"
#include "constants/flags.h"
#include "constants/opponents.h"
#include "elite.h"
#include "passanti.h"
#include "fotografo.h"
#include "event_data.h"
#include "random.h"
#include "sprite.h"
#include "string_util.h"
#include "torneo.h"
#include "nomi_elite.h"

// LE STESSE QUANTITA', CONTATE IN DUE POSTI.
//
// I numeri generati da monta_sfidanti.py e quelli scritti a mano nelle
// intestazioni devono coincidere: se qualcuno aggiunge un tredicesimo Elite,
// QUANTI_ELITE diventa 13 e TIPI_DA_APRIRE resta 12, e da li' in poi si
// legge e si scrive oltre la fine di sFlagTipo. Non darebbe nessun errore:
// darebbe flag sbagliate, e settimane per capire perche'.
//
// Meglio che non compili.
// LO SPAZIO DELLE FLAG DEGLI ALLENATORI.
//
// Ogni allenatore ha una flag che ricorda se l'hai battuto. Aggiungendone
// piu' di quanti ce ne stanno, le flag di troppo finiscono sulle flag DI
// SISTEMA — il menu START, le medaglie, le citta' visitate — e nessuno se ne
// accorge, perche' e' solo aritmetica che sfora: la compilazione riesce
// benissimo. E' successo, e il difetto e' rimasto in giro per giorni.
//
// Adesso non compila.
STATIC_ASSERT(TRAINERS_COUNT <= MAX_TRAINERS_COUNT, gli_allenatori_sfondano_le_flag);

// Il posto degli Elite nella fila viene SOLO dal generatore: qualunque copia
// scritta a mano resta indietro il giorno che si aggiunge uno sfidante, e il
// gioco manda in campo la persona sbagliata senza dire niente.
STATIC_ASSERT(PRIMO_ELITE_IN_FILA == QUANTI_SFIDANTI + 1, gli_elite_non_cominciano_li_2);

STATIC_ASSERT(QUANTI_ELITE == TIPI_DA_APRIRE, gli_elite_contati_due_volte);
STATIC_ASSERT(QUANTI_CAPI == CAPIPALESTRA, i_capi_contati_due_volte);
STATIC_ASSERT(QUANTI_IN_FILA == PRIMO_CAPO_IN_FILA + QUANTI_CAPI, la_fila_non_torna);
STATIC_ASSERT(PRIMO_ELITE_IN_FILA == QUANTI_SFIDANTI + 1, gli_elite_non_cominciano_li);

// I posti della fila, in fila: VAR_SFIDA_0 e' il primo.
static const u16 sPostiInFila[] = {
    VAR_SFIDA_0, VAR_SFIDA_1, VAR_SFIDA_2, VAR_SFIDA_3, VAR_SFIDA_4,
};
#define POSTI_IN_FILA ARRAY_COUNT(sPostiInFila)

// Le giornate della Lega, contate una per flag.
//
// Un contatore vorrebbe una variabile, e di variabili libere non ne resta
// nemmeno una in tutto il gioco. Otto flag invece si trovano: se ne alza una
// per giornata sopravvissuta, e contarle e' il contatore.
static const u16 sFlagGiornataLega[] = {
    FLAG_LEGA_0, FLAG_LEGA_1, FLAG_LEGA_2, FLAG_LEGA_3,
    FLAG_LEGA_4, FLAG_LEGA_5, FLAG_LEGA_6, FLAG_LEGA_7,
};

static const u16 sFlagCapoBattuto[QUANTI_CAPI] = {
    FLAG_CAPO_0, FLAG_CAPO_1, FLAG_CAPO_2, FLAG_CAPO_3,
    FLAG_CAPO_4, FLAG_CAPO_5, FLAG_CAPO_6, FLAG_CAPO_7,
};

u16 AttoCorrente(void)
{
    if (FlagGet(FLAG_ATTO_III))
        return ATTO_LEGA;
    if (FlagGet(FLAG_PROMOSSO))
        return ATTO_TITOLO;
    return ATTO_PALESTRA;
}

// Il prossimo che viene a prenderti il posto: si va in ordine, dal piu'
// debole. Non a sorte — l'atto II e' una scala, e una scala si sale.
// Restituisce QUANTI_CAPI se li hai battuti tutti.
u16 CapoDelGiorno(void)
{
    u32 i;

    for (i = 0; i < QUANTI_CAPI; i++)
        if (!FlagGet(sFlagCapoBattuto[i]))
            return i;
    return QUANTI_CAPI;
}

// --- chi bussa oggi ---------------------------------------------------------
// La giornata della Lega: cinque nomi, e TUTTI DIVERSI.
//
// Pescando uno per volta capitava lo stesso due volte nella stessa giornata,
// e la seconda lotta non sarebbe nemmeno partita: trainerbattle guarda la
// flag dell'allenatore, e dopo la prima e' gia' alzata. Si sarebbe visto
// come un posto della fila che si salta da solo.
static void CinqueDiRiguardo(void)
{
    u32 urna[QUANTI_ELITE + QUANTI_CAPI], quanti = 0, i;

    for (i = 0; i < QUANTI_ELITE; i++)
        if (TipoSbloccato(TIPI_APERTI_SUBITO + i))
            urna[quanti++] = PRIMO_ELITE_IN_FILA + i;
    for (i = 0; i < QUANTI_CAPI; i++)
        urna[quanti++] = PRIMO_CAPO_IN_FILA + i;

    for (i = 0; i < POSTI_IN_FILA; i++)
    {
        u32 preso;

        if (quanti == 0)        // non ne restano: il posto resta a uno qualunque
            break;
        preso = Random() % quanti;
        VarSet(sPostiInFila[i], urna[preso]);
        urna[preso] = urna[--quanti];
    }
}

// Riempie i cinque posti. La chiama lo script al posto delle sue estrazioni,
// perche' la composizione della giornata adesso dipende dall'atto e negli
// script non ci si ragiona.
//
// Restituisce l'atto, cosi' lo script sa gia' con chi ha a che fare.
u16 SorteggiaGiornata(void)
{
    u32 atto = AttoCorrente(), i, capo, posto;

    // IL FONDO DELLA GIORNATA: gente qualunque, e TUTTA DIVERSA.
    //
    // Pescando uno per volta capitava lo stesso due volte nella stessa
    // giornata — e la seconda lotta non sarebbe nemmeno partita, perche'
    // trainerbattle guarda la flag dell'allenatore e dopo la prima e' gia'
    // alzata. Si vedeva come un posto della fila che si salta da solo, e come
    // 'ci sono sempre i soliti'.
    {
        u8 urna[QUANTI_SFIDANTI];
        u32 quanti = QUANTI_SFIDANTI;

        for (i = 0; i < QUANTI_SFIDANTI; i++)
            urna[i] = i;
        for (i = 0; i < POSTI_IN_FILA && quanti > 0; i++)
        {
            u32 preso = Random() % quanti;

            VarSet(sPostiInFila[i], urna[preso]);
            urna[preso] = urna[--quanti];
        }
    }

    // qualche posto va a uno sconosciuto (src/passanti.c)
    MischiaPassanti();

    if (atto == ATTO_LEGA)
    {
        // Alla Lega non bussa piu' nessun ragazzino: solo gente che ha un
        // nome. Ogni giornata e' cinque volte quello che prima era il quinto.
        CinqueDiRiguardo();
        return atto;
    }

    // L'ELITE OGNI GIORNATA, sempre il penultimo o l'ultimo della fila.
    //
    // Quattro sfidanti qualunque e un Elite: e' il ritmo della giornata, non
    // un premio della fortuna. Prima ne bussava uno ogni quattro giornate, e
    // con l'esperienza che corre il torneo arrivava prima che ne avessi visti
    // due — mentre sono loro il motivo per cui una corsa si rigioca, perche'
    // ognuno apre un tipo.
    //
    // Nell'atto II il quinto posto e' gia' occupato da chi viene a prenderti
    // il posto, quindi l'Elite si sposta al quarto: tre normali, un Elite, un
    // capopalestra. Gli Elite continuano ad aprire tipi anche mentre difendi
    // il titolo.
    posto = (atto == ATTO_TITOLO) ? POSTI_IN_FILA - 2 : POSTI_IN_FILA - 1;
    switch (SorteggiaElite())
    {
    case ELITE_OGGI:
        VarSet(sPostiInFila[posto], VarGet(VAR_SFIDA_4));
        break;
    case ELITE_TUTTI_APERTI:
        VarSet(sPostiInFila[posto], QUANTI_SFIDANTI);   // aperti tutti: l'asso
        break;
    default:
        break;      // ELITE_A_RIPOSO: il posto resta a uno sfidante qualunque
    }

    if (atto == ATTO_TITOLO)
    {
        // In fondo alla giornata, quello venuto a prenderti il posto.
        capo = CapoDelGiorno();
        if (capo < QUANTI_CAPI)
            VarSet(VAR_SFIDA_4, PRIMO_CAPO_IN_FILA + capo);
    }
    // il fotografo, scena 3: due Elite in testa, per vedere Mega e battute
    if (FotografoScena() == 3)
    {
        VarSet(VAR_SFIDA_0, PRIMO_ELITE_IN_FILA + 3);    // DRAGO, Mega Salamence
        VarSet(VAR_SFIDA_1, PRIMO_ELITE_IN_FILA + 11);   // PEPO, Mega Kangaskhan
    }
    if (MODO_COLLAUDO)
        DebugPrintf("GIORNATA: atto %d, fila %d %d %d %d %d", atto,
                    VarGet(VAR_SFIDA_0), VarGet(VAR_SFIDA_1), VarGet(VAR_SFIDA_2),
                    VarGet(VAR_SFIDA_3), VarGet(VAR_SFIDA_4));
    return atto;
}

// --- quanto costa perdere ---------------------------------------------------
// Contro uno sfidante qualunque si perde rispetto e si va avanti. Contro chi
// e' venuto a prenderti il posto, no: quello se lo prende.
u16 SconfittaFatale(void)
{
    u32 chi = VarGet(VAR_0x8000);

    // un Elite ti ha battuto: si riposa, e per un po' tornano gli sfidanti
    if (chi >= PRIMO_ELITE_IN_FILA && chi < PRIMO_ELITE_IN_FILA + TIPI_DA_APRIRE)
        EliteTiHaBattuto(chi - PRIMO_ELITE_IN_FILA);

    switch (AttoCorrente())
    {
    case ATTO_PALESTRA:
        return FALSE;                       // si perde e si va avanti
    case ATTO_TITOLO:
        // solo chi viene per il posto (un passante no)
        return chi >= PRIMO_CAPO_IN_FILA && chi != PASSANTE_IN_FILA;
    default:
        // ALLA LEGA CHIUNQUE. Entrando nell'atto III il gioco dice "da qui in
        // avanti ogni sconfitta e' l'ultima", e qui invece contava solo la
        // sconfitta contro un capopalestra: cadere contro un Elite costava
        // rispetto e via, come una giornata qualunque. Il gioco prometteva
        // una cosa e ne faceva un'altra, ed e' il modo peggiore di sbagliare.
        return TRUE;
    }
}

// Battuto: quel capopalestra non torna. Quando finiscono, comincia l'atto III.
// RESTITUISCE, perche' lo script la legge con specialvar. Vale TRUE una
// volta sola in tutta la corsa: quando cade l'ottavo.
u16 SegnaCapoBattuto(void)
{
    u32 chi = VarGet(VAR_0x8000);
    bool32 ultimo;

    if (chi < PRIMO_CAPO_IN_FILA || chi >= PRIMO_CAPO_IN_FILA + QUANTI_CAPI)
    {
        gSpecialVar_Result = FALSE;
        return FALSE;
    }
    FlagSet(sFlagCapoBattuto[chi - PRIMO_CAPO_IN_FILA]);

    ultimo = (CapoDelGiorno() == QUANTI_CAPI && !FlagGet(FLAG_ATTO_III));
    if (ultimo)
        FlagSet(FLAG_ATTO_III);
    gSpecialVar_Result = ultimo;
    return ultimo;
}

// Per la fine della corsa: leggere e riscrivere chi era gia' caduto, senza
// che nessun altro debba sapere in quali flag stanno.
bool32 CapoGiaBattuto(u32 i)
{
    return i < QUANTI_CAPI && FlagGet(sFlagCapoBattuto[i]);
}

void SegnaCapoPerNumero(u32 i)
{
    if (i < QUANTI_CAPI)
        FlagSet(sFlagCapoBattuto[i]);
}

// Una giornata alla Lega e' finita, e sei ancora in piedi.
//
// Si chiama SOLO quando la fila e' arrivata in fondo da sola: chiudere la
// giornata a meta' dal funzionario non conta, perche' non hai affrontato
// nessuno. Restituisce a quante sei arrivato.
u16 GiornataDiLega(void)
{
    u32 fatte = 0, i;

    if (AttoCorrente() != ATTO_LEGA)
        return 0;
    for (i = 0; i < ARRAY_COUNT(sFlagGiornataLega); i++)
        if (FlagGet(sFlagGiornataLega[i]))
            fatte++;
    if (fatte < ARRAY_COUNT(sFlagGiornataLega))
        FlagSet(sFlagGiornataLega[fatte]), fatte++;

    if (MODO_COLLAUDO) DebugPrintf("LEGA: giornata %d di %d", fatte, GIORNATE_ALLA_LEGA);
    ConvertIntToDecimalStringN(gStringVar1, fatte, STR_CONV_MODE_LEFT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, GIORNATE_ALLA_LEGA, STR_CONV_MODE_LEFT_ALIGN, 2);
    gSpecialVar_Result = fatte;
    return fatte;
}

// SPIA: quanti posti sprite sono occupati. Ne esistono 64 in tutto, e quando
// finiscono il gioco si ferma con "out of sprite slots". Serve a vedere se
// crescono di lotta in lotta invece di tornare al loro posto.
u16 QuantiSprite(void)
{
    u32 i, usati = 0;

    for (i = 0; i < MAX_SPRITES; i++)
        if (gSprites[i].inUse)
            usati++;
    DebugPrintf("SPRITE: %d occupati su %d", usati, MAX_SPRITES);
    gSpecialVar_Result = usati;
    return usati;
}
