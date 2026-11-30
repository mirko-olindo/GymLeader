// LE LEGGENDE — una spedizione per ogni leggendario.
//
// La carta LA VOCE offre tre voci: un leggendario e un posto vero di Hoenn.
// Scegli, parti, e la' c'e' la prova (scontro, guardiani, inseguimento,
// coppia). Se la passi viene con te e lo scrive il REGISTRO, che resta da una
// corsa all'altra: e' la collezione, il motivo per tornarci.
//
// I dati li scrive assets/tools/monta_leggende.py (include/leggende_dati.h),
// come gli oggetti sulle mappe e il copione (data/scripts/leggende.inc).

#include "global.h"
#include "config/palestra.h"
#include "battle.h"
#include "battle_setup.h"
#include "constants/battle.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/species.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "main.h"
#include "overworld.h"
#include "pokemon.h"
#include "premio.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "text.h"
#include "leggende.h"
#include "leggende_dati.h"

STATIC_ASSERT(QUANTE_LEGGENDE <= BYTE_REGISTRO * 8, registro_troppo_piccolo);

// VAR_LEGGENDA: in basso quale (indice in sLeggende), in alto se e' cromatico.
// Il cromatico si decide quando parti, perche' lo si deve VEDERE sulla mappa.
#define CROMATICO_BIT 0x8000
#define PROB_CROMATICO_LEGGENDA 16

static u32 Indice(void)
{
    u32 i = VarGet(VAR_LEGGENDA) & 0xFF;
    return i < QUANTE_LEGGENDE ? i : 0;
}

static bool32 Cromatica(void)
{
    return (VarGet(VAR_LEGGENDA) & CROMATICO_BIT) != 0;
}

static s32 Cerca(u32 specie)
{
    u32 i;

    for (i = 0; i < QUANTE_LEGGENDE; i++)
        if (sLeggende[i].specie == specie)
            return i;
    return -1;
}

// I misteriosi stanno piu' in alto degli altri, e i grandi leggendari (quelli
// "da copertina") un poco meno. Un leggendario allo stesso livello di uno
// sfidante qualunque non e' una leggenda.
static u32 Bonus(u32 specie)
{
    const struct SpeciesInfo *s = &gSpeciesInfo[specie];

    if (s->isMythical)
        return 6;
    if (s->isRestrictedLegendary)
        return 5;
    return 3;
}

static u32 Livello(u32 specie)
{
    u32 l = LivelloSfidanteOggi() + Bonus(specie);

    return l > MAX_LEVEL ? MAX_LEVEL : l;
}

static bool32 TiGiudicaDegno(const struct Leggenda *l)
{
    switch (l->giudizio)
    {
    case GIUDIZIO_FAMA:     return VarGet(VAR_FAMA) >= l->soglia;
    case GIUDIZIO_RISPETTO: return VarGet(VAR_RISPETTO) >= l->soglia;
    default:                return TRUE;
    }
}

bool32 LeggendaRegistrata(u32 specie)
{
    s32 i = Cerca(specie);

    return i >= 0 && FlagGet(sLeggende[i].flag);
}

// per il registro (scheda.c): la tabella resta qui dentro
u32 SpecieDellaLeggenda(u32 i)
{
    return i < QUANTE_LEGGENDE ? sLeggende[i].specie : SPECIES_NONE;
}

bool32 LeggendaNumeroPresa(u32 i)
{
    return i < QUANTE_LEGGENDE && FlagGet(sLeggende[i].flag);
}

u32 IndiceDellaVoce(u32 specie)
{
    s32 i = Cerca(specie);

    return i < 0 ? 0 : i;
}

const u8 *LuogoDellaLeggenda(u32 i)
{
    return sLuoghi[sLeggende[i < QUANTE_LEGGENDE ? i : 0].luogo].nome;
}

u32 QuanteLeggendeInTutto(void)
{
    return QUANTE_LEGGENDE;
}

u32 QuanteRegistrate(void)
{
    u32 i, n = 0;

    for (i = 0; i < QUANTE_LEGGENDE; i++)
        if (FlagGet(sLeggende[i].flag))
            n++;
    return n;
}

// --- la voce: tre leggende fra quelle che ti ritengono degno ---------------
// Prima quelle che il registro non ha ancora: la collezione deve avanzare.
// Quelle gia' prese tornano solo a riempire, se le nuove non bastano.
u32 SorteggiaVoci(u16 *specie, u32 quante)
{
    u8 nuove[QUANTE_LEGGENDE], vecchie[QUANTE_LEGGENDE];
    u32 nN = 0, nV = 0, i, presi = 0;

    for (i = 0; i < QUANTE_LEGGENDE; i++)
    {
        if (!IsSpeciesEnabled(sLeggende[i].specie) || !TiGiudicaDegno(&sLeggende[i]))
            continue;
        if (FlagGet(sLeggende[i].flag))
            vecchie[nV++] = i;
        else
            nuove[nN++] = i;
    }
    while (presi < quante && (nN > 0 || nV > 0))
    {
        u8 *urna = nN > 0 ? nuove : vecchie;
        u32 *n = nN > 0 ? &nN : &nV;
        u32 k = Random() % *n;

        specie[presi++] = sLeggende[urna[k]].specie;
        urna[k] = urna[--(*n)];
    }
    return presi;
}

// LE PROVE SPIEGATE. Prima la voce diceva "GUARDIANI" e basta, e sul posto
// non si capiva cosa fare.
static const u8 *const sSpiegazioni[] = {
    [PROVA_SCONTRO]      = COMPOUND_STRING("Cercalo sulla mappa e parlagli:\nci lotti. Se vinci, viene con te."),
    [PROVA_GUARDIANI]    = COMPOUND_STRING("Lo proteggono due Pokemon: prima\nbatti loro, poi lui."),
    [PROVA_INSEGUIMENTO] = COMPOUND_STRING("Scappa due volte: seguilo dove si\nnasconde. La terza volta lotta."),
    [PROVA_COPPIA]       = COMPOUND_STRING("Sono in due: si lotta in doppio.\nSe vinci, viene con te."),
};
static const u8 *const sInBreve[] = {
    [PROVA_SCONTRO]      = COMPOUND_STRING("Prova: lo trovi e ci lotti"),
    [PROVA_GUARDIANI]    = COMPOUND_STRING("Prova: prima 2 guardiani, poi lui"),
    [PROVA_INSEGUIMENTO] = COMPOUND_STRING("Prova: scappa 2 volte, inseguilo"),
    [PROVA_COPPIA]       = COMPOUND_STRING("Prova: sono in due, lotta doppia"),
};

void ScegliVoce(u32 specie)
{
    s32 i = Cerca(specie);
    u32 v = i < 0 ? 0 : i;

    if ((Random() % PROB_CROMATICO_LEGGENDA) == 0)
        v |= CROMATICO_BIT;
    VarSet(VAR_LEGGENDA, v);
    VarSet(VAR_LEGG_PASSO, 0);
    StringCopy(gStringVar1, GetSpeciesName(specie));
    StringCopy(gStringVar2, sLuoghi[sLeggende[v & 0xFF].luogo].nome);
    // e cosa ti aspetta la', in parole semplici (lo dice il funzionario)
    StringCopy(gStringVar3, sSpiegazioni[sLeggende[v & 0xFF].prova]);
}

// Una riga per la mappa della voce: la prova, detta corta.
const u8 *ProvaInBreve(u32 specie)
{
    s32 i = Cerca(specie);

    return sInBreve[sLeggende[i < 0 ? 0 : i].prova];
}

// "TORRE DEI CIELI - COPPIA": dove e cosa ti aspetta.
void TitoloDellaVoce(u32 specie, u8 *dest)
{
    s32 i = Cerca(specie);

    if (i < 0)
    {
        *dest = EOS;
        return;
    }
    dest = StringCopy(dest, sLuoghi[sLeggende[i].luogo].nome);
    dest = StringCopy(dest, COMPOUND_STRING(" - "));
    StringCopy(dest, sNomiProva[sLeggende[i].prova]);
}

// Dove sta sulla mappa di Hoenn, in pixel: la stessa conta del cursore
// della mappa (region_map.c), che parte da una casella a destra e due in giu'.
void PosizioneSullaMappa(u32 specie, s16 *x, s16 *y)
{
    s32 i = Cerca(specie);
    const struct Luogo *p = &sLuoghi[i < 0 ? 0 : sLeggende[i].luogo];

    *x = 8 * (p->mappaX + 1) + 4;
    *y = 8 * (p->mappaY + 2) + 4;
}

u32 LivelloDellaVoce(u32 specie)
{
    return Livello(specie);
}

// --- il viaggio ------------------------------------------------------------
void PartiPerLaLeggenda(void)
{
    const struct Leggenda *l = &sLeggende[Indice()];
    const struct Luogo *p = &sLuoghi[l->luogo];
    u32 gfx = l->specie + OBJ_EVENT_MON;

    if (Cromatica())
        gfx += OBJ_EVENT_MON_SHINY;
    VarSet(VAR_OBJ_GFX_ID_E, gfx);
    FlagClear(FLAG_LEGGENDA_VIA);
    if (l->prova == PROVA_COPPIA && l->compagno != SPECIES_NONE)
    {
        VarSet(VAR_OBJ_GFX_ID_F, l->compagno + OBJ_EVENT_MON);
        FlagClear(FLAG_COMPAGNO_VIA);
    }
    else
    {
        FlagSet(FLAG_COMPAGNO_VIA);
    }
    VarSet(VAR_LEGG_PASSO, 0);
    // in spedizione il primo della squadra viene con te
    FlagClear(FLAG_SEGUACE_VIA);
    SetWarpDestination(p->gruppo, p->numero, WARP_ID_NONE, p->arrivoX, p->arrivoY);
    DoWarp();
    ResetInitialPlayerAvatarState();
}

// Che prova e', e se siamo nel posto giusto (0xFF se no).
// Riempie VAR_0x8004 (la specie, per il verso) e STR_VAR_1 (il nome).
u16 QualeProva(void)
{
    const struct Leggenda *l = &sLeggende[Indice()];
    const struct Luogo *p = &sLuoghi[l->luogo];

    gSpecialVar_0x8004 = l->specie;
    StringCopy(gStringVar1, GetSpeciesName(l->specie));
    if (gSaveBlock1Ptr->location.mapGroup != p->gruppo
     || gSaveBlock1Ptr->location.mapNum != p->numero)
        return 0xFF;
    return l->prova;
}

// INSEGUIMENTO: TRUE = scappa ancora (in VAR_0x8005/6 dove va a finire).
u16 ProssimoNascondiglio(void)
{
    const struct Luogo *p = &sLuoghi[sLeggende[Indice()].luogo];
    u32 passo = VarGet(VAR_LEGG_PASSO);

    if (passo >= 2)
        return FALSE;
    gSpecialVar_0x8005 = passo == 0 ? p->fuga1X : p->fuga2X;
    gSpecialVar_0x8006 = passo == 0 ? p->fuga1Y : p->fuga2Y;
    VarSet(VAR_LEGG_PASSO, passo + 1);
    return TRUE;
}

// --- le lotte --------------------------------------------------------------
// Perdere qui non ti fa svenire in un centro Pokemon a meta' Hoenn: la
// spedizione e' fallita e torni a casa. Vedi CB2_EndScriptedWildBattle.
void LottaGuardiani(void)
{
    u32 specie = sLeggende[Indice()].specie;
    u32 tipo = gSpeciesInfo[specie].types[0];
    u32 liv = LivelloSfidanteOggi() + 1;
    u32 a = sGuardiani[tipo][0], b = sGuardiani[tipo][1];

    if (a == SPECIES_NONE || !IsSpeciesEnabled(a))
        a = SPECIES_CLAYDOL;
    if (b == SPECIES_NONE || !IsSpeciesEnabled(b))
        b = SPECIES_BRONZONG;
    if (liv > MAX_LEVEL)
        liv = MAX_LEVEL;
    CreateScriptedDoubleWildMon(a, liv, ITEM_NONE, b, liv, ITEM_NONE);
    FlagSet(B_FLAG_NO_WHITEOUT);
    BattleSetup_StartScriptedDoubleWildBattle();
}

u16 GuardianiBattuti(void)
{
    FlagClear(B_FLAG_NO_WHITEOUT);
    return gBattleOutcome == B_OUTCOME_WON;
}

void LottaLeggenda(void)
{
    const struct Leggenda *l = &sLeggende[Indice()];
    bool32 cromatico = Cromatica();

    if (l->prova == PROVA_COPPIA && l->compagno != SPECIES_NONE && IsSpeciesEnabled(l->compagno))
        CreateScriptedDoubleWildMon(l->specie, Livello(l->specie), ITEM_NONE,
                                    l->compagno, Livello(l->compagno), ITEM_NONE);
    else
        CreateScriptedWildMon(l->specie, Livello(l->specie), ITEM_NONE);
    SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_IS_SHINY, &cromatico);
    FlagSet(B_FLAG_NO_WHITEOUT);
    if (l->prova == PROVA_COPPIA)
        BattleSetup_StartScriptedDoubleWildBattle();
    else
        BattleSetup_StartLegendaryBattle();
}

// 0 = andata male, 1 = vinta (viene con te), 2 = presa con una ball
u16 EsitoLeggenda(void)
{
    const struct Leggenda *l = &sLeggende[Indice()];

    FlagClear(B_FLAG_NO_WHITEOUT);
    StringCopy(gStringVar1, GetSpeciesName(l->specie));
    if (gBattleOutcome == B_OUTCOME_CAUGHT)
    {
        FlagSet(l->flag);
        return 2;
    }
    if (gBattleOutcome != B_OUTCOME_WON)
        return 0;
    FlagSet(l->flag);
    // come un premio: se la squadra e' piena, si sceglie chi lasciare
    ConsegnaSpecie(l->specie, Livello(l->specie), Cromatica());
    StringCopy(gStringVar1, GetSpeciesName(l->specie));
    return 1;
}

// --- il registro fra una corsa e l'altra -----------------------------------
void ConservaRegistro(u8 *bit)
{
    u32 i;

    memset(bit, 0, BYTE_REGISTRO);
    for (i = 0; i < QUANTE_LEGGENDE; i++)
        if (FlagGet(sLeggende[i].flag))
            bit[i / 8] |= 1 << (i % 8);
}

void RipristinaRegistro(const u8 *bit)
{
    u32 i;

    for (i = 0; i < QUANTE_LEGGENDE; i++)
        if (bit[i / 8] & (1 << (i % 8)))
            FlagSet(sLeggende[i].flag);
    // a corsa nuova nessuno ti aspetta da nessuna parte
    FlagSet(FLAG_LEGGENDA_VIA);
    FlagSet(FLAG_COMPAGNO_VIA);
}
