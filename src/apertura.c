// LA SCHERMATA D'APERTURA — l'immagine di Mirko, a pieno schermo.
//
// Sul Game Boy una schermata non e' un'immagine: e' un mosaico di caselle da
// otto per otto, piu' una mappa che dice quale casella va dove. Le tre parti
// (caselle, mappa, tavolozze) le prepara assets/tools/sfondo.py.
//
// Sedici tavolozze da sedici colori: fino a 256 in tutto, ma a gruppi di
// sedici per casella. E' per questo che il cielo, che e' una sfumatura
// lunga, si vede a fasce se ci si mette il naso sopra.

#include "global.h"
#include "apertura.h"
#include "bg.h"
#include "decompress.h"
#include "gpu_regs.h"
#include "main.h"
#include "palette.h"
#include "constants/rgb.h"
#include "scanline_effect.h"
#include "task.h"
#include "sound.h"
#include "constants/songs.h"
#include "m4a.h"
#include "constants/rgb.h"
#include "title_screen.h"

// Quanto resta a schermo prima di passare al titolo, se non tocchi niente.
#define FERMA_IMMAGINE   (60 * 4)

static const u32 sAperturaGfx[]     = INCGFX_U32("graphics/apertura/apertura.png", ".4bpp.smol");
static const u32 sAperturaTilemap[] = INCGFX_U32("graphics/apertura/apertura.bin", ".smolTM");
static const u16 sAperturaPal[]     = INCGFX_U16("graphics/apertura/apertura.pal", ".gbapal");

// da quanti fotogrammi e' a schermo
static u16 sQuantoResta;

// Carica l'immagine dove le si dice: la usano sia questa schermata sia
// quella del titolo, che la mettono in due posti diversi della memoria video.
void CaricaApertura(u32 caselle, u32 mappa)
{
    DecompressDataWithHeaderVram(sAperturaGfx, (void *)caselle);
    DecompressDataWithHeaderVram(sAperturaTilemap, (void *)mappa);
    // TUTTE E SEDICI le tavolozze: ogni casella ne sceglie una, e caricarne
    // meno vuol dire caselle coi colori di qualcun altro.
    LoadPalette(sAperturaPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP * 16);
}

static void VBlankCB_Apertura(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_Apertura(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
        CpuFill32(0, (void *)VRAM, VRAM_SIZE);
        CpuFill32(0, (void *)OAM, OAM_SIZE);
        CpuFill16(0, (void *)PLTT, PLTT_SIZE);
        ResetPaletteFade();
        sQuantoResta = 0;
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();

        // le caselle in fondo alla memoria video, la mappa piu' su: sono i
        // due indirizzi che BG0CNT indica qui sotto
        CaricaApertura(BG_CHAR_ADDR(0), BG_SCREEN_ADDR(28));

        SetGpuReg(REG_OFFSET_BG0CNT, BGCNT_PRIORITY(0)
                                   | BGCNT_CHARBASE(0)
                                   | BGCNT_SCREENBASE(28)
                                   | BGCNT_16COLOR
                                   | BGCNT_TXT256x256);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        // La musica comincia QUI e prosegue nel titolo senza ricominciare:
        // sono due schermate ma un momento solo.
        m4aSongNumStart(MUS_APERTURA);
        EnableInterrupts(INTR_FLAG_VBLANK);
        SetVBlankCallback(VBlankCB_Apertura);
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON;
        gMain.state++;
        break;

    case 1:     // si resta a guardarla, finche' non passa il tempo o premi
        UpdatePaletteFade();
        if (gPaletteFade.active)
            break;
        sQuantoResta++;
        if (sQuantoResta >= FERMA_IMMAGINE || (gMain.newKeys & (A_BUTTON | B_BUTTON | START_BUTTON)))
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gMain.state++;
        }
        break;

    case 2:
        UpdatePaletteFade();
        if (!gPaletteFade.active)
            SetMainCallback2(CB2_InitTitleScreen);
        break;
    }
}
