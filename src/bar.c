// IL BAR — chi c'e' stasera.
//
// Il bar mostra CINQUE persone fra tutte quelle che hai battuto. Non venti:
// gli sprite scelti a tempo di gioco vengono da una riserva di dieci, e ogni
// avventore ne consuma due, uno lui e uno il suo Pokemon simbolo.
//
// CHI C'E' DIPENDE DAL GIORNO, e non e' scritto da nessuna parte.
// Di variabili libere nel gioco non ne resta nemmeno una, quindi la
// compagnia di stasera non si puo' ricordare: si RICALCOLA. Stesso giorno e
// stesse persone battute danno sempre lo stesso risultato, quindi chi apre la
// porta e chi poi ci parla vedono la stessa gente. E siccome il giorno
// avanza, la compagnia gira da sola: gente diversa ogni sera, gratis.

#include "global.h"
#include "atti.h"
#include "bar.h"
#include "config/palestra.h"
#include "constants/flags.h"
#include "constants/event_objects.h"
#include "elite.h"
#include "event_data.h"
#include "string_util.h"
#include "overworld.h"
#include "field_screen_effect.h"
#include "constants/maps.h"
#include "torneo.h"
#include "nomi_bar.h"

// Il bar riempie un array da QUANTI_AL_BAR con tutti gli Elite piu' tutti i
// capipalestra: se le due liste in monta_bar.py e quelle vere si scollano,
// si scrive oltre la fine. Meglio che non compili.
STATIC_ASSERT(QUANTI_AL_BAR == TIPI_DA_APRIRE + CAPIPALESTRA, il_bar_non_ci_sta);
STATIC_ASSERT(POSTI_AL_BAR <= QUANTI_AL_BAR, piu_posti_che_avventori);
// Il codice fa 'FLAG_AVVENTORE_0 + posto' e 'VAR_OBJ_GFX_ID_0 + posto': se
// quegli indirizzi smettessero di essere consecutivi si accenderebbero le
// flag di qualcun altro, in silenzio.
STATIC_ASSERT(FLAG_AVVENTORE_4 - FLAG_AVVENTORE_0 == 4, avventori_non_consecutivi);
STATIC_ASSERT(VAR_OBJ_GFX_ID_9 - VAR_OBJ_GFX_ID_0 == 9, sprite_non_consecutivi);


// Chi hai battuto, in ordine fisso: prima i dodici Elite, poi gli otto
// capipalestra. L'ordine e' quello delle tabelle in monta_bar.py.
static u32 CompagniaDiStasera(u8 *fuori)
{
    u32 i, quanti = 0;

    for (i = 0; i < TIPI_DA_APRIRE; i++)
        if (TipoSbloccato(TIPI_APERTI_SUBITO + i))
            fuori[quanti++] = i;
    for (i = 0; i < CAPIPALESTRA; i++)
        if (CapoGiaBattuto(i))
            fuori[quanti++] = TIPI_DA_APRIRE + i;
    return quanti;
}

// Il posto n di stasera: chi ci siede, oppure NESSUNO.
u32 ChiSiedeAl(u32 posto)
{
    u8 gente[QUANTI_AL_BAR];
    u32 quanti = CompagniaDiStasera(gente);

    if (posto >= POSTI_AL_BAR || quanti == 0)
        return NESSUNO;
    if (quanti <= POSTI_AL_BAR)
        return posto < quanti ? gente[posto] : NESSUNO;
    // piu' gente che posti: si scorre di uno al giorno, cosi' col tempo li
    // rivedi tutti invece di trovare sempre gli stessi cinque
    return gente[(VarGet(VAR_GIORNO) + posto) % quanti];
}

// All'ingresso: si accendono i posti occupati e si sceglie ogni sprite.
void ApreIlBar(void)
{
    u32 posto;

    for (posto = 0; posto < POSTI_AL_BAR; posto++)
    {
        u32 chi = ChiSiedeAl(posto);

        if (chi == NESSUNO)
        {
            // la flag ALZATA nasconde l'oggetto: il posto resta vuoto
            FlagSet(FLAG_AVVENTORE_0 + posto);
            continue;
        }
        FlagClear(FLAG_AVVENTORE_0 + posto);
        VarSet(VAR_OBJ_GFX_ID_0 + posto, sSpriteAlBar[chi]);
        VarSet(VAR_OBJ_GFX_ID_5 + posto, sSimboloAlBar[chi]);
    }
}

// Con chi stai parlando: lo script passa il posto e riceve la persona.
//
// RESTITUISCE il valore, non lo lascia in gSpecialVar_Result: 'specialvar'
// scrive nella variabile quello che la funzione RITORNA. Dichiarata void, la
// variabile riceveva quel che restava nel registro — l'indirizzo del nome
// appena copiato — e lo script cadeva sempre sul ramo "qui non c'e' nessuno".
// Al bar non parlava nessuno e non si poteva sfidare nessuno.
u16 AvventoreDelPosto(void)
{
    u32 chi = ChiSiedeAl(VarGet(VAR_0x8000));

    if (chi != NESSUNO)
        StringCopy(gStringVar1, sNomiAlBar[chi]);
    gSpecialVar_Result = chi;
    return chi;
}

// LA PORTA DI CASA.
//
// Al bar si entra da cinque citta' diverse — quella la sceglie la palestra a
// inizio corsa — e la stessa porta deve riportarti nella tua. Non si puo'
// scrivere una destinazione fissa nella mappa: si mette qui, ogni volta che
// il bar si apre, e le uscite la seguono.
//
// La tabella sPortaInCitta la genera monta_bar.py: le stesse coordinate
// agganciano la porta in citta' e ti riportano fuori, e scritte due volte
// prima o poi divergono.

// L'USCITA. Warpa a mano, senza toccare il passaggio dinamico.
//
// Prima il bar scriveva li' la sua destinazione — ma di passaggio dinamico ce
// n'e' UNO SOLO in tutto il salvataggio, e la palestra ci mette il proprio
// per far funzionare la sua porta in citta'. Uscendo dal bar quella porta
// portava di nuovo fuori dal bar, e in palestra non si rientrava piu'.
//
// Adesso il bar si porta la destinazione da solo e non tocca niente di
// condiviso.
void UsciDalBar(void)
{
    u32 citta = VarGet(VAR_CITTA);

    if (citta >= ARRAY_COUNT(sPortaInCitta))
        citta = 0;
    SetWarpDestination(sPortaInCitta[citta].gruppo, sPortaInCitta[citta].numero,
                       WARP_ID_NONE, sPortaInCitta[citta].x, sPortaInCitta[citta].y);
    DoWarp();
    ResetInitialPlayerAvatarState();
}

// Chi hai appena battuto nel torneo. Gli Elite li segna gia' SbloccaTipoElite
// quando apri il loro tipo; i capipalestra invece non li segnava nessuno, e
// senza questo il bar non li avrebbe visti arrivare mai.
void SegnaChiHaiBattuto(void)
{
    u32 chi = VarGet(VAR_TORNEO_1);

    if (chi < CAPIPALESTRA)
        SegnaCapoPerNumero(chi);
    else if (chi < IN_TABELLONE)
        SbloccaTipoPerNumero(chi - CAPIPALESTRA);
}

// SOLO PER GUARDARE IL BAR. Con nessuno battuto il locale e' vuoto, e vuoto
// non si capisce se funziona. Con PROVA_BAR spento non fa nulla.
void ProvaRiempiIlBar(void)
{
#if PROVA_BAR
    u32 i;

    for (i = 0; i < 4; i++)
        SbloccaTipoPerNumero(i);
    for (i = 0; i < 4; i++)
        SegnaCapoPerNumero(i);
#endif
}
