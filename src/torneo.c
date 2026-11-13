// IL TORNEO DEI CAPIPALESTRA — e la fine della corsa.

#include "global.h"
#include "config/palestra.h"
#include "battle_setup.h"
#include "constants/opponents.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "elite.h"
#include "event_data.h"
#include "load_save.h"
#include "save.h"
#include "main.h"
#include "new_game.h"
#include "overworld.h"
#include "creazione.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "text.h"
#include "field_screen_effect.h"
#include "palestre.h"
#include "nomi_elite.h"
#include "atti.h"
#include "torneo.h"
#include "leggende.h"

static const u8 sNomiCapi[CAPIPALESTRA][12] = {
    _("PETRA"), _("ROVIGO"), _("MAX"), _("FIAMMETTA"),
    _("NORMAN"), _("VOLANTE"), _("OLIVIA"), _("SPARTACO"),
};

// Un leggendario per ogni tipo, nell'ordine di sTipiScelti. Se in questa
// versione del gioco non esiste, il premio salta il Pokemon e resta il
// passivo: meglio niente che una specie che non c'e'.
//
// Erano mezzi sbagliati: allo Spettro toccava Latios, al Buio Houndoom, alla
// Lotta Machamp, al Coleottero Heracross, al Veleno Crobat. Adesso uno vero
// per tipo; dove di leggendari non ce n'e' (Coleottero, Veleno) c'e' il piu'
// vicino che esista.
static const u16 sLeggendari[18] = {
    SPECIES_ENTEI, SPECIES_SUICUNE, SPECIES_RAIKOU, SPECIES_GIRATINA_ALTERED,
    SPECIES_REGISTEEL, SPECIES_XERNEAS, SPECIES_VIRIZION, SPECIES_MEWTWO,
    SPECIES_YVELTAL, SPECIES_RAYQUAZA, SPECIES_ZAMAZENTA_HERO, SPECIES_TORNADUS_INCARNATE,
    SPECIES_GROUDON, SPECIES_REGIROCK, SPECIES_GENESECT, SPECIES_OKIDOGI,
    SPECIES_REGICE, SPECIES_REGIGIGAS,
};

// --- l'invito ---------------------------------------------------------------
// Arriva quando il tuo piu' forte tocca il livello: e' una soglia che si vede
// arrivare, e ti lascia il tempo di prepararti.
u16 TempoDelTorneo(void)
{
    u32 i, massimo = 0;

    if (VarGet(VAR_TORNEO) != TORNEO_NIENTE)
        return FALSE;
    for (i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        u32 liv = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL, NULL);

        if (liv > massimo)
            massimo = liv;
    }
    return massimo >= LIVELLO_TORNEO;
}

// --- il tabellone -----------------------------------------------------------
// Tre avversari diversi, sorteggiati fra gli otto: due tornei non sono mai
// uguali, e uno resta sempre fuori. Stanno tutti e tre in una variabile sola,
// quattro bit per uno: di variabili libere nel gioco non ne restano molte.
// Nel tabellone entrano gli otto capipalestra E GLI ELITE CHE HAI GIA'
// BATTUTO. Sono facce che ti sei guadagnato: e' giusto rivederle, e rende il
// torneo diverso a ogni corsa invece che sempre gli stessi otto.
//
// Cinque bit per avversario (venti possibili), tre avversari: quindici bit,
// e stanno in una variabile sola. Di variabili libere non ne restano.
void SorteggiaTorneo(void)
{
    u32 urna[CAPIPALESTRA + TIPI_DA_APRIRE], quanti = 0, i, imballo = 0;

    for (i = 0; i < CAPIPALESTRA; i++)
        urna[quanti++] = i;
    for (i = 0; i < TIPI_DA_APRIRE; i++)
        if (TipoSbloccato(TIPI_APERTI_SUBITO + i))
            urna[quanti++] = CAPIPALESTRA + i;

    for (i = 0; i < TURNI_TORNEO && quanti > 0; i++)
    {
        u32 preso = Random() % quanti;

        imballo |= urna[preso] << (i * BIT_PER_AVVERSARIO);
        urna[preso] = urna[--quanti];
    }
    VarSet(VAR_TORNEO_0, imballo);
    VarSet(VAR_TORNEO_TURNO, 0);
    VarSet(VAR_TORNEO, TORNEO_IN_CORSO);
    if (MODO_COLLAUDO)
        DebugPrintf("TORNEO: parto con %d Pokemon, il primo ha %d PS su %d",
                    CalculatePlayerPartyCount(),
                    GetMonData(&gPlayerParty[0], MON_DATA_HP, NULL),
                    GetMonData(&gPlayerParty[0], MON_DATA_MAX_HP, NULL));
    FlagSet(FLAG_TORNEO);
}

// Chi tocca adesso: si spacchetta il turno e si mette il nome in VAR_1.
//
// CINQUE BIT, come li ha imballati SorteggiaTorneo. Qui ne leggeva quattro:
// il primo turno usciva giusto per caso (i primi cinque bit cominciano da
// zero come i primi quattro), il secondo e il terzo pescavano a meta' fra un
// avversario e l'altro. Un torneo di tre turni sbagliava gli ultimi due.
void AvversarioDelTurno(void)
{
    u32 turno = VarGet(VAR_TORNEO_TURNO);
    u32 chi = (VarGet(VAR_TORNEO_0) >> (turno * BIT_PER_AVVERSARIO)) & MASCHERA_AVVERSARIO;

    if (chi >= IN_TABELLONE)
        chi = 0;
    VarSet(VAR_TORNEO_1, chi);
    // Gli Elite entrano nel tabellone da IN_TABELLONE in giu': sono facce che
    // ti sei guadagnato battendole, e il torneo e' il posto dove tornano.
    // Qui venivano schiacciati tutti sul capopalestra numero zero, cioe'
    // sparivano: nel tabellone c'era sempre e solo PETRA al posto loro.
    if (chi < CAPIPALESTRA)
        StringCopy(gStringVar1, sNomiCapi[chi]);
    else
        StringCopy(gStringVar1, sNomiElite[chi - CAPIPALESTRA]);
    if (MODO_COLLAUDO) DebugPrintf("TORNEO: turno %d contro il numero %d (%s)", turno, chi, gStringVar1);
}

// --- la vittoria ------------------------------------------------------------
void PremioPromozione(void)
{
    u32 tipo = VarGet(VAR_TIPO);
    u32 specie;

    if (MODO_COLLAUDO) DebugPrintf("TORNEO: VINTO, promosso");
    FlagSet(FLAG_PROMOSSO);
    VarSet(VAR_TORNEO, TORNEO_VINTO);
    FlagClear(FLAG_TORNEO);

    // il leggendario del tuo tipo, se in questa versione esiste
    specie = sLeggendari[(tipo >= 1 && tipo <= 18) ? tipo - 1 : 0];
    if (IsSpeciesEnabled(specie) && CalculatePlayerPartyCount() < PARTY_SIZE)
    {
        ScriptGiveMon(specie, LivelloSfidanteOggi(), ITEM_NONE);
        StringCopy(gStringVar1, GetSpeciesName(specie));
        gSpecialVar_Result = TRUE;
    }
    else
    {
        gSpecialVar_Result = FALSE;   // squadra piena o specie assente
    }
}

// --- la fine della corsa ----------------------------------------------------
// Perdere un turno del torneo chiude la corsa. Si ricomincia da capo, ma i
// tipi aperti dagli Elite RESTANO: sono l'unica cosa che passa da una corsa
// all'altra, ed e' il motivo per rigiocare.
void FineDellaCorsa(void)
{
    bool8 tipi[TIPI_DA_APRIRE];
    bool8 capi[QUANTI_CAPI];
    u8 registro[BYTE_REGISTRO];
    u32 i;

    for (i = 0; i < TIPI_DA_APRIRE; i++)
        tipi[i] = TipoSbloccato(TIPI_APERTI_SUBITO + i);
    // I capipalestra battuti restano battuti. Non danno vantaggi — la corsa
    // nuova ricomincia dall'atto I e li rivedrai tutti — ma restano al bar.
    // Il bar e' la memoria di chi hai steso, e una memoria che si azzera
    // ogni volta non e' una memoria.
    for (i = 0; i < QUANTI_CAPI; i++)
        capi[i] = CapoGiaBattuto(i);
    // e il registro delle leggende: la collezione non si azzera
    ConservaRegistro(registro);

    if (MODO_COLLAUDO) DebugPrintf("TORNEO: corsa finita, si ricomincia");
    NewGameInitData();            // azzera tutto, salvataggio compreso

    for (i = 0; i < TIPI_DA_APRIRE; i++)
        if (tipi[i])
            SbloccaTipoPerNumero(i);
    for (i = 0; i < QUANTI_CAPI; i++)
        if (capi[i])
            SegnaCapoPerNumero(i);

    RipristinaRegistro(registro);
    AzzeraCreazione();
    SetMainCallback2(CB2_CreazioneCapopalestra);
}

// LA CORSA VINTA.
//
// Uguale alla fine cattiva nella meccanica — si ricomincia da capo — ma non
// nel senso. Qui si porta via tutto quello che si e' aperto, e la memoria di
// esserci riusciti almeno una volta.
void VittoriaDellaCorsa(void)
{
    bool8 tipi[TIPI_DA_APRIRE];
    bool8 capi[QUANTI_CAPI];
    u8 registro[BYTE_REGISTRO];
    u32 i;

    for (i = 0; i < TIPI_DA_APRIRE; i++)
        tipi[i] = TipoSbloccato(TIPI_APERTI_SUBITO + i);
    for (i = 0; i < QUANTI_CAPI; i++)
        capi[i] = CapoGiaBattuto(i);
    ConservaRegistro(registro);

    if (MODO_COLLAUDO) DebugPrintf("LEGA: corsa VINTA");
    NewGameInitData();

    for (i = 0; i < TIPI_DA_APRIRE; i++)
        if (tipi[i])
            SbloccaTipoPerNumero(i);
    for (i = 0; i < QUANTI_CAPI; i++)
        if (capi[i])
            SegnaCapoPerNumero(i);
    FlagSet(FLAG_CORSA_VINTA);

    RipristinaRegistro(registro);
    AzzeraCreazione();
    SetMainCallback2(CB2_CreazioneCapopalestra);
}

// Salvare qui non e' un vezzo: i tipi aperti dagli Elite vivono nel
// salvataggio, e senza scriverli su disco una corsa finita male se li
// porterebbe via.
void SalvaLaPartita(void)
{
    TrySavingData(SAVE_NORMAL);
}

// Il ritorno in palestra: la mappa dipende dal tipo, quindi il warp lo
// prepara il codice come fa l'ingresso a inizio partita.
void TornaInPalestra(void)
{
    u32 tipo = VarGet(VAR_TIPO);

    if (tipo < 1 || tipo > ARRAY_COUNT(sPalestreDelTipo))
        tipo = 1;
    // DALLA PORTA, non sulla postazione. La giornata la apre un trigger che
    // sta sulla postazione, e i trigger scattano quando ci si SALE: chi ci
    // atterra sopra non lo fa scattare. Rientrando dalla porta, rimettersi al
    // posto e' di nuovo un passo, e la giornata riparte.
    VarSet(VAR_FASE, 0);
    SetWarpDestination(sPalestreDelTipo[tipo - 1].gruppo,
                       sPalestreDelTipo[tipo - 1].numero, WARP_ID_NONE,
                       sPalestreDelTipo[tipo - 1].ingressoX,
                       sPalestreDelTipo[tipo - 1].ingressoY);
    DoWarp();
    ResetInitialPlayerAvatarState();
}

// LA PORTA DI CASA.
//
// La palestra non ha warp propri: si entra e si esce via codice. In citta'
// la porta e' un warp "dinamico", cioe' con la destinazione decisa a
// runtime — ma nessuno la impostava, quindi uscendo si restava fuori per
// sempre. Qui la si arma appena prima di uscire: da quel momento la porta
// sa dove riportarti, e vale anche dopo aver spento e riacceso, perche'
// il warp dinamico vive nel salvataggio.
void ArmaLaPortaDiCasa(void)
{
    u32 tipo = VarGet(VAR_TIPO);

    if (tipo < 1 || tipo > ARRAY_COUNT(sPalestreDelTipo))
        tipo = 1;
    SetDynamicWarpWithCoords(0, sPalestreDelTipo[tipo - 1].gruppo,
                             sPalestreDelTipo[tipo - 1].numero, WARP_ID_NONE,
                             sPalestreDelTipo[tipo - 1].ingressoX,
                             sPalestreDelTipo[tipo - 1].ingressoY);
    // Come al rientro dal torneo: si entra dalla porta, non sulla
    // postazione, se no il trigger della giornata non scatta.
    VarSet(VAR_FASE, 0);
}

// SOLO PER PROVARE IL TORNEO. Venti giornate per arrivare alla soglia sono
// venti giornate: qui la squadra parte gia' pronta e due tipi sono aperti,
// cosi' Justina e Mirmo entrano nell'urna del tabellone e si vede subito se
// ci arrivano davvero. Con PROVA_TORNEO spento non fa nulla.
void ProvaPreparaTorneo(void)
{
#if PROVA_TORNEO
    static const u16 sSquadra[] = { SPECIES_METAGROSS, SPECIES_SALAMENCE,
                                    SPECIES_MILOTIC, SPECIES_BLAZIKEN };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sSquadra); i++)
        if (IsSpeciesEnabled(sSquadra[i]))
            ScriptGiveMon(sSquadra[i], LIVELLO_TORNEO + 15, ITEM_NONE);

    // I due che hai gia' battuto: e' la loro presenza nell'urna la cosa da
    // guardare, perche' e' quella che il tabellone buttava via.
    SbloccaTipoPerNumero(ELITE_BUIO);
    SbloccaTipoPerNumero(ELITE_ERBA);
#endif
}

// QUANTI POKEMON SCHIERA CHI TI SFIDA.
//
// Nel torneo la squadra cresce a ogni turno: tre ai quarti, quattro in
// semifinale, sei in finale. Cosi' la difficolta' sale mentre sali, e la
// finale e' l'unica lotta piena del gioco. Prima schieravano tutti sei
// dall'inizio, e il primo turno era gia' il piu' lungo.
//
// Fuori dal torneo vale SQUADRA_SFIDA: cinque lotte al giorno devono starci
// in una giornata.
u32 TettoSquadraAvversaria(void)
{
    static const u8 sTettoDelTurno[TURNI_TORNEO] = { 3, 4, 6 };
    u32 turno;

    if (VarGet(VAR_TORNEO) != TORNEO_IN_CORSO)
    {
        // Gli Elite schierano uno in piu': il muro deve sembrare un muro,
        // e la quarta palla e' quella che non ti aspettavi.
        if (TRAINER_BATTLE_PARAM.opponentA >= TRAINER_SFIDANTE_30
         && TRAINER_BATTLE_PARAM.opponentA <= TRAINER_SFIDANTE_41)
            return SQUADRA_SFIDA + 1;
        return SQUADRA_SFIDA;
    }

    turno = VarGet(VAR_TORNEO_TURNO);
    if (turno >= TURNI_TORNEO)
        return SQUADRA_EVENTO;
    return sTettoDelTurno[turno];
}
