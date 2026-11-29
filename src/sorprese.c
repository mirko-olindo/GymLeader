// LE SORPRESE — cose che capitano e non si annunciano.
//
// Chi gioca non deve saperle prima: l'elenco sta in design/segreti.md.
// Qui solo il come. Ogni mattina SorpresaDelGiorno decide se oggi succede
// qualcosa (una volta sola al giorno, anche dopo una pausa):
//
//   · le feste vere, lette dall'orologio della cartuccia (Natale, Capodanno,
//     Halloween, venerdi' 17), una volta l'anno ciascuna;
//   · a sorte: il giorno luccicante, e lo specchio;
//   · e, all'inizio, i nomi segreti scelti alla creazione.

#include "global.h"
#include "config/palestra.h"
#include "atti.h"
#include "battle.h"
#include "constants/battle.h"
#include "constants/event_objects.h"
#include "constants/opponents.h"
#include "event_data.h"
#include "pokemon.h"
#include "premio.h"
#include "random.h"
#include "rtc.h"
#include "string_util.h"
#include "text.h"
#include "rivale.h"
#include "sorprese.h"
#include "leggende.h"

extern u8 gSorpresaForzata;
extern u8 gInterruzioneForzata;

#define SPECCHIO_DAL       6     // non prima di questo giorno
#define SPECCHIO_UNO_SU    15
#define LUCCICANTE_UNO_SU  30

// la data vera, dall'orologio della cartuccia (mGBA usa quella del computer)
static void DataVera(u32 *anno, u32 *mese, u32 *giorno, u32 *settimana)
{
    struct SiiRtcInfo rtc;

    RtcGetInfo(&rtc);
    *anno = ConvertBcdToBinary(rtc.year);
    *mese = ConvertBcdToBinary(rtc.month);
    *giorno = ConvertBcdToBinary(rtc.day);
    *settimana = ConvertBcdToBinary(rtc.dayOfWeek);   // 0 domenica
}

static bool32 FestaGiaFatta(u32 anno, u32 festa)
{
    u32 timbro = anno * 8 + festa;

    if (VarGet(VAR_ULTIMA_FESTA) == timbro)
        return TRUE;
    VarSet(VAR_ULTIMA_FESTA, timbro);
    return FALSE;
}

static bool32 ERagazza(void)
{
    return gSaveBlock2Ptr->playerGender == FEMALE;
}

u16 SorpresaDelGiorno(void)
{
    u32 anno, mese, giorno, settimana, oggi = VarGet(VAR_GIORNO);

    if (FlagGet(FLAG_SORPRESA_OGGI))
        return SORPRESA_NIENTE;
    FlagSet(FLAG_SORPRESA_OGGI);
    // le giornate speciali di ieri finiscono stamattina
    FlagClear(FLAG_GIORNO_LUCCICANTE);
    FlagClear(FLAG_GIORNO_STORTO);

    // il menu di prova ne ha chiesta una (src/prova.c)
    if (gSorpresaForzata != SORPRESA_NIENTE)
    {
        u32 s = gSorpresaForzata;

        gSorpresaForzata = SORPRESA_NIENTE;
        if (s == SORPRESA_LUCCICANTE)
            FlagSet(FLAG_GIORNO_LUCCICANTE);
        if (s == SORPRESA_VENERDI17)
            FlagSet(FLAG_GIORNO_STORTO);
        if (s == SORPRESA_SPECCHIO)
        {
            VarSet(VAR_OBJ_GFX_ID_D, ERagazza() ? OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
                                                : OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL);
            gSpecialVar_0x8009 = ERagazza() ? 2 : 1;
        }
        return s;
    }

    // chi ha scelto il nome dell'autore trova un pacco il primo giorno utile
    if (FlagGet(FLAG_MODO_AUTORE) && !FlagGet(FLAG_AUTORE_REGALO))
    {
        FlagSet(FLAG_AUTORE_REGALO);
        return SORPRESA_AUTORE;
    }

    DataVera(&anno, &mese, &giorno, &settimana);
    if (mese == 12 && giorno >= 24 && giorno <= 26 && !FestaGiaFatta(anno, 1))
        return SORPRESA_NATALE;
    if (mese == 1 && giorno == 1 && !FestaGiaFatta(anno, 2))
        return SORPRESA_CAPODANNO;
    if (mese == 10 && giorno == 31 && !FestaGiaFatta(anno, 3))
        return SORPRESA_HALLOWEEN;
    if (giorno == 17 && settimana == 5)
    {
        FlagSet(FLAG_GIORNO_STORTO);
        return SORPRESA_VENERDI17;
    }

    if (AttoCorrente() != ATTO_LEGA && oggi >= SPECCHIO_DAL && (Random() % SPECCHIO_UNO_SU) == 0)
    {
        VarSet(VAR_OBJ_GFX_ID_D, ERagazza() ? OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
                                            : OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL);
        gSpecialVar_0x8009 = ERagazza() ? 2 : 1;
        return SORPRESA_SPECCHIO;
    }
    if ((Random() % LUCCICANTE_UNO_SU) == 0)
    {
        FlagSet(FLAG_GIORNO_LUCCICANTE);
        return SORPRESA_LUCCICANTE;
    }
    return SORPRESA_NIENTE;
}

// --- lo specchio -------------------------------------------------------------
bool32 TrainerESpecchio(u32 trainerNum)
{
    return trainerNum == TRAINER_SPECCHIO_M || trainerNum == TRAINER_SPECCHIO_F;
}

// la tua squadra, esattamente: stessi Pokemon, stesse mosse, in forze
u32 SquadraSpecchio(struct Pokemon *party)
{
    u32 i, quanti = CalculatePlayerPartyCount(), niente = 0;

    for (i = 0; i < quanti; i++)
    {
        u32 pieni;

        party[i] = gParties[B_TRAINER_PLAYER][i];
        pieni = GetMonData(&party[i], MON_DATA_MAX_HP);
        SetMonData(&party[i], MON_DATA_HP, &pieni);
        SetMonData(&party[i], MON_DATA_STATUS, &niente);
    }
    return quanti;
}

u16 EsitoSpecchio(void)
{
    if (gBattleOutcome != B_OUTCOME_WON)
        return 0;
    VarSet(VAR_FAMA, VarGet(VAR_FAMA) + 30);
    VarSet(VAR_RISPETTO, VarGet(VAR_RISPETTO) + 5);
    return 1;
}

// --- i regali ----------------------------------------------------------------
void RegaloDiHalloween(void)
{
    ConsegnaSpecie(SPECIES_GOURGEIST_AVERAGE, LivelloSfidanteOggi(), TRUE);
}

void RegaloDellAutore(void)
{
    // un piccolo demone con le corna, cromatico: un saluto da Mirmo
    ConsegnaSpecie(SPECIES_SABLEYE, LivelloSfidanteOggi(), TRUE);
}

// --- i nomi segreti ----------------------------------------------------------
static bool32 Nome(const u8 *maiuscolo, const u8 *minuscolo)
{
    return StringCompare(gSaveBlock2Ptr->playerName, maiuscolo) == 0
        || StringCompare(gSaveBlock2Ptr->playerName, minuscolo) == 0;
}

void NomiSegreti(void)
{
    if (Nome(COMPOUND_STRING("SFIDA"), COMPOUND_STRING("Sfida")))
        FlagSet(FLAG_MODO_SFIDA);
    if (Nome(COMPOUND_STRING("MIRKO"), COMPOUND_STRING("Mirko")))
        FlagSet(FLAG_MODO_AUTORE);
    if (Nome(COMPOUND_STRING("SHINY"), COMPOUND_STRING("Shiny")))
        FlagSet(FLAG_MODO_SHINY);
}

// --- gli effetti -------------------------------------------------------------
s32 LivelliInPiuOggi(void)
{
    s32 n = 0;

    if (FlagGet(FLAG_MODO_SFIDA))
        n += 3;
    if (FlagGet(FLAG_GIORNO_STORTO))
        n += 2;
    return n;
}

bool32 PremioSempreCromatico(void)
{
    if (FlagGet(FLAG_GIORNO_LUCCICANTE))
        return TRUE;
    return FlagGet(FLAG_MODO_SHINY) && (Random() % 2) == 0;
}

u32 TettoInPiuOggi(void)
{
    u32 n = 0;

    if (FlagGet(FLAG_MODO_SFIDA))
        n += 40;
    if (FlagGet(FLAG_GIORNO_STORTO))
        n += 80;
    return n;
}

// --- le interruzioni -----------------------------------------------------------
// Fra una lotta e l'altra, ogni tanto, il funzionario corre alla postazione.
// Una volta al giorno al massimo, mai alla Lega, mai prima del giorno 4.
#define INTERRUZIONE_DAL    4
#define INTERRUZIONE_UNO_SU 7

u16 QualeInterruzione(void)
{
    u32 r;

    if (gInterruzioneForzata != INTERRUZIONE_NIENTE)
    {
        r = gInterruzioneForzata;
        gInterruzioneForzata = INTERRUZIONE_NIENTE;
        FlagSet(FLAG_INTERRUZIONE_OGGI);
        return r;
    }
    if (FlagGet(FLAG_INTERRUZIONE_OGGI) || AttoCorrente() == ATTO_LEGA
     || VarGet(VAR_GIORNO) < INTERRUZIONE_DAL)
        return INTERRUZIONE_NIENTE;
    if ((Random() % INTERRUZIONE_UNO_SU) != 0)
        return INTERRUZIONE_NIENTE;
    FlagSet(FLAG_INTERRUZIONE_OGGI);
    r = Random() % 10;
    if (r < 4)
        return INTERRUZIONE_AVVISTAMENTO;
    if (r < 7)
        return INTERRUZIONE_GIORNALISTA;
    return INTERRUZIONE_AUTOGRAFO;
}

// Un solo avvistamento, scelto come le voci: chi ti ritiene degno, e prima
// chi manca al registro. Riempie STR_VAR_1 (chi) e STR_VAR_2 (dove).
void PreparaAvvistamento(void)
{
    u16 specie = SPECIES_NONE;

    if (SorteggiaVoci(&specie, 1) == 0)
        specie = SPECIES_RAIKOU;
    ScegliVoce(specie);
}
