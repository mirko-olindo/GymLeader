// LE FOTOGRAFIE DELLE SCHERMATE — gli occhi per chi non puo' giocare.
//
// Ogni test apre una nostra schermata, la fa girare qualche fotogramma
// (premendo tasti finti), e stampa la memoria video: grafica, colori, sprite
// e registri. assets/tools/fotografa.py la ricompone in un PNG.
//
//    make check TESTS="Schermo"   ->   python3 assets/tools/fotografa.py
//
// Non controlla niente da solo: serve a GUARDARE.

#include "global.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "palette.h"
#include "pokemon.h"
#include "test/test.h"
#include "creazione.h"
#include "premio.h"
#include "scheda.h"
#include "title_screen.h"
#include "main_menu.h"
#include "constants/species.h"

static const char sHex[] = "0123456789abcdef";

static void Stampa(const char *etichetta, const u8 *da, u32 quanti)
{
    char riga[2 + 128 + 1];
    u32 i, j;

    for (i = 0; i < quanti; i += 64)
    {
        for (j = 0; j < 64; j++)
        {
            riga[j * 2] = sHex[da[i + j] >> 4];
            riga[j * 2 + 1] = sHex[da[i + j] & 15];
        }
        riga[128] = '\0';
        Test_MgbaPrintf("@F %s %d %s", etichetta, i, riga);
    }
}

static void Fotografa(const char *nome)
{
    u16 reg[16];

    reg[0] = REG_DISPCNT;
    reg[1] = REG_BG0CNT; reg[2] = REG_BG1CNT; reg[3] = REG_BG2CNT; reg[4] = REG_BG3CNT;
    reg[5] = GetGpuReg(REG_OFFSET_BG0HOFS); reg[6] = GetGpuReg(REG_OFFSET_BG0VOFS);
    reg[7] = GetGpuReg(REG_OFFSET_BG1HOFS); reg[8] = GetGpuReg(REG_OFFSET_BG1VOFS);
    reg[9] = GetGpuReg(REG_OFFSET_BG2HOFS); reg[10] = GetGpuReg(REG_OFFSET_BG2VOFS);
    reg[11] = GetGpuReg(REG_OFFSET_BG3HOFS); reg[12] = GetGpuReg(REG_OFFSET_BG3VOFS);
    reg[13] = REG_BLDCNT; reg[14] = REG_BLDY; reg[15] = 0;
    Test_MgbaPrintf("@F INIZIO %s", nome);
    Stampa("REG", (const u8 *)reg, 64 - 32);
    Stampa("PAL", (const u8 *)PLTT, PLTT_SIZE);
    Stampa("OAM", (const u8 *)OAM, OAM_SIZE);
    Stampa("VRAM", (const u8 *)VRAM, 0x18000);
    Test_MgbaPrintf("@F FINE %s", nome);
}

// Fa girare la schermata: n fotogrammi, coi tasti premuti al primo.
static void Gira(u32 n, u16 tasti)
{
    u32 i;

    for (i = 0; i < n; i++)
    {
        gMain.newKeys = (i == 0) ? tasti : 0;
        gMain.heldKeys = gMain.newKeys;
        gMain.callback2();
        VBlankIntrWait();
    }
}

static void Squadra(void)
{
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_CHARMELEON, 18, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_PONYTA, 17, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    VarSet(VAR_TIPO, 1);
    VarSet(VAR_GIORNO, 7);
    VarSet(VAR_FAMA, 64);
    VarSet(VAR_RISPETTO, 31);
    VarSet(VAR_VITTORIE, 6);
}

static void Fine(void)
{
    SetVBlankCallback(NULL);
    SetMainCallback2(CB2_TestRunner);
}

TEST("Schermo: scheda")
{
    KNOWN_LEAKING;
    Squadra();
    gMain.savedCallback = CB2_TestRunner;
    SetMainCallback2(CB2_ApriScheda);
    Gira(60, 0);
    Fotografa("scheda");
    Gira(40, R_BUTTON);
    Fotografa("tipi");
    Gira(40, R_BUTTON);
    Fotografa("registro");
    Fine();
}

TEST("Schermo: bacheca")
{
    KNOWN_LEAKING;
    Squadra();
    ApriBacheca();
    Gira(60, 0);
    Fotografa("bacheca");
    Fine();
}

TEST("Schermo: premio")
{
    KNOWN_LEAKING;
    Squadra();
    VarSet(VAR_PREMIO, 0);
    SetMainCallback2(CB2_SchermataPremio);
    Gira(60, 0);
    Fotografa("premio_strada");
    Gira(40, A_BUTTON);
    Fotografa("premio_pokemon");
    Fine();
}

TEST("Schermo: staff")
{
    KNOWN_LEAKING;
    Squadra();
    SetMainCallback2(CB2_SchermataPassivo);
    Gira(60, 0);
    Fotografa("staff");
    Fine();
}

TEST("Schermo: creazione")
{
    KNOWN_LEAKING;
    Squadra();
    VarSet(VAR_TIPO, 0);
    VarSet(VAR_ASPETTO, 0);
    AzzeraCreazione();
    SetMainCallback2(CB2_CreazioneCapopalestra);
    Gira(60, 0);
    Fotografa("prologo_1_hoenn");
    Gira(250, 0);
    Fotografa("prologo_2_porta");
    Gira(150, 0);
    Fotografa("prologo_3_titolo");
    Gira(60, A_BUTTON);
    Fotografa("creazione_saluto");
    Gira(40, A_BUTTON);
    Gira(40, A_BUTTON);
    Gira(40, A_BUTTON);
    Fotografa("creazione_dopo");
    Fine();
}

TEST("Schermo: titolo")
{
    KNOWN_LEAKING;
    SetMainCallback2(CB2_InitTitleScreen);
    Gira(150, 0);
    Fotografa("avvio_titolo");
    Gira(6, 0); Fotografa("avvio_titolo_b");
    Gira(6, 0); Fotografa("avvio_titolo_c");
    Gira(6, 0); Fotografa("avvio_titolo_d");
    Gira(6, 0); Fotografa("avvio_titolo_e");
    Fine();
}

TEST("Schermo: menu iniziale")
{
    KNOWN_LEAKING;
    SetMainCallback2(CB2_InitMainMenu);
    Gira(90, 0);
    Fotografa("avvio_menu");
    Fine();
}

TEST("Schermo: trailer")
{
    KNOWN_LEAKING;
    AvviaTrailer();
    Gira(600, 0);
    Fotografa("avvio_trailer");
    Fine();
}
