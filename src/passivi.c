// I BONUS PASSIVI DELLA CORSA
//
// Ogni cinque vittorie se ne sceglie uno, e non si perde piu'. Non sono
// numeri su una scheda: si sentono in lotta, e cambiano come si combatte.

#include "global.h"
#include "battle.h"
#include "battle_scripts.h"
#include "battle_util.h"
#include "config/palestra.h"
#include "constants/battle.h"
#include "constants/battle_string_ids.h"
#include "event_data.h"
#include "passivi.h"
#include "pokemon.h"
#include "text.h"

static const u8 sNomi[QUANTI_PASSIVI][16] = {
    _("FURIA"), _("CORAZZA"), _("VAMPIRISMO"), _("FORTUNA"), _("SLANCIO"),
};
static const u8 sDescrizioni[QUANTI_PASSIVI][40] = {
    _("I tuoi colpi fanno un decimo in piu'."),
    _("Incassi un decimo in meno."),
    _("Ti curi del venti per cento dei danni."),
    _("Colpisci a segno molto piu' spesso."),
    _("I tuoi Pokemon sono piu' svelti."),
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
