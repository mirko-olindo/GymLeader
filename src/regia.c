// LA REGIA.
//
// Justina non improvvisa: la sua apertura e' una scena provata.
//   Turno 1 — Umbreon: RIFLESSO.     Drifblim: VENTO IN CODA.
//   Turno 2 — Umbreon: PROTEZIONE.   Drifblim: MINIMIZZATO.
//   Turno 3 — Umbreon libero.        Drifblim: STAFFETTA -> Greninja.
//
// Se la scena si rompe (mossa senza PP, Pokemon diverso in campo,
// provocazione) si torna all'AI normale: meglio un'improvvisazione
// intelligente che una regia recitata male. E ogni cambio di Justina
// porta dentro Greninja se e' ancora in piedi: e' il suo asso, entra
// appena puo'.

#include "global.h"
#include "regia.h"
#include "battle.h"
#include "battle_setup.h"
#include "constants/opponents.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/battle.h"
#include "constants/pokemon.h"

// SI RICONOSCE DALLA SQUADRA, non dal numero di allenatore.
//
// Prima si guardava TRAINER_BATTLE_PARAM.opponentA: se per qualunque
// motivo li' dentro non c'e' il numero che ci si aspetta, la regia si
// sfilava in silenzio e non c'era modo di accorgersene se non giocando.
// La coppia Drifblim + Greninja non ce l'ha nessun altro in tutta la
// fila, quindi basta e avanza — e funziona comunque venga ingaggiata
// la lotta.
static bool32 LottaControJustina(void)
{
    u32 i;
    bool32 drifblim = FALSE, greninja = FALSE;

    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return FALSE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 specie = GetMonData(&gEnemyParty[i], MON_DATA_SPECIES_OR_EGG, NULL);

        if (specie == SPECIES_DRIFBLIM)
            drifblim = TRUE;
        else if (specie == SPECIES_GRENINJA || specie == SPECIES_GRENINJA_BATTLE_BOND)
            greninja = TRUE;
    }
    return drifblim && greninja;
}

// Cerca la mossa nello slot giusto. MAX_MON_MOVES = non ce l'ha o e' scarica.
static bool32 DrifblimDeveAncoraFarsiPiccolo(void);

static u32 SlotDellaMossa(u32 battler, u32 mossa)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (gBattleMons[battler].moves[i] == mossa
         && gBattleMons[battler].pp[i] > 0)
            return i;
    }
    return MAX_MON_MOVES;
}

// TRUE se la regia impone una mossa; lo slot finisce in *slot.
bool32 MossaDiRegia(u32 battler, u32 *slot)
{
    u32 specie, lato, s = MAX_MON_MOVES;

    if (!LottaControJustina())
        return FALSE;
    if (GetBattlerSide(battler) != B_SIDE_OPPONENT)
        return FALSE;

    specie = gBattleMons[battler].species;
    lato = GetBattlerSide(battler);

    // LA SCENA AVANZA DA SOLA, guardando il campo invece di contare i
    // turni: il contatore del motore non si comporta come serve a noi e
    // la coreografia restava inchiodata al primo tempo, ripetendo
    // Riflesso e Vento in Coda all'infinito.
    //
    // Adesso ogni pezzo ha una precondizione: si fa la cosa successiva
    // solo quando la precedente e' andata a segno. Se una mossa fallisce
    // o viene bloccata, il turno dopo si riprova — e la scena si aggiusta
    // da se' invece di rompersi.
    if (specie == SPECIES_UMBREON)
    {
        // Prima lo schermo. Poi si copre, finche' Drifblim lavora.
        if (!(gSideStatuses[lato] & SIDE_STATUS_REFLECT))
            s = SlotDellaMossa(battler, MOVE_REFLECT);
        else if (DrifblimDeveAncoraFarsiPiccolo())
            s = SlotDellaMossa(battler, MOVE_PROTECT);
        // Passata la staffetta, Umbreon e' libero: decide l'AI.
    }
    else if (specie == SPECIES_DRIFBLIM)
    {
        // Prima il vento, poi si fa piccolo, poi passa il testimone.
        if (!(gSideStatuses[lato] & SIDE_STATUS_TAILWIND))
            s = SlotDellaMossa(battler, MOVE_TAILWIND);
        else if (gBattleMons[battler].statStages[STAT_EVASION] < DEFAULT_STAT_STAGE + 2)
            s = SlotDellaMossa(battler, MOVE_MINIMIZE);
        else
            s = SlotDellaMossa(battler, MOVE_BATON_PASS);
    }

    if (s == MAX_MON_MOVES)
        return FALSE;
    *slot = s;
    return TRUE;
}

// Umbreon si copre UNA VOLTA SOLA: il turno in cui Drifblim si fa piccolo.
//
// Prima la condizione era "finche' Drifblim e' in campo", ma Drifblim ci
// resta tre turni (vento, minimizzato, staffetta) e Umbreon finiva per
// protezionare due volte di fila — che sembra stupido ed e' anche
// sbagliato, perche' ripetuta la Protezione fallisce. Dal turno della
// Staffetta in poi Umbreon torna all'AI, che ha di meglio da fare.
static bool32 DrifblimDeveAncoraFarsiPiccolo(void)
{
    u32 i;

    for (i = 0; i < gBattlersCount; i++)
        if (GetBattlerSide(i) == B_SIDE_OPPONENT
         && gBattleMons[i].species == SPECIES_DRIFBLIM
         && gBattleMons[i].hp > 0
         && gBattleMons[i].statStages[STAT_EVASION] < DEFAULT_STAT_STAGE + 2)
            return TRUE;
    return FALSE;
}

// Quando Justina cambia (Staffetta o KO), entra Greninja se puo'.
// PARTY_SIZE = nessuna imposizione, decide l'AI.
u32 RicambioDiRegia(u32 battler)
{
    u32 i;

    if (!LottaControJustina())
        return PARTY_SIZE;
    if (GetBattlerSide(battler) != B_SIDE_OPPONENT)
        return PARTY_SIZE;

    // Il ricambio imposto vale solo quando la scena e' arrivata in fondo,
    // cioe' quando il vento soffia e Drifblim si e' gia' fatto piccolo:
    // quella e' la Staffetta. Prima di allora si lascia decidere l'AI.
    if (!(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_TAILWIND))
        return PARTY_SIZE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 specie = GetMonData(&gEnemyParty[i], MON_DATA_SPECIES_OR_EGG, NULL);
        u32 hp = GetMonData(&gEnemyParty[i], MON_DATA_HP, NULL);

        if ((specie == SPECIES_GRENINJA || specie == SPECIES_GRENINJA_BATTLE_BOND)
         && hp > 0
         && gBattlerPartyIndexes[battler] != i
         && gBattlerPartyIndexes[BATTLE_PARTNER(battler)] != i)
            return i;
    }
    return PARTY_SIZE;
}

// DURANTE LA SCENA NON SI CAMBIA.
//
// L'AI di Justina e' sveglia e, vedendosi in svantaggio, vorrebbe
// ritirarsi gia' al primo turno — che e' la cosa giusta da fare in
// generale e la cosa sbagliata qui: l'apertura e' una scena provata,
// e va recitata fino alla Staffetta. Dopo, l'AI torna libera.
bool32 RegiaBloccaIlCambio(u32 battler)
{
    u32 turno;

    if (!LottaControJustina())
        return FALSE;
    if (GetBattlerSide(battler) != B_SIDE_OPPONENT)
        return FALSE;

    turno = gBattleResults.battleTurnCounter;
    turno = (turno > 0) ? turno - 1 : 0;
    return (turno < 2);
}
