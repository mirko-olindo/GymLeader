// I PASSANTI — gente nuova ogni giorno.
//
// I ventotto sfidanti fissi hanno un nome, una storia e una squadra scritta a
// mano: e' giusto che tornino. Ma cinque al giorno su ventotto vuol dire
// rivederli spesso. Allora, ogni mattina, qualche posto della fila va a uno
// sconosciuto: una classe di allenatore (36, con ritratto e sprite suoi), un
// nome, e una squadra del tipo che quella classe ama, pescata come i premi
// (forma e forza giuste per il giorno).
//
// Chi e' lo decide il giorno e il posto, non il caso del momento: la faccia
// vista in fila la mattina e' la stessa che ti trovi in lotta, anche dopo una
// pausa. Cinque schede d'allenatore (TRAINER_PASSANTE_0..4), una per posto;
// GetTrainerStructFromId (include/data.h) chiede qui chi sono oggi.

#include "global.h"
#include "config/palestra.h"
#include "atti.h"
#include "data.h"
#include "event_data.h"
#include "pokemon.h"
#include "premio.h"
#include "random.h"
#include "string_util.h"
#include "text.h"
#include "constants/event_objects.h"
#include "constants/opponents.h"
#include "constants/trainers.h"
#include "passanti.h"

#define POSTI 5
#define PROB_PASSANTE 40       // su cento, per ogni posto normale

struct Classe
{
    u8 classe;
    u16 pic;
    u16 gfx;
    u8 femmina;
    u8 tipi[2];
};

static const struct Classe sClassi[] = {
    { TRAINER_CLASS_YOUNGSTER,    TRAINER_PIC_YOUNGSTER,         OBJ_EVENT_GFX_YOUNGSTER,         0, { TYPE_NORMAL,   TYPE_BUG } },
    { TRAINER_CLASS_LASS,         TRAINER_PIC_LASS,              OBJ_EVENT_GFX_RAGAZZA,           1, { TYPE_FAIRY,    TYPE_NORMAL } },
    { TRAINER_CLASS_HIKER,        TRAINER_PIC_HIKER,             OBJ_EVENT_GFX_HIKER,             0, { TYPE_ROCK,     TYPE_GROUND } },
    { TRAINER_CLASS_BLACK_BELT,   TRAINER_PIC_BLACK_BELT,        OBJ_EVENT_GFX_BLACK_BELT,        0, { TYPE_FIGHTING, TYPE_FIGHTING } },
    { TRAINER_CLASS_PSYCHIC,      TRAINER_PIC_PSYCHIC_M,         OBJ_EVENT_GFX_PSYCHIC_M,         0, { TYPE_PSYCHIC,  TYPE_PSYCHIC } },
    { TRAINER_CLASS_PSYCHIC,      TRAINER_PIC_PSYCHIC_F,         OBJ_EVENT_GFX_LASS,              1, { TYPE_PSYCHIC,  TYPE_FAIRY } },
    { TRAINER_CLASS_BIRD_KEEPER,  TRAINER_PIC_BIRD_KEEPER,       OBJ_EVENT_GFX_MAN_5,             0, { TYPE_FLYING,   TYPE_FLYING } },
    { TRAINER_CLASS_BUG_CATCHER,  TRAINER_PIC_BUG_CATCHER,       OBJ_EVENT_GFX_BUG_CATCHER,       0, { TYPE_BUG,      TYPE_BUG } },
    { TRAINER_CLASS_CAMPER,       TRAINER_PIC_CAMPER,            OBJ_EVENT_GFX_CAMPEGGIATORE,     0, { TYPE_GROUND,   TYPE_GRASS } },
    { TRAINER_CLASS_PICNICKER,    TRAINER_PIC_PICNICKER,         OBJ_EVENT_GFX_CAMPEGGIATRICE,    1, { TYPE_GRASS,    TYPE_NORMAL } },
    { TRAINER_CLASS_COOLTRAINER,  TRAINER_PIC_COOLTRAINER_M,     OBJ_EVENT_GFX_MAN_3,             0, { TYPE_DRAGON,   TYPE_STEEL } },
    { TRAINER_CLASS_COOLTRAINER,  TRAINER_PIC_COOLTRAINER_F,     OBJ_EVENT_GFX_WOMAN_5,           1, { TYPE_WATER,    TYPE_ICE } },
    { TRAINER_CLASS_BEAUTY,       TRAINER_PIC_BEAUTY,            OBJ_EVENT_GFX_BEAUTY,            1, { TYPE_FAIRY,    TYPE_WATER } },
    { TRAINER_CLASS_GENTLEMAN,    TRAINER_PIC_GENTLEMAN,         OBJ_EVENT_GFX_GENTLEMAN,         0, { TYPE_NORMAL,   TYPE_FIRE } },
    { TRAINER_CLASS_RICH_BOY,     TRAINER_PIC_RICH_BOY,          OBJ_EVENT_GFX_RICH_BOY,          0, { TYPE_STEEL,    TYPE_NORMAL } },
    { TRAINER_CLASS_HEX_MANIAC,   TRAINER_PIC_HEX_MANIAC,        OBJ_EVENT_GFX_HEX_MANIAC,        1, { TYPE_GHOST,    TYPE_DARK } },
    { TRAINER_CLASS_RUIN_MANIAC,  TRAINER_PIC_RUIN_MANIAC,       OBJ_EVENT_GFX_SCAVATORE,         0, { TYPE_ROCK,     TYPE_GROUND } },
    { TRAINER_CLASS_FISHERMAN,    TRAINER_PIC_FISHERMAN,         OBJ_EVENT_GFX_FISHERMAN,         0, { TYPE_WATER,    TYPE_WATER } },
    { TRAINER_CLASS_KINDLER,      TRAINER_PIC_KINDLER,           OBJ_EVENT_GFX_MAN_5,             0, { TYPE_FIRE,     TYPE_FIRE } },
    { TRAINER_CLASS_EXPERT,       TRAINER_PIC_EXPERT_M,          OBJ_EVENT_GFX_EXPERT_M,          0, { TYPE_FIGHTING, TYPE_STEEL } },
    { TRAINER_CLASS_EXPERT,       TRAINER_PIC_EXPERT_F,          OBJ_EVENT_GFX_EXPERT_F,          1, { TYPE_PSYCHIC,  TYPE_NORMAL } },
    { TRAINER_CLASS_NINJA_BOY,    TRAINER_PIC_NINJA_BOY,         OBJ_EVENT_GFX_NINJA_BOY,         0, { TYPE_POISON,   TYPE_DARK } },
    { TRAINER_CLASS_SAILOR,       TRAINER_PIC_SAILOR,            OBJ_EVENT_GFX_SAILOR,            0, { TYPE_WATER,    TYPE_FIGHTING } },
    { TRAINER_CLASS_AROMA_LADY,   TRAINER_PIC_AROMA_LADY,        OBJ_EVENT_GFX_PITTRICE,          1, { TYPE_GRASS,    TYPE_GRASS } },
    { TRAINER_CLASS_POKEFAN,      TRAINER_PIC_POKEFAN_M,         OBJ_EVENT_GFX_FAT_MAN,           0, { TYPE_NORMAL,   TYPE_ELECTRIC } },
    { TRAINER_CLASS_POKEFAN,      TRAINER_PIC_POKEFAN_F,         OBJ_EVENT_GFX_POKEFAN_F,         1, { TYPE_FAIRY,    TYPE_NORMAL } },
    { TRAINER_CLASS_TRIATHLETE,   TRAINER_PIC_RUNNING_TRIATHLETE_M, OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M, 0, { TYPE_ELECTRIC, TYPE_FIGHTING } },
    { TRAINER_CLASS_TRIATHLETE,   TRAINER_PIC_RUNNING_TRIATHLETE_F, OBJ_EVENT_GFX_RUNNING_TRIATHLETE_F, 1, { TYPE_FLYING, TYPE_WATER } },
    { TRAINER_CLASS_DRAGON_TAMER, TRAINER_PIC_DRAGON_TAMER,      OBJ_EVENT_GFX_MAN_4,             0, { TYPE_DRAGON,   TYPE_DRAGON } },
    { TRAINER_CLASS_GUITARIST,    TRAINER_PIC_GUITARIST,         OBJ_EVENT_GFX_SUONATORE,         0, { TYPE_ELECTRIC, TYPE_ELECTRIC } },
    { TRAINER_CLASS_POKEMANIAC,   TRAINER_PIC_POKEMANIAC,        OBJ_EVENT_GFX_SECCHIONE,         0, { TYPE_DRAGON,   TYPE_GROUND } },
    { TRAINER_CLASS_SCHOOL_KID,   TRAINER_PIC_SCHOOL_KID_M,      OBJ_EVENT_GFX_SCHOOL_KID_M,      0, { TYPE_BUG,      TYPE_GRASS } },
    { TRAINER_CLASS_SCHOOL_KID,   TRAINER_PIC_SCHOOL_KID_F,      OBJ_EVENT_GFX_GIRL_3,            1, { TYPE_NORMAL,   TYPE_FAIRY } },
    { TRAINER_CLASS_COLLECTOR,    TRAINER_PIC_COLLECTOR,         OBJ_EVENT_GFX_MANIAC,            0, { TYPE_STEEL,    TYPE_GHOST } },
    { TRAINER_CLASS_PKMN_BREEDER, TRAINER_PIC_POKEMON_BREEDER_F, OBJ_EVENT_GFX_WOMAN_3,           1, { TYPE_NORMAL,   TYPE_WATER } },
    { TRAINER_CLASS_PKMN_RANGER,  TRAINER_PIC_POKEMON_RANGER_M,  OBJ_EVENT_GFX_CAMPER,            0, { TYPE_GRASS,    TYPE_FLYING } },
    { TRAINER_CLASS_PKMN_RANGER,  TRAINER_PIC_POKEMON_RANGER_F,  OBJ_EVENT_GFX_PICNICKER,         1, { TYPE_ICE,      TYPE_GRASS } },
};

static const u8 sNomiM[][TRAINER_NAME_LENGTH + 1] = {
    _("GINO"), _("TONIO"), _("ALDO"), _("BRUNO"), _("CARLO"), _("DARIO"), _("ENZO"),
    _("FABIO"), _("GUIDO"), _("IVO"), _("LUCA"), _("MARIO"), _("NICO"), _("OSCAR"),
    _("PAOLO"), _("RENZO"), _("SANDRO"), _("TEO"), _("UGO"), _("VALERIO"), _("ZENO"),
    _("ARTURO"), _("BEPPE"), _("CESARE"), _("DINO"), _("ELIO"), _("FILIPPO"), _("GIACOMO"),
    _("LEO"), _("MATTEO"), _("NANDO"), _("OTTAVIO"),
};
static const u8 sNomiF[][TRAINER_NAME_LENGTH + 1] = {
    _("ANNA"), _("BICE"), _("CLARA"), _("DORA"), _("ELSA"), _("FEDE"), _("GIULIA"),
    _("ILDA"), _("LAURA"), _("MARTA"), _("NINA"), _("OLGA"), _("PIA"), _("RITA"),
    _("SARA"), _("TINA"), _("VIOLA"), _("ZOE"), _("ADA"), _("BEA"), _("CHIARA"),
    _("DILETTA"), _("EMMA"), _("FLORA"), _("GRETA"), _("IRENE"), _("LUCIA"), _("MIA"),
    _("NORA"), _("PAOLA"), _("SOFIA"), _("VERA"),
};

static EWRAM_DATA struct Trainer sScheda = {0};
EWRAM_DATA u8 gPassantiForzati = 0;   // il menu di prova: domani tutti passanti

static const u16 sPostiInFila[POSTI] = {
    VAR_SFIDA_0, VAR_SFIDA_1, VAR_SFIDA_2, VAR_SFIDA_3, VAR_SFIDA_4,
};

// un numero fisso per (giorno, posto, partita): la stessa persona tutto il giorno
static u32 Seme(u32 posto)
{
    u32 s = VarGet(VAR_GIORNO) * 2654435761u + posto * 40503u
          + gSaveBlock2Ptr->playerTrainerId[0] * 977u + gSaveBlock2Ptr->playerTrainerId[1] * 131u;

    s ^= s >> 15;
    s *= 2246822519u;
    s ^= s >> 13;
    return s;
}

static const struct Classe *ClasseDi(u32 posto)
{
    return &sClassi[Seme(posto) % ARRAY_COUNT(sClassi)];
}

static const u8 *NomeDi(u32 posto)
{
    u32 s = Seme(posto) >> 8;

    if (ClasseDi(posto)->femmina)
        return sNomiF[s % ARRAY_COUNT(sNomiF)];
    return sNomiM[s % ARRAY_COUNT(sNomiM)];
}

bool32 TrainerEPassante(u32 trainerNum)
{
    return trainerNum >= TRAINER_PASSANTE_0 && trainerNum < TRAINER_PASSANTE_0 + POSTI;
}

const struct Trainer *StrutturaPassante(u32 trainerNum)
{
    u32 posto = trainerNum - TRAINER_PASSANTE_0;
    const struct Classe *c = ClasseDi(posto);

    sScheda = gTrainers[DIFFICULTY_NORMAL][trainerNum];
    sScheda.trainerClass = c->classe;
    sScheda.trainerPic = c->pic;
    sScheda.gender = c->femmina;
    sScheda.encounterMusic = c->femmina ? TRAINER_ENCOUNTER_MUSIC_FEMALE : TRAINER_ENCOUNTER_MUSIC_MALE;
    StringCopy(sScheda.trainerName, NomeDi(posto));
    return &sScheda;
}

// Tre Pokemon nell'atto I, quattro dopo: dei due tipi della classe, pescati
// come i premi. I livelli e le evoluzioni li mette ScalaSquadraSfidante.
u32 SquadraPassante(struct Pokemon *party, u32 trainerNum)
{
    u16 specie[PARTY_SIZE];
    const struct Classe *c = ClasseDi(trainerNum - TRAINER_PASSANTE_0);
    u32 i, quanti = AttoCorrente() == ATTO_PALESTRA ? SQUADRA_SFIDA : SQUADRA_SFIDA + 1;

    quanti = PescaSquadraDelTipo(c->tipi, 2, specie, quanti);
    for (i = 0; i < quanti; i++)
    {
        // CreateMon non da' mosse: senza, l'IA cambiava Pokemon per sempre
        CreateMon(&party[i], specie[i], 5, Random32(), OTID_STRUCT_RANDOM_NO_SHINY);
        GiveMonInitialMoveset(&party[i]);
    }
    return quanti;
}

// La mattina, dopo il sorteggio: qualche posto normale va a uno sconosciuto.
// Mai alla Lega (li' bussano solo i nomi grossi), mai l'asso, gli Elite o i
// capipalestra, che vengono messi dopo.
void MischiaPassanti(void)
{
    u32 i;

    // alla Lega no; e il primo giorno nemmeno: si comincia con facce note
    if (AttoCorrente() == ATTO_LEGA || VarGet(VAR_GIORNO) < 2)
        return;
    for (i = 0; i < POSTI; i++)
        if (VarGet(sPostiInFila[i]) < QUANTI_SFIDANTI && (gPassantiForzati || (Random() % 100) < PROB_PASSANTE))
            VarSet(sPostiInFila[i], PASSANTE_IN_FILA);
    gPassantiForzati = 0;
}

// Le facce in fila: chiamato da coda.inc dopo le facce degli altri.
void FacceDeiPassanti(void)
{
    u32 i;

    for (i = 0; i < POSTI; i++)
        if (VarGet(sPostiInFila[i]) == PASSANTE_IN_FILA)
            VarSet(VAR_OBJ_GFX_ID_0 + i, ClasseDi(i)->gfx);
}

// VAR_0x8004 = il posto. Mette "CLASSE NOME" in STR_VAR_1 e restituisce
// quale battuta dice (0..5).
u16 DescriviPassante(void)
{
    u32 posto = gSpecialVar_0x8004 % POSTI;
    const struct Classe *c = ClasseDi(posto);
    u8 *p = StringCopy(gStringVar1, gTrainerClasses[c->classe].name);

    *p++ = CHAR_SPACE;
    StringCopy(p, NomeDi(posto));
    return (Seme(posto) >> 16) % 6;
}
