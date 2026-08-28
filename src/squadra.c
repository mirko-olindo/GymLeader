// LA SQUADRA FRA UNA SFIDA E L'ALTRA.
//
// Fra un avversario e il successivo si apre la squadra vera, quella del
// menu: si riordina, si guardano i riassunti, si danno oggetti, e da li'
// (schermata riassunto -> mosse) si cambiano le mosse, perche' questo
// gioco ha il ricordamosse totale acceso.
//
// E' il momento in cui si prepara la risposta a quello che si e' appena
// visto: la squadra si aggiusta fra un incontro e l'altro, non durante.

#include "global.h"
#include "squadra.h"
#include "party_menu.h"
#include "overworld.h"
#include "script.h"
#include "task.h"
#include "palette.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "constants/field_weather.h"
#include "main.h"

static void Task_ApriSquadra(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(CB2_SquadraFraLeSfide);
        DestroyTask(taskId);
    }
}

void SistemaLaSquadra(void)
{
    LockPlayerFieldControls();
    FadeScreen(FADE_TO_BLACK, 0);
    CreateTask(Task_ApriSquadra, 10);
}
