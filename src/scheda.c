// LA SCHEDA DEL CAPOPALESTRA — dal menu Start, voce PALESTRA.
//
// Giorno, atto, fama, rispetto, staff e tipi aperti si vedevano solo di
// sfuggita, in un messaggio a fine giornata. Qui stanno fermi. E dietro, con
// L e R, il REGISTRO DELLE LEGGENDE: le 88 sagome, che si colorano quando
// una leggenda viene con te. Una collezione si gode guardandola.
//
// Pagina 0 = la scheda; 1 = i tipi; dalla 2 il registro, 32 per pagina.

#include "global.h"
#include "bg.h"
#include "config/palestra.h"
#include "atti.h"
#include "elite.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "passivi.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "leggende.h"
#include "rivale.h"
#include "traguardi.h"
#include "sfondo.h"

#define COLONNE   8
#define RIGHE     4
#define PER_PAGINA (COLONNE * RIGHE)
#define TAG_SEGNO  6200
#define TAG_OMBRA  6201
#define NESSUNO_SPR 0xFF
#define PRIMA_DEL_REGISTRO 2   // scheda e tipi

enum { FIN_TESTA, FIN_CORPO, FIN_PIEDE };

struct Scheda
{
    u8 pagina;          // 0 la scheda, poi il registro
    u8 cursore;
    u8 icone[PER_PAGINA];
    u8 segno;
    u8 esci;
};

static EWRAM_DATA struct Scheda *sS = NULL;

static const struct BgTemplate sBgScheda[] = {
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 0 },
    SFONDO_BG_TEMPLATE,
};

static const struct WindowTemplate sFinestreScheda[] = {
    [FIN_TESTA] = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 0, .width = 28,
                    .height = 2, .paletteNum = 15, .baseBlock = 1 },
    [FIN_CORPO] = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 3, .width = 28,
                    .height = 13, .paletteNum = 15, .baseBlock = 57 },
    [FIN_PIEDE] = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 16, .width = 28,
                    .height = 4, .paletteNum = 15, .baseBlock = 421 },
    DUMMY_WIN_TEMPLATE,
};

// pannelli scuri del colore della palestra, testo bianco: leggibile sopra
// qualunque sfondo (vedi la nota in premio.c)
#define PANNELLO 14
static const u8 sChiaro[] = { PANNELLO, TEXT_COLOR_WHITE, 10 };
static const u8 sSpento[] = { PANNELLO, TEXT_COLOR_LIGHT_GRAY, PANNELLO };

// lo stesso ordine di sTipiScelti in creazione.c: i primi sei sono aperti
static const u8 sNomiTipo[18][12] = {
    _("FUOCO"), _("ACQUA"), _("ELETTRO"), _("SPETTRO"), _("ACCIAIO"), _("FOLLETTO"),
    _("ERBA"), _("PSICO"), _("BUIO"), _("DRAGO"), _("LOTTA"), _("VOLANTE"),
    _("TERRA"), _("ROCCIA"), _("COLEOTTERO"), _("VELENO"), _("GHIACCIO"), _("NORMALE"),
};

// il segno attorno alla leggenda puntata
static const u32 sSegno_Gfx[] = INCGFX_U32("graphics/capopalestra/riquadro.png", ".4bpp");
static const u16 sSegno_Pal[] = INCGFX_U16("graphics/capopalestra/riquadro.png", ".gbapal");
static const struct SpriteSheet sFogliaSegno = { sSegno_Gfx, 32 * 32 / 2, TAG_SEGNO };
static const struct SpritePalette sPaletteSegno = { sSegno_Pal, TAG_SEGNO };
static const struct OamData sOamSegno = {
    .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1,
};
static void Pulsa(struct Sprite *sprite)
{
    // fuori dal registro resta spento: il lampeggio lo riaccendeva anche
    // sopra la scheda e i tipi
    if (sS != NULL && sS->pagina < 2)
    {
        sprite->invisible = TRUE;
        return;
    }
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

// LE SAGOME: chi non e' ancora nel registro si vede, ma tutto scuro.
static const u16 sOmbra_Pal[16] = {
    // grigio-azzurro, non quasi nero: sul pannello scuro non si vedevano
    RGB(0, 0, 0), RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18),
    RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18),
    RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18), RGB(12, 14, 18),
};
static const struct SpritePalette sPaletteOmbra = { sOmbra_Pal, TAG_OMBRA };

static u32 Pagine(void)
{
    return PRIMA_DEL_REGISTRO + (QuanteLeggendeInTutto() + PER_PAGINA - 1) / PER_PAGINA;
}

static void Riga(u32 fin, u32 x, u32 y, const u8 *colori, const u8 *testo)
{
    AddTextPrinterParameterized3(fin, FONT_NORMAL, x, y, colori, TEXT_SKIP_DRAW, testo);
}

static void Numero(u8 *dest, const u8 *etichetta, u32 n)
{
    StringCopy(dest, etichetta);
    ConvertIntToDecimalStringN(gStringVar2, n, STR_CONV_MODE_LEFT_ALIGN, 5);
    StringAppend(dest, gStringVar2);
}

static void Testa(void)
{
    u8 riga[48];

    FillWindowPixelBuffer(FIN_TESTA, PIXEL_FILL(PANNELLO));
    if (sS->pagina == 1)
    {
        StringCopy(riga, COMPOUND_STRING("TIPI APERTI E CHIUSI"));
    }
    else if (sS->pagina == 0)
    {
        StringCopy(riga, COMPOUND_STRING("PALESTRA "));
        StringAppend(riga, sNomiTipo[(VarGet(VAR_TIPO) >= 1 && VarGet(VAR_TIPO) <= 18)
                                     ? VarGet(VAR_TIPO) - 1 : 0]);
    }
    else
    {
        Numero(riga, COMPOUND_STRING("REGISTRO DELLE LEGGENDE  "), QuanteRegistrate());
        StringAppend(riga, COMPOUND_STRING("/"));
        ConvertIntToDecimalStringN(gStringVar2, QuanteLeggendeInTutto(), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(riga, gStringVar2);
    }
    Riga(FIN_TESTA, 0, 1, sChiaro, riga);
    CopyWindowToVram(FIN_TESTA, COPYWIN_FULL);
}

static void Piede(void)
{
    u8 riga[48];
    u32 i;

    FillWindowPixelBuffer(FIN_PIEDE, PIXEL_FILL(PANNELLO));
    if (sS->pagina == 0)
    {
        // l'obiettivo, coi numeri: dove porta tutto questo (src/traguardi.c)
        ScriviObiettivo(riga);
        Riga(FIN_PIEDE, 0, 0, sChiaro, riga);
    }
    if (sS->pagina == 1)
        Riga(FIN_PIEDE, 0, 0, sSpento, COMPOUND_STRING("Ogni tipo chiuso lo apre un Elite."));
    if (sS->pagina >= PRIMA_DEL_REGISTRO)
    {
        i = (sS->pagina - PRIMA_DEL_REGISTRO) * PER_PAGINA + sS->cursore;
        if (LeggendaNumeroPresa(i))
            StringCopy(riga, GetSpeciesName(SpecieDellaLeggenda(i)));
        else
            StringCopy(riga, COMPOUND_STRING("???"));
        Riga(FIN_PIEDE, 0, 0, sChiaro, riga);
        // il posto si dice sempre: e' la voce che ti ci porta
        Riga(FIN_PIEDE, 96, 0, sSpento, LuogoDellaLeggenda(i));
    }
    StringCopy(riga, COMPOUND_STRING("{L_BUTTON}{R_BUTTON} pagina  "));
    ConvertIntToDecimalStringN(gStringVar2, sS->pagina + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringAppend(riga, gStringVar2);
    StringAppend(riga, COMPOUND_STRING("/"));
    ConvertIntToDecimalStringN(gStringVar2, Pagine(), STR_CONV_MODE_LEFT_ALIGN, 2);
    StringAppend(riga, gStringVar2);
    StringAppend(riga, COMPOUND_STRING("   {B_BUTTON} esci"));
    Riga(FIN_PIEDE, 0, 16, sSpento, riga);
    CopyWindowToVram(FIN_PIEDE, COPYWIN_FULL);
}

static void Scheda(void)
{
    static const u8 *const sAtti[] = {
        // corti: "I - il capopalestra" usciva dal riquadro a destra
        COMPOUND_STRING("I"), COMPOUND_STRING("I"),
        COMPOUND_STRING("II, il titolo"), COMPOUND_STRING("III, la Lega"),
    };
    u8 riga[48];
    u32 i, atto = AttoCorrente();

    FillWindowPixelBuffer(FIN_CORPO, PIXEL_FILL(PANNELLO));
    Numero(riga, COMPOUND_STRING("Giorno "), VarGet(VAR_GIORNO));
    Riga(FIN_CORPO, 0, 0, sChiaro, riga);
    StringCopy(riga, COMPOUND_STRING("Atto "));
    StringAppend(riga, sAtti[atto < 4 ? atto : 1]);
    Riga(FIN_CORPO, 96, 0, sChiaro, riga);
    Numero(riga, COMPOUND_STRING("Fama "), VarGet(VAR_FAMA));
    Riga(FIN_CORPO, 0, 14, sChiaro, riga);
    Numero(riga, COMPOUND_STRING("Rispetto "), VarGet(VAR_RISPETTO));
    Riga(FIN_CORPO, 96, 14, sChiaro, riga);
    Numero(riga, COMPOUND_STRING("Vittorie "), VarGet(VAR_VITTORIE));
    Riga(FIN_CORPO, 0, 28, sChiaro, riga);
    Numero(riga, COMPOUND_STRING("Staff "), QuantoStaff());
    Riga(FIN_CORPO, 96, 28, sChiaro, riga);

    // IL RIVALE: a che punto e' lui
    Riga(FIN_CORPO, 0, 42, sSpento, COMPOUND_STRING("Rivale"));
    DescriviRivale(riga);
    Riga(FIN_CORPO, 48, 42, sChiaro, riga);

    // a cosa servono, detto una volta per tutte: la fama si spende, il
    // rispetto alza la qualita'
    AddTextPrinterParameterized3(FIN_CORPO, FONT_SMALL, 0, 60, sSpento, TEXT_SKIP_DRAW,
        COMPOUND_STRING("FAMA: la spendi in bacheca, sblocca i traguardi"));
    AddTextPrinterParameterized3(FIN_CORPO, FONT_SMALL, 0, 72, sSpento, TEXT_SKIP_DRAW,
        COMPOUND_STRING("RISPETTO: premi piu' forti, attira le leggende"));
    CopyWindowToVram(FIN_CORPO, COPYWIN_FULL);
}

// I TIPI, in una pagina loro: in fondo alla scheda non ci stavano e si
// accavallavano. Tre colonne, carattere normale; accesi gli aperti.
static void Tipi(void)
{
    u32 i;

    FillWindowPixelBuffer(FIN_CORPO, PIXEL_FILL(PANNELLO));
    for (i = 0; i < 18; i++)
        Riga(FIN_CORPO, (i % 3) * 76, (i / 3) * 16,
             TipoSbloccato(i) ? sChiaro : sSpento, sNomiTipo[i]);
    CopyWindowToVram(FIN_CORPO, COPYWIN_FULL);
}

static void TogliIcone(void)
{
    u32 i;

    for (i = 0; i < PER_PAGINA; i++)
    {
        if (sS->icone[i] != NESSUNO_SPR)
            FreeAndDestroyMonIconSprite(&gSprites[sS->icone[i]]);
        sS->icone[i] = NESSUNO_SPR;
    }
}

static void PosizioneIcona(u32 k, s16 *x, s16 *y)
{
    // quattro righe fra 40 e 112: l'ultima finiva sopra il testo in fondo
    *x = 24 + (k % COLONNE) * 28;
    *y = 40 + (k / COLONNE) * 24;
}

static void Registro(void)
{
    u32 k, ombra = IndexOfSpritePaletteTag(TAG_OMBRA);
    s16 x, y;

    FillWindowPixelBuffer(FIN_CORPO, PIXEL_FILL(PANNELLO));
    CopyWindowToVram(FIN_CORPO, COPYWIN_FULL);
    for (k = 0; k < PER_PAGINA; k++)
    {
        u32 i = (sS->pagina - PRIMA_DEL_REGISTRO) * PER_PAGINA + k;

        if (i >= QuanteLeggendeInTutto())
            break;
        PosizioneIcona(k, &x, &y);
        sS->icone[k] = CreateMonIconNoPersonality(SpecieDellaLeggenda(i),
                           LeggendaNumeroPresa(i) ? SpriteCB_MonIcon : SpriteCallbackDummy, x, y, 0);
        if (sS->icone[k] < MAX_SPRITES)
        {
            // sopra il pannello scuro (BG0 ha priorita' 0): se no spariscono
            gSprites[sS->icone[k]].oam.priority = 0;
            if (!LeggendaNumeroPresa(i))
                gSprites[sS->icone[k]].oam.paletteNum = ombra;
        }
    }
}

static void Segno(void)
{
    s16 x, y;

    if (sS->segno >= MAX_SPRITES)
        return;
    gSprites[sS->segno].invisible = (sS->pagina < PRIMA_DEL_REGISTRO);
    PosizioneIcona(sS->cursore, &x, &y);
    gSprites[sS->segno].x = x;
    gSprites[sS->segno].y = y + 2;
}

static void Disegna(void)
{
    TogliIcone();
    Testa();
    if (sS->pagina == 0)
        Scheda();
    else if (sS->pagina == 1)
        Tipi();
    else
        Registro();
    Piede();
    Segno();
}

static u32 QuanteInPagina(void)
{
    u32 dopo = (sS->pagina - PRIMA_DEL_REGISTRO) * PER_PAGINA, tutte = QuanteLeggendeInTutto();

    return tutte - dopo < PER_PAGINA ? tutte - dopo : PER_PAGINA;
}

static void Task_Scheda(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (sS->esci)
    {
        TogliIcone();
        if (sS->segno < MAX_SPRITES)
            DestroySprite(&gSprites[sS->segno]);
        FreeMonIconPalettes();
        FreeAllWindowBuffers();
        TRY_FREE_AND_SET_NULL(sS);
        DestroyTask(taskId);
        SetMainCallback2(gMain.savedCallback);
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sS->esci = TRUE;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    }
    else if (JOY_NEW(R_BUTTON) || JOY_NEW(L_BUTTON))
    {
        u32 n = Pagine();

        sS->pagina = JOY_NEW(R_BUTTON) ? (sS->pagina + 1) % n : (sS->pagina + n - 1) % n;
        sS->cursore = 0;
        PlaySE(SE_SELECT);
        Disegna();
    }
    else if (sS->pagina >= PRIMA_DEL_REGISTRO)
    {
        s32 c = sS->cursore, q = QuanteInPagina();

        if (JOY_NEW(DPAD_RIGHT))      c++;
        else if (JOY_NEW(DPAD_LEFT))  c--;
        else if (JOY_NEW(DPAD_DOWN))  c += COLONNE;
        else if (JOY_NEW(DPAD_UP))    c -= COLONNE;
        else return;
        if (c < 0 || c >= q)
            return;
        sS->cursore = c;
        PlaySE(SE_SELECT);
        Piede();
        Segno();
    }
}

static void VBlank_Scheda(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Scheda(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    DoScheduledBgTilemapCopiesToVram();
}

void CB2_ApriScheda(void)
{
    u32 i;

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgScheda, ARRAY_COUNT(sBgScheda));
    InitWindows(sFinestreScheda);
    DeactivateAllTextPrinters();
    ClearScheduledBgCopiesToVram();

    sS = AllocZeroed(sizeof(*sS));
    for (i = 0; i < PER_PAGINA; i++)
        sS->icone[i] = NESSUNO_SPR;

    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    CaricaSfondo(SFONDO_SCHEDA);
    gPlttBufferUnfaded[0] = RGB(6, 8, 13);
    gPlttBufferFaded[0] = RGB(6, 8, 13);
    LoadMonIconPalettes();
    LoadSpritePalette(&sPaletteOmbra);
    LoadSpriteSheet(&sFogliaSegno);
    LoadSpritePalette(&sPaletteSegno);
    sS->segno = CreateSprite(&sModelloSegno, 0, 0, 1);
    if (sS->segno < MAX_SPRITES)
        gSprites[sS->segno].oam.priority = 0;

    for (i = 0; i < ARRAY_COUNT(sFinestreScheda) - 1; i++)
        PutWindowTilemap(i);
    Disegna();
    ScheduleBgCopyTilemapToVram(0);

    CreateTask(Task_Scheda, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlank_Scheda);
    SetMainCallback2(CB2_Scheda);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(0);
    ShowBg(1);
}
