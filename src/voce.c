// LA VOCE SULLA MAPPA — le tre voci come puntine su Hoenn.
//
// Prima la voce era la stessa schermata dei premi: tre icone in fila e un
// nome. Ma una spedizione e' un viaggio, e un viaggio si sceglie guardando
// dove porta. Qui c'e' la mappa della regione (quella dei centri Pokemon),
// sopra le tre icone nei loro posti, sotto chi e', dove e che prova.

#include "global.h"
#include "bg.h"
#include "config/palestra.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "region_map.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "leggende.h"

#define VOCI 3
#define TAG_SEGNO 6100

enum { FIN_TITOLO, FIN_SOTTO };

struct Voci
{
    struct RegionMap mappa;
    u16 specie[VOCI];
    u8 icone[VOCI];
    u8 segno;
    u8 quante;
    u8 cursore;
    u8 stato;
    s16 x[VOCI], y[VOCI];
};

static EWRAM_DATA struct Voci *sV = NULL;

static const struct BgTemplate sBgVoci[] = {
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .screenSize = 0,
      .paletteMode = 0, .priority = 0, .baseTile = 0 },
    { .bg = 2, .charBaseIndex = 2, .mapBaseIndex = 28, .screenSize = 2,
      .paletteMode = 1, .priority = 2, .baseTile = 0 },
};

static const struct WindowTemplate sFinestreVoci[] = {
    [FIN_TITOLO] = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 1, .width = 28,
                     .height = 2, .paletteNum = 15, .baseBlock = 1 },
    [FIN_SOTTO]  = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 15, .width = 28,
                     .height = 4, .paletteNum = 15, .baseBlock = 57 },
    DUMMY_WIN_TEMPLATE,
};

static const u8 sColori[] = { TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY };

// il segno sotto la voce puntata: lo stesso riquadro che pulsa nei premi
static const u32 sSegno_Gfx[] = INCGFX_U32("graphics/capopalestra/riquadro.png", ".4bpp");
static const u16 sSegno_Pal[] = INCGFX_U16("graphics/capopalestra/riquadro.png", ".gbapal");
static const struct SpriteSheet sFogliaSegno = { sSegno_Gfx, 32 * 32 / 2, TAG_SEGNO };
static const struct SpritePalette sPaletteSegno = { sSegno_Pal, TAG_SEGNO };
static const struct OamData sOamSegno = {
    .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1,
};
static void Pulsa(struct Sprite *sprite)
{
    if (++sprite->data[0] > 24)
    {
        sprite->data[0] = 0;
        sprite->invisible ^= 1;
    }
}
static const struct SpriteTemplate sModelloSegno = {
    .tileTag = TAG_SEGNO, .paletteTag = TAG_SEGNO, .oam = &sOamSegno,
    .anims = gDummySpriteAnimTable, .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable, .callback = Pulsa,
};

static void Scrivi(u32 fin, u32 riga, const u8 *testo)
{
    AddTextPrinterParameterized3(fin, FONT_NORMAL, 4, riga * 16, sColori, TEXT_SKIP_DRAW, testo);
}

static void Disegna(void)
{
    u8 riga[64];
    u32 i, specie = sV->specie[sV->cursore];

    FillWindowPixelBuffer(FIN_TITOLO, PIXEL_FILL(TEXT_COLOR_WHITE));
    StringCopy(riga, COMPOUND_STRING("LA VOCE  "));
    StringAppend(riga, COMPOUND_STRING("{A_BUTTON} parti   Registro "));
    ConvertIntToDecimalStringN(gStringVar2, QuanteRegistrate(), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(riga, gStringVar2);
    StringAppend(riga, COMPOUND_STRING("/"));
    ConvertIntToDecimalStringN(gStringVar2, QuanteLeggendeInTutto(), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(riga, gStringVar2);
    Scrivi(FIN_TITOLO, 0, riga);

    FillWindowPixelBuffer(FIN_SOTTO, PIXEL_FILL(TEXT_COLOR_WHITE));
    StringCopy(riga, GetSpeciesName(specie));
    StringAppend(riga, COMPOUND_STRING("  Lv"));
    ConvertIntToDecimalStringN(gStringVar2, LivelloDellaVoce(specie), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(riga, gStringVar2);
    if (LeggendaRegistrata(specie))
        StringAppend(riga, COMPOUND_STRING("  (gia' tuo)"));
    Scrivi(FIN_SOTTO, 0, riga);
    TitoloDellaVoce(specie, riga);
    Scrivi(FIN_SOTTO, 1, riga);
    CopyWindowToVram(FIN_TITOLO, COPYWIN_FULL);
    CopyWindowToVram(FIN_SOTTO, COPYWIN_FULL);

    // la puntata sta un poco piu' in alto, e col segno attorno
    for (i = 0; i < sV->quante; i++)
        if (sV->icone[i] < MAX_SPRITES)
            gSprites[sV->icone[i]].y2 = (i == sV->cursore) ? -4 : 0;
    if (sV->segno < MAX_SPRITES)
    {
        gSprites[sV->segno].x = sV->x[sV->cursore];
        gSprites[sV->segno].y = sV->y[sV->cursore] + 2;
    }
}

static void VBlank_Voci(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Voci(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    DoScheduledBgTilemapCopiesToVram();
}

static void Esci(u8 taskId)
{
    u32 i;

    for (i = 0; i < sV->quante; i++)
        if (sV->icone[i] < MAX_SPRITES)
            FreeAndDestroyMonIconSprite(&gSprites[sV->icone[i]]);
    if (sV->segno < MAX_SPRITES)
        DestroySprite(&gSprites[sV->segno]);
    FreeMonIconPalettes();
    FreeRegionMapIconResources();
    FreeAllWindowBuffers();
    TRY_FREE_AND_SET_NULL(sV);
    DestroyTask(taskId);
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void Task_Voci(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (sV->stato == 1)
    {
        Esci(taskId);
        return;
    }
    if (JOY_NEW(DPAD_RIGHT) || JOY_NEW(DPAD_DOWN))
    {
        sV->cursore = (sV->cursore + 1) % sV->quante;
        PlaySE(SE_SELECT);
        Disegna();
    }
    else if (JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_UP))
    {
        sV->cursore = (sV->cursore + sV->quante - 1) % sV->quante;
        PlaySE(SE_SELECT);
        Disegna();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        ScegliVoce(sV->specie[sV->cursore]);
        sV->stato = 1;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    }
}

static void CB2_ApriVoci(void)
{
    u32 i, j;

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(1, sBgVoci, ARRAY_COUNT(sBgVoci));
    InitWindows(sFinestreVoci);
    DeactivateAllTextPrinters();
    ClearScheduledBgCopiesToVram();

    InitRegionMap(&sV->mappa, FALSE);
    // il testo: tavolozza 15, come nelle altre nostre schermate. La mappa e'
    // a 256 colori ma usa solo le prime righe della tavolozza.
    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    LoadMonIconPalettes();
    LoadSpriteSheet(&sFogliaSegno);
    LoadSpritePalette(&sPaletteSegno);

    sV->quante = SorteggiaVoci(sV->specie, VOCI);
    if (sV->quante == 0)
    {
        sV->specie[0] = SPECIES_RAYQUAZA;
        sV->quante = 1;
    }
    for (i = 0; i < sV->quante; i++)
    {
        PosizioneSullaMappa(sV->specie[i], &sV->x[i], &sV->y[i]);
        // due voci nello stesso posto: la seconda un poco piu' in la'
        for (j = 0; j < i; j++)
            if (sV->x[j] == sV->x[i] && sV->y[j] == sV->y[i])
                sV->x[i] += 14;
        sV->icone[i] = CreateMonIconNoPersonality(sV->specie[i], SpriteCB_MonIcon,
                                                  sV->x[i], sV->y[i] - 6, 0);
        if (sV->icone[i] < MAX_SPRITES)
            gSprites[sV->icone[i]].oam.priority = 0;
    }
    sV->segno = CreateSprite(&sModelloSegno, sV->x[0], sV->y[0], 1);
    sV->cursore = 0;

    PutWindowTilemap(FIN_TITOLO);
    PutWindowTilemap(FIN_SOTTO);
    Disegna();
    ScheduleBgCopyTilemapToVram(0);

    CreateTask(Task_Voci, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlank_Voci);
    SetMainCallback2(CB2_Voci);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(0);
    ShowBg(2);
}

// il special: dalla bacheca alla mappa
void ApriVoci(void)
{
    sV = AllocZeroed(sizeof(*sV));
    if (sV == NULL)
    {
        ScriptContext_Enable();
        return;
    }
    SetMainCallback2(CB2_ApriVoci);
}
