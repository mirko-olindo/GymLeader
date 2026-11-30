#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/opponents.h"
#include "constants/trainers.h"

u8 CreaSquadraPerCollaudo(struct Pokemon *party, u16 trainerNum);

// OGNI AVVERSARIO DEVE POTER ATTACCARE. Un Pokemon senza mosse usabili viene
// giudicato inutile dall'IA e cambiato: con una squadra intera cosi', la lotta
// diventava una fila di cambi. Qui si costruiscono le squadre vere, a piu'
// livelli, e si cerca chi scende in campo senza niente da fare.
static u32 PrimoSenzaMosse(u16 trainer)
{
    u32 i, m, quanti = CreaSquadraPerCollaudo(gEnemyParty, trainer);

    for (i = 0; i < quanti && i < PARTY_SIZE; i++)
    {
        u32 buone = 0;

        if (GetMonData(&gEnemyParty[i], MON_DATA_SPECIES) == SPECIES_NONE)
            continue;
        for (m = 0; m < MAX_MON_MOVES; m++)
            if (GetMonData(&gEnemyParty[i], MON_DATA_MOVE1 + m) != MOVE_NONE
             && GetMonData(&gEnemyParty[i], MON_DATA_PP1 + m) > 0)
                buone++;
        if (buone == 0)
            return trainer * 100000 + GetMonData(&gEnemyParty[i], MON_DATA_SPECIES) * 10
                 + (GetMonData(&gEnemyParty[i], MON_DATA_MOVE1) != MOVE_NONE);
    }
    return 0;
}

TEST("Capopalestra: ogni avversario ha mosse usabili")
{
    u32 livello = 5, t, cattivo = 0;
    PARAMETRIZE { livello = 5; }
    PARAMETRIZE { livello = 15; }
    PARAMETRIZE { livello = 30; }
    PARAMETRIZE { livello = 55; }

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_GENGAR, livello, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    VarSet(VAR_GIORNO, 10);
    VarSet(VAR_TIPO, 4);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE;

    for (t = SFIDANTE_PRIMO; t <= TRAINER_PASSANTE_4 && cattivo == 0; t++)
    {
        if (t == TRAINER_SPECCHIO_M || t == TRAINER_SPECCHIO_F)
            continue;
        cattivo = PrimoSenzaMosse(t);
    }
    EXPECT_EQ(cattivo, 0);
}

TEST("Capopalestra: le mosse vanno chieste dopo CreateMon")
{
    struct Pokemon mon;
    CreateMon(&mon, SPECIES_UMBREON, 30, 0, OTID_STRUCT_PLAYER_ID);
    GiveMonInitialMoveset(&mon);
    EXPECT_NE(GetMonData(&mon, MON_DATA_MOVE1), MOVE_NONE);
}
