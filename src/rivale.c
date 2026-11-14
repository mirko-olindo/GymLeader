// IL RIVALE — un altro capopalestra nuovo, aperto lo stesso giorno.
//
// Ha una palestra di un tipo che batte il tuo, in un'altra citta', e una
// fama che cresce ogni giorno anche senza di te. Ogni RIVALE_OGNI giorni
// entra dalla porta prima della fila e ti sfida: piu' e' famoso di te, piu'
// e' forte. Vincere ti da' fama e rispetto e gliene toglie; perdere gliene
// da'. La scheda PALESTRA mostra a che punto siete.
//
// Il sesso e' il contrario del tuo personaggio: ETTORE o ELENA.

#include "global.h"
#include "config/palestra.h"
#include "atti.h"
#include "battle.h"
#include "constants/battle.h"
#include "constants/event_objects.h"
#include "constants/opponents.h"
#include "creazione.h"
#include "event_data.h"
#include "string_util.h"
#include "text.h"
#include "rivale.h"

// Il tipo che batte il tuo, nell'ordine di sTipiScelti (1..18):
// Fuoco, Acqua, Elettro, Spettro, Acciaio, Folletto, Erba, Psico, Buio,
// Drago, Lotta, Volante, Terra, Roccia, Coleottero, Veleno, Ghiaccio, Normale
static const u8 sContro[18] = {
    2, 3, 13, 9, 1, 5, 12, 4, 6, 17, 8, 3, 2, 11, 12, 13, 5, 11,
};

static const u8 sNomiTipo[18][12] = {
    _("FUOCO"), _("ACQUA"), _("ELETTRO"), _("SPETTRO"), _("ACCIAIO"), _("FOLLETTO"),
    _("ERBA"), _("PSICO"), _("BUIO"), _("DRAGO"), _("LOTTA"), _("VOLANTE"),
    _("TERRA"), _("ROCCIA"), _("COLEOTTERO"), _("VELENO"), _("GHIACCIO"), _("NORMALE"),
};

static bool32 ERagazza(void)
{
    // il contrario del tuo personaggio
    return gSaveBlock2Ptr->playerGender == MALE;
}

static u32 Tipo(void)
{
    u32 t = VarGet(VAR_RIVALE_TIPO);

    if (t < 1 || t > 18)
    {
        u32 tuo = VarGet(VAR_TIPO);

        t = sContro[(tuo >= 1 && tuo <= 18) ? tuo - 1 : 0];
        VarSet(VAR_RIVALE_TIPO, t);
    }
    return t;
}

// il nome di un tipo, da VAR_TIPO (1..18): serve anche al menu Start
const u8 *NomeTipoPalestra(u32 tipo)
{
    return sNomiTipo[(tipo >= 1 && tipo <= 18) ? tipo - 1 : 0];
}

bool32 TrainerERivale(u32 trainerNum)
{
    return trainerNum == TRAINER_RIVALE_M || trainerNum == TRAINER_RIVALE_F;
}

// La sua fama cresce ogni giorno: un poco, di piu' negli atti avanti. Si
// conta una volta sola per giorno anche se la giornata riparte dopo una pausa.
static void CresceLaSuaFama(void)
{
    u32 oggi = VarGet(VAR_GIORNO), fama;

    if (VarGet(VAR_RIVALE_GIORNO) >= oggi)
        return;
    fama = VarGet(VAR_FAMA_RIVALE) + (oggi - VarGet(VAR_RIVALE_GIORNO)) * (4 + 2 * AttoCorrente());
    VarSet(VAR_FAMA_RIVALE, fama > 999 ? 999 : fama);
    VarSet(VAR_RIVALE_GIORNO, oggi);
}

static void Nomi(void)
{
    StringCopy(gStringVar1, ERagazza() ? COMPOUND_STRING("ELENA") : COMPOUND_STRING("ETTORE"));
    StringCopy(gStringVar2, sNomiTipo[Tipo() - 1]);
    ConvertIntToDecimalStringN(gStringVar3, VarGet(VAR_FAMA_RIVALE), STR_CONV_MODE_LEFT_ALIGN, 4);
}

// La mattina: oggi bussa? 0 no, 1 ETTORE, 2 ELENA. Prepara anche la faccia
// (l'oggetto e' quello del Campione: i due non sono mai in sala insieme).
u16 OggiRivale(void)
{
    u32 oggi = VarGet(VAR_GIORNO);

    Tipo();
    CresceLaSuaFama();
    Nomi();
    // una volta sola: dopo una pausa la giornata riparte, il rivale no
    if (FlagGet(FLAG_RIVALE_OGGI))
        return 0;
    if (AttoCorrente() == ATTO_LEGA || oggi < RIVALE_DAL || (oggi - RIVALE_DAL) % RIVALE_OGNI != 0)
        return 0;
    FlagSet(FLAG_RIVALE_OGGI);
    VarSet(VAR_OBJ_GFX_ID_D, ERagazza() ? OBJ_EVENT_GFX_RIVAL_MAY_NORMAL : OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL);
    return ERagazza() ? 2 : 1;
}

// Dopo la lotta. 1 = l'hai battuto.
u16 EsitoRivale(void)
{
    u32 suaFama = VarGet(VAR_FAMA_RIVALE);

    if (gBattleOutcome == B_OUTCOME_WON)
    {
        VarSet(VAR_FAMA, VarGet(VAR_FAMA) + 10);
        VarSet(VAR_RISPETTO, VarGet(VAR_RISPETTO) + 3);
        VarSet(VAR_FAMA_RIVALE, suaFama > 10 ? suaFama - 10 : 0);
        Nomi();
        return 1;
    }
    VarSet(VAR_FAMA_RIVALE, suaFama + 15);
    Nomi();
    return 0;
}

// La sua squadra: i Pokemon noti del suo tipo, tre nell'atto I e quattro
// dopo. I livelli li fa ScalaSquadraSfidante, col bonus che viene dalla fama:
// se e' piu' famoso di te, e' anche piu' forte.
u32 SquadraRivale(u16 *specie, s32 *bonus)
{
    u32 i, quanti = AttoCorrente() == ATTO_PALESTRA ? 3 : 4;
    s32 scarto = (s32)VarGet(VAR_FAMA_RIVALE) - (s32)VarGet(VAR_FAMA);

    for (i = 0; i < quanti; i++)
        specie[i] = RiferimentoDelTipo(Tipo() - 1, i);
    *bonus = 2 + (scarto > 0 ? scarto / 40 : 0);
    if (*bonus > 6)
        *bonus = 6;
    return quanti;
}

// Per la scheda: "ETTORE, ACQUA - fama 120"
void DescriviRivale(u8 *dest)
{
    Tipo();
    CresceLaSuaFama();
    Nomi();
    dest = StringCopy(dest, gStringVar1);
    dest = StringCopy(dest, COMPOUND_STRING(", "));
    dest = StringCopy(dest, gStringVar2);
    dest = StringCopy(dest, COMPOUND_STRING(" - fama "));
    StringCopy(dest, gStringVar3);
}
