// LO STAFF DELLA PALESTRA
//
// Ogni cinque vittorie si presenta qualcuno che vuole lavorare con te, e ne
// assumi uno. Resta per tutta la corsa, e si vede: sta in palestra, a bordo
// campo. Ognuno porta due cose:
//
//  · un VANTAGGIO in lotta (quelli che prima erano i passivi: Furia,
//    Corazza, Vampirismo, Fortuna, Slancio — i bit sono gli stessi);
//  · OCCHI. Lo staff ha visto lo sfidante in fila prima di te, e te lo
//    racconta. Piu' gente assumi, piu' sai di chi sta per salire.
//
// E' la sfida al buio del progetto: senza staff non sai niente.

#include "global.h"
#include "passanti.h"
#include "battle.h"
#include "battle_scripts.h"
#include "battle_util.h"
#include "config/palestra.h"
#include "constants/battle.h"
#include "constants/battle_string_ids.h"
#include "event_data.h"
#include "passivi.h"
#include "fotografo.h"
#include "pokemon.h"
#include "text.h"
#include "constants/trainers.h"
#include "constants/opponents.h"
#include "malloc.h"
#include "random.h"
#include "move.h"
#include "string_util.h"
#include "nomi_elite.h"
#include "config/palestra.h"

static const u8 sNomi[QUANTI_PASSIVI][24] = {
    _("TEO, l'istruttore"), _("ADA, la veterana"), _("NERA, la guaritrice"),
    _("OSCAR, l'osservatore"), _("SARA, la preparatrice"),
};

static const u16 sRitratti[QUANTI_PASSIVI] = {
    TRAINER_PIC_BLACK_BELT, TRAINER_PIC_EXPERT_F, TRAINER_PIC_HEX_MANIAC,
    TRAINER_PIC_GENTLEMAN, TRAINER_PIC_RUNNING_TRIATHLETE_F,
};
static const u8 sDescrizioni[QUANTI_PASSIVI][40] = {
    _("I tuoi attacchi fanno +10% danni."),
    _("Gli attacchi che subisci: -10% danni."),
    _("Recuperi PS: il 20% dei danni fatti."),
    _("Piu' brutti colpi (colpi critici)."),
    _("I tuoi Pokemon sono piu' veloci."),
};

bool32 HaPassivo(u32 quale)
{
    return (VarGet(VAR_PASSIVI) & quale) != 0;
}

void PrendiPassivo(u32 quale)
{
    VarSet(VAR_PASSIVI, VarGet(VAR_PASSIVI) | quale);
}

// Ogni cinque vittorie, e solo quella volta: si conta col resto, cosi' non
// serve una seconda variabile da tenere allineata.
bool32 TempoDiPassivo(void)
{
    u32 vinte = VarGet(VAR_VITTORIE);

    return vinte != 0 && (vinte % VITTORIE_PER_PASSIVO) == 0;
}

const u8 *NomePassivo(u32 i)
{
    return sNomi[i < QUANTI_PASSIVI ? i : 0];
}

const u8 *DescrizionePassivo(u32 i)
{
    return sDescrizioni[i < QUANTI_PASSIVI ? i : 0];
}

// --- gli effetti in lotta ---------------------------------------------------
// Il danno passa da qui una volta sola, alla fine del calcolo: un solo
// moltiplicatore in virgola fissa, senza toccare il resto della catena.
u32 uq4_12_BonusCapopalestra(u32 battlerAtk, u32 battlerDef)
{
    u32 fattore = UQ_4_12(1.0);

    if (HaPassivo(PASSIVO_FURIA) && GetBattlerSide(battlerAtk) == B_SIDE_PLAYER)
        fattore = uq4_12_multiply(fattore, UQ_4_12(1.1));
    if (HaPassivo(PASSIVO_CORAZZA) && GetBattlerSide(battlerDef) == B_SIDE_PLAYER)
        fattore = uq4_12_multiply(fattore, UQ_4_12(0.9));
    // IL FOTOGRAFO (src/fotografo.c) vince sempre e in fretta: le sue foto
    // servono a quello che c'e' fra una lotta e l'altra, e il cambio dopo un
    // KO in IA contro IA manda il motore fuori strada
    if (FotografoAcceso())
        fattore = GetBattlerSide(battlerDef) == B_SIDE_PLAYER ? 0 : UQ_4_12(3.0);
    return fattore;
}

// VAMPIRISMO: dopo aver colpito, ti riprendi un quinto del danno fatto.
// Ricalca la Guscioconca, che fa la stessa cosa con un oggetto — stesso
// punto della lotta, stesse cautele.
bool32 ProvaVampirismo(u32 battlerAtk)
{
    if (!HaPassivo(PASSIVO_VAMPIRISMO))
        return FALSE;
    if (GetBattlerSide(battlerAtk) != B_SIDE_PLAYER)
        return FALSE;
    if (gBattleScripting.savedDmg <= 0)
        return FALSE;
    if (gBattleStruct->unableToUseMove)
        return FALSE;
    if (IsBattlerAtMaxHp(battlerAtk) || !IsBattlerAlive(battlerAtk))
        return FALSE;

    SetHealAmount(battlerAtk, gBattleScripting.savedDmg / 5);
    BattleScriptCall(BattleScript_PassivoVampirismo);
    return TRUE;
}

u32 RitrattoStaff(u32 i)
{
    return sRitratti[i < QUANTI_PASSIVI ? i : 0];
}

u32 QuantoStaff(void)
{
    u32 i, n = 0;

    for (i = 0; i < QUANTI_PASSIVI; i++)
        if (HaPassivo(1 << i))
            n++;
    return n;
}

// --- lo staff in palestra ----------------------------------------------------
// Le flag degli oggetti: ALZATA = non assunto, quindi non c'e'.
static const u16 sFlagStaff[QUANTI_PASSIVI] = {
    FLAG_STAFF_0, FLAG_STAFF_1, FLAG_STAFF_2, FLAG_STAFF_3, FLAG_STAFF_4,
};

void PreparaStaff(void)
{
    u32 i;

    for (i = 0; i < QUANTI_PASSIVI; i++)
    {
        if (HaPassivo(1 << i))
            FlagClear(sFlagStaff[i]);
        else
            FlagSet(sFlagStaff[i]);
    }
}

// --- quello che ti riferiscono -------------------------------------------------
static const u8 sTipi[NUMBER_OF_MON_TYPES][12] = {
    [TYPE_NORMAL] = _("NORMALE"),   [TYPE_FIGHTING] = _("LOTTA"),
    [TYPE_FLYING] = _("VOLANTE"),   [TYPE_POISON] = _("VELENO"),
    [TYPE_GROUND] = _("TERRA"),     [TYPE_ROCK] = _("ROCCIA"),
    [TYPE_BUG] = _("COLEOTTERO"),   [TYPE_GHOST] = _("SPETTRO"),
    [TYPE_STEEL] = _("ACCIAIO"),    [TYPE_FIRE] = _("FUOCO"),
    [TYPE_WATER] = _("ACQUA"),      [TYPE_GRASS] = _("ERBA"),
    [TYPE_ELECTRIC] = _("ELETTRO"), [TYPE_PSYCHIC] = _("PSICO"),
    [TYPE_ICE] = _("GHIACCIO"),     [TYPE_DRAGON] = _("DRAGO"),
    [TYPE_DARK] = _("BUIO"),        [TYPE_FAIRY] = _("FOLLETTO"),
};

static const u8 *NomeTipo(u32 t)
{
    if (t < NUMBER_OF_MON_TYPES && sTipi[t][0] != 0)
        return sTipi[t];
    return COMPOUND_STRING("???");
}

static const u16 sPostiInFila[] = {
    VAR_SFIDA_0, VAR_SFIDA_1, VAR_SFIDA_2, VAR_SFIDA_3, VAR_SFIDA_4,
};

// Il numero d'allenatore di chi sta al posto k della fila: stessa regola di
// coda.inc (sotto i capipalestra e' SFIDANTE_PRIMO + valore, dopo e' un
// capopalestra).
static u32 AllenatoreAlPosto(u32 k)
{
    u32 v = VarGet(sPostiInFila[k < ARRAY_COUNT(sPostiInFila) ? k : 0]);

    if (v == PASSANTE_IN_FILA)
        return TRAINER_PASSANTE_0 + k;
    if (v >= PRIMO_CAPO_IN_FILA)
        return TRAINER_CAPO_1 + (v - PRIMO_CAPO_IN_FILA);
    return SFIDANTE_PRIMO + v;
}

// Lo script mette in VAR_0x8004 il posto di chi sta per salire. Restituisce
// quanti dello staff ci sono (zero = niente da dire) e lascia il racconto in
// gStringVar4.
//
//   1 dello staff   quanti Pokemon porta
//   2               il tipo del primo che manda in campo
//   3               il livello del piu' forte
//   4               tutti i tipi che ha
//   5               una mossa, e di chi
u16 InfoProssimo(void)
{
    struct Pokemon *squadra;
    u32 occhi = QuantoStaff(), quanti, i, liv = 0;
    u8 *out = gStringVar4;
    u8 num[8];

    if (occhi == 0)
        return 0;
    squadra = AllocZeroed(sizeof(struct Pokemon) * PARTY_SIZE);
    if (squadra == NULL)
        return 0;
    quanti = SquadraDiProva(squadra, AllenatoreAlPosto(gSpecialVar_0x8004));
    if (quanti == 0)
    {
        Free(squadra);
        return 0;
    }

    out = StringCopy(out, COMPOUND_STRING("Lo staff l'ha visto in fila.\p"));
    ConvertIntToDecimalStringN(num, quanti, STR_CONV_MODE_LEFT_ALIGN, 1);
    out = StringAppend(out, COMPOUND_STRING("Porta "));
    out = StringAppend(out, num);
    out = StringAppend(out, COMPOUND_STRING(" Pokemon."));
    if (occhi >= 2)
    {
        u32 specie = GetMonData(&squadra[0], MON_DATA_SPECIES);

        out = StringAppend(out, COMPOUND_STRING("\nIl primo e' di tipo "));
        out = StringAppend(out, NomeTipo(GetSpeciesType(specie, 0)));
        out = StringAppend(out, COMPOUND_STRING("."));
    }
    if (occhi >= 3)
    {
        for (i = 0; i < quanti; i++)
            if (GetMonData(&squadra[i], MON_DATA_LEVEL) > liv)
                liv = GetMonData(&squadra[i], MON_DATA_LEVEL);
        ConvertIntToDecimalStringN(num, liv, STR_CONV_MODE_LEFT_ALIGN, 3);
        out = StringAppend(out, COMPOUND_STRING("\pIl piu' forte e' al livello "));
        out = StringAppend(out, num);
        out = StringAppend(out, COMPOUND_STRING("."));
    }
    if (occhi >= 4)
    {
        u8 visti[NUMBER_OF_MON_TYPES] = {0};
        u32 detti = 0, t, j;

        out = StringAppend(out, COMPOUND_STRING("\pTipi: "));
        for (i = 0; i < quanti; i++)
        {
            u32 specie = GetMonData(&squadra[i], MON_DATA_SPECIES);

            for (j = 0; j < 2; j++)
            {
                t = GetSpeciesType(specie, j);
                if (t >= NUMBER_OF_MON_TYPES || visti[t] || detti >= 4)
                    continue;
                visti[t] = TRUE;
                // due per riga e quattro al massimo: il riquadro ha due righe,
                // e tre tipi lunghi in fila escono dal bordo
                if (detti != 0)
                    out = StringAppend(out, detti % 2 == 0 ? COMPOUND_STRING(",\n") : COMPOUND_STRING(", "));
                out = StringAppend(out, NomeTipo(t));
                detti++;
            }
        }
        out = StringAppend(out, COMPOUND_STRING("."));
    }
    if (occhi >= 5)
    {
        u32 chi = Random() % quanti;
        u32 mossa = GetMonData(&squadra[chi], MON_DATA_MOVE1);

        if (mossa != MOVE_NONE)
        {
            out = StringAppend(out, COMPOUND_STRING("\p"));
            out = StringAppend(out, GetSpeciesName(GetMonData(&squadra[chi], MON_DATA_SPECIES)));
            out = StringAppend(out, COMPOUND_STRING(" conosce\n"));
            out = StringAppend(out, GetMoveName(mossa));
            out = StringAppend(out, COMPOUND_STRING("."));
        }
    }
    Free(squadra);
    return occhi;
}
