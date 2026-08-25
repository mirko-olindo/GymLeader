// IL PREMIO DELLA VITTORIA
//
// Una schermata, non un menu a tendina: le due strade si guardano invece di
// leggerle. A sinistra una Poke Ball, a destra lo strumento in palio, e un
// riquadro dorato che pulsa attorno a quella puntata.
//
// Scegliendo la Poke Ball si passa alla seconda schermata: TRE Pokemon del
// TUO tipo fra cui scegliere — non uno a caso e amen. Leggendari compresi, e
// ognuno puo' uscire cromatico: quelli nascono con tutti i valori
// individuali al massimo, e cambiano la corsa.

#include "global.h"
#include "battle_main.h"
#include "bg.h"
#include "config/palestra.h"
#include "constants/items.h"
#include "constants/pokemon.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "item.h"
#include "item_icon.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "passivi.h"
#include "premio.h"
#include "random.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"

#define SCELTE        3          // quanti Pokemon si offrono
#define PROB_CROMATICO 10        // uno su dieci
#define MAX_CANDIDATI 200

// CreatePicSprite non restituisce SPRITE_NONE quando fallisce: restituisce
// 0xFFFF. Salvarlo in un u8 lo tronca, e leggere gSprites[255] esce
// dall'array — e' da li' che venivano gli sprite neri.
#define NESSUNO      0xFFFF
#define VALIDO(id)   ((id) < MAX_SPRITES)

enum { FASE_STRADA, FASE_POKEMON, FASE_PASSIVO };
// Due impaginazioni diverse, due gruppi di finestre.
//
// La scelta fra le due strade e' una MODALE: un riquadro al centro e basta.
// La scelta fra i tre Pokemon ha bisogno di tutto lo schermo — sopra il nome,
// in mezzo quello puntato in grande, sotto le tre icone in fila.
#define FIN_MODALE 0
#define FIN_TITOLO 1
#define FIN_NOME   2
#define FIN_AIUTO  3

#define MOD_X       4            // la modale, in caselle
#define MOD_Y       5
#define MOD_L      22
// PIU' ALTA DI PRIMA.
//
// Con undici caselle le tre scelte finivano a y=52 e la descrizione partiva a
// y=54: si scrivevano addosso, e a schermo si leggeva un impasto. La modale
// sta a cinque caselle dal bordo, e lo schermo ne e' alto venti: quattordici
// ci stanno comode.
#define MOD_A      14
// dentro la modale, in pixel relativi alla finestra. Fra una riga e l'altra
// ci vogliono almeno trenta pixel: le icone sono alte ventiquattro e con
// meno spazio si toccavano.
#define RIGA_TIT    2
#define RIGA_UNO   22
#define RIGA_DUE   48
#define RIGA_AIUTO 96
#define X_FRECCIA   4
#define X_NOME     56
// l'icona e' uno sprite: coordinate assolute, e il suo centro sta in mezzo
#define ICONA_X    (MOD_X * 8 + 32)
#define ICONA_Y1   (MOD_Y * 8 + RIGA_UNO + 8)
#define ICONA_Y2   (MOD_Y * 8 + RIGA_DUE + 8)

#define TAG_RIQUADRO 6000
#define TAG_BALL     6001
#define TAG_OGGETTO  6002

struct Premio
{
    u8 fase;
    u8 cursore;
    u16 specie[SCELTE];
    bool8 cromatico[SCELTE];
    u16 strumento;
    u16 grande;                 // u16! vedi NESSUNO
    u8 riquadro;
    u8 icone[SCELTE];
    u8 ball;
    u8 oggetto;
    u8 offerti[3];              // quali passivi si possono prendere
    u8 quantiOfferti;
};

static EWRAM_DATA struct Premio sDati = {0};
static struct Premio *const sP = &sDati;

static const struct BgTemplate sBg[] = {
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 0 },
};

static const struct WindowTemplate sFinestre[] = {
    [FIN_MODALE] = { .bg = 0, .tilemapLeft = MOD_X, .tilemapTop = MOD_Y,
                     .width = MOD_L, .height = MOD_A, .paletteNum = 15,
                     .baseBlock = 1 },
    [FIN_TITOLO] = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 1,
                     .width = 28, .height = 2, .paletteNum = 15, .baseBlock = 177 },
    [FIN_NOME]   = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 15,
                     .width = 28, .height = 2, .paletteNum = 15, .baseBlock = 233 },
    [FIN_AIUTO]  = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 18,
                     .width = 28, .height = 2, .paletteNum = 15, .baseBlock = 289 },
    DUMMY_WIN_TEMPLATE,
};
static const u8 sColori[] = { TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY };

static const u32 sRiquadro_Gfx[] = INCGFX_U32("graphics/capopalestra/riquadro.png", ".4bpp");
static const u16 sRiquadro_Pal[] = INCGFX_U16("graphics/capopalestra/riquadro.png", ".gbapal");
static const struct SpriteSheet sFogliaRiquadro = { sRiquadro_Gfx, 32 * 32 / 2, TAG_RIQUADRO };
static const struct SpritePalette sPaletteRiquadro = { sRiquadro_Pal, TAG_RIQUADRO };
static const struct OamData sOamRiquadro = {
    .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 0,
};
static void Pulsa(struct Sprite *sprite);
static const struct SpriteTemplate sModelloRiquadro = {
    .tileTag = TAG_RIQUADRO, .paletteTag = TAG_RIQUADRO, .oam = &sOamRiquadro,
    .anims = gDummySpriteAnimTable, .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable, .callback = Pulsa,
};

static void Pulsa(struct Sprite *sprite)
{
    if (++sprite->data[0] > 28)
    {
        sprite->data[0] = 0;
        sprite->invisible ^= 1;
    }
}

// Gli strumenti che cambiano una lotta. Niente pozioni: quelle si comprano.
static const u16 sStrumenti[] = {
    ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_CHOICE_SPECS, ITEM_CHOICE_SCARF,
    ITEM_LIFE_ORB, ITEM_FOCUS_SASH, ITEM_ASSAULT_VEST, ITEM_EVIOLITE,
    ITEM_ROCKY_HELMET, ITEM_SITRUS_BERRY, ITEM_EXPERT_BELT, ITEM_MUSCLE_BAND,
    ITEM_WISE_GLASSES, ITEM_SHELL_BELL, ITEM_QUICK_CLAW, ITEM_BRIGHT_POWDER,
};

// Del tipo giusto, leggendari compresi: e' un premio, non una selezione.
// Si scartano solo le forme che da sole non esistono.
static bool32 VaBene(u32 specie, u32 tipo)
{
    const struct SpeciesInfo *info;

    if (specie == SPECIES_NONE || specie >= NUM_SPECIES || !IsSpeciesEnabled(specie))
        return FALSE;
    info = &gSpeciesInfo[specie];
    if (info->baseHP == 0)
        return FALSE;
    if (info->isMegaEvolution || info->isPrimalReversion || info->isUltraBurst
     || info->isGigantamax || info->isTeraForm || info->isTotem)
        return FALSE;
    return GetSpeciesType(specie, 0) == tipo || GetSpeciesType(specie, 1) == tipo;
}

static void Sorteggia(void)
{
    static const u8 sTipi[6] = {
        TYPE_FIRE, TYPE_WATER, TYPE_ELECTRIC, TYPE_GHOST, TYPE_STEEL, TYPE_FAIRY,
    };
    u16 *urna = Alloc(MAX_CANDIDATI * sizeof(u16));
    u32 quanti = 0, specie, i, tipo;

    tipo = VarGet(VAR_TIPO);
    tipo = (tipo >= 1 && tipo <= 6) ? sTipi[tipo - 1] : TYPE_FIRE;

    if (urna != NULL)
    {
        for (specie = 1; specie < NUM_SPECIES && quanti < MAX_CANDIDATI; specie++)
            if (VaBene(specie, tipo))
                urna[quanti++] = specie;
    }
    for (i = 0; i < SCELTE; i++)
    {
        sP->specie[i] = quanti ? urna[Random() % quanti] : SPECIES_BULBASAUR;
        sP->cromatico[i] = (Random() % PROB_CROMATICO) == 0;
    }
    if (urna != NULL)
        Free(urna);
    sP->strumento = sStrumenti[Random() % ARRAY_COUNT(sStrumenti)];
}

// ------------------------------------------------------------------ disegni --
static void Riga(u8 fin, u32 x, u32 y, const u8 *testo)
{
    AddTextPrinterParameterized3(fin, FONT_NORMAL, x, y, sColori,
                                 TEXT_SKIP_DRAW, testo);
}

static void RigaCentrata(u8 fin, u32 largh, u32 y, const u8 *testo)
{
    Riga(fin, GetStringCenterAlignXOffset(FONT_NORMAL, testo, largh), y, testo);
}

// Le finestre si accendono e si spengono a coppie: la modale per la prima
// scelta, le tre a fascia per la seconda. Lasciarle tutte accese vuol dire
// scritte una sopra l'altra — ed e' quello che si vedeva.
static void SoloModale(bool32 modale)
{
    if (modale)
    {
        ClearWindowTilemap(FIN_TITOLO);
        ClearWindowTilemap(FIN_NOME);
        ClearWindowTilemap(FIN_AIUTO);
        PutWindowTilemap(FIN_MODALE);
        FillWindowPixelBuffer(FIN_MODALE, PIXEL_FILL(1));
        SetStandardWindowBorderStyle(FIN_MODALE, FALSE);
    }
    else
    {
        // ClearWindowTilemap svuota solo l'interno: la CORNICE sta fuori dalla
        // finestra e restava a schermo, un riquadro vuoto in mezzo alla
        // seconda pagina con le icone che ci finivano sotto.
        ClearStdWindowAndFrameToTransparent(FIN_MODALE, FALSE);
        ClearWindowTilemap(FIN_MODALE);
        PutWindowTilemap(FIN_TITOLO);
        PutWindowTilemap(FIN_NOME);
        PutWindowTilemap(FIN_AIUTO);
        FillWindowPixelBuffer(FIN_TITOLO, PIXEL_FILL(0));
        FillWindowPixelBuffer(FIN_NOME, PIXEL_FILL(0));
        FillWindowPixelBuffer(FIN_AIUTO, PIXEL_FILL(0));
    }
}

// Senza questa il testo non arriva mai a schermo: e' quello che mancava.
static void ChiudiDisegno(bool32 modale)
{
    if (modale)
    {
        CopyWindowToVram(FIN_MODALE, COPYWIN_FULL);
    }
    else
    {
        CopyWindowToVram(FIN_TITOLO, COPYWIN_FULL);
        CopyWindowToVram(FIN_NOME, COPYWIN_FULL);
        CopyWindowToVram(FIN_AIUTO, COPYWIN_FULL);
    }
    ScheduleBgCopyTilemapToVram(0);
}

static void Pulisci(void)
{
    u32 i;

    if (VALIDO(sP->grande))
        FreeAndDestroyMonPicSprite(sP->grande);
    sP->grande = NESSUNO;
    if (sP->riquadro != SPRITE_NONE)
    {
        DestroySprite(&gSprites[sP->riquadro]);
        sP->riquadro = SPRITE_NONE;
    }
    for (i = 0; i < SCELTE; i++)
    {
        if (VALIDO(sP->icone[i]))
            FreeAndDestroyMonIconSprite(&gSprites[sP->icone[i]]);
        sP->icone[i] = SPRITE_NONE;
    }
    if (VALIDO(sP->ball))
    {
        DestroySpriteAndFreeResources(&gSprites[sP->ball]);
        sP->ball = SPRITE_NONE;
    }
    if (VALIDO(sP->oggetto))
    {
        DestroySpriteAndFreeResources(&gSprites[sP->oggetto]);
        sP->oggetto = SPRITE_NONE;
    }
}

static void MettiRiquadro(s16 x, s16 y)
{
    if (sP->riquadro == SPRITE_NONE)
        sP->riquadro = CreateSprite(&sModelloRiquadro, x, y, 0);
    if (sP->riquadro != SPRITE_NONE)
    {
        gSprites[sP->riquadro].x = x;
        gSprites[sP->riquadro].y = y;
        gSprites[sP->riquadro].invisible = FALSE;
        gSprites[sP->riquadro].data[0] = 0;
    }
}

static void DisegnaStrada(void)
{
    u8 riga[40];

    Pulisci();
    SoloModale(TRUE);

    // Le icone stanno a x=ICONA_X, la freccia a sinistra e il nome a destra:
    // prima erano tutte e tre nello stesso punto e l'icona copriva il resto.
    sP->ball = AddItemIconSprite(TAG_BALL, TAG_BALL, ITEM_POKE_BALL);
    if (VALIDO(sP->ball))
    {
        gSprites[sP->ball].x = ICONA_X;
        gSprites[sP->ball].y = ICONA_Y1;
        gSprites[sP->ball].x2 = gSprites[sP->ball].y2 = 0;
        gSprites[sP->ball].oam.priority = 0;
    }
    sP->oggetto = AddItemIconSprite(TAG_OGGETTO, TAG_OGGETTO, sP->strumento);
    if (VALIDO(sP->oggetto))
    {
        gSprites[sP->oggetto].x = ICONA_X;
        gSprites[sP->oggetto].y = ICONA_Y2;
        gSprites[sP->oggetto].x2 = gSprites[sP->oggetto].y2 = 0;
        gSprites[sP->oggetto].oam.priority = 0;
    }

    RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_TIT, COMPOUND_STRING("Cosa prendi?"));

    Riga(FIN_MODALE, X_FRECCIA, RIGA_UNO,
         sP->cursore == 0 ? COMPOUND_STRING("{RIGHT_ARROW}") : COMPOUND_STRING(" "));
    Riga(FIN_MODALE, X_NOME, RIGA_UNO, COMPOUND_STRING("UN POKEMON"));

    Riga(FIN_MODALE, X_FRECCIA, RIGA_DUE,
         sP->cursore == 1 ? COMPOUND_STRING("{RIGHT_ARROW}") : COMPOUND_STRING(" "));
    StringCopy(riga, GetItemName(sP->strumento));
    Riga(FIN_MODALE, X_NOME, RIGA_DUE, riga);
    // COSA FA. Il nome di uno strumento non dice niente a chi non lo
    // conosce gia', e scegliere fra un Pokemon e una parola non e' scegliere.
    // La descrizione e' quella del gioco, tagliata alla prima riga: nella
    // modale non ce ne sta di piu'.
    if (sP->cursore == 1)
    {
        const u8 *d = GetItemDescription(sP->strumento);
        u32 n;

        for (n = 0; n < sizeof(riga) - 1 && d[n] != EOS && d[n] != CHAR_NEWLINE
                    && d[n] != CHAR_PROMPT_SCROLL && d[n] != CHAR_PROMPT_CLEAR; n++)
            riga[n] = d[n];
        riga[n] = EOS;
        RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_AIUTO - 16, riga);
    }
    RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_AIUTO,
                 COMPOUND_STRING("{DPAD_UPDOWN} scegli    {A_BUTTON} prendi"));

    ChiudiDisegno(TRUE);
}

static void DisegnaPokemon(void)
{
    u8 riga[48];
    u32 i;

    Pulisci();
    SoloModale(FALSE);

    // A fascia, come la schermata di creazione: sopra la domanda, in mezzo
    // quello puntato in grande, sotto le tre icone in fila col riquadro.
    // Tre fasce che non si toccano: 24-88 il grande, 84-116 le icone,
    // 120 in giu' le scritte.
    sP->grande = CreateMonPicSprite(sP->specie[sP->cursore], sP->cromatico[sP->cursore],
                                    0, TRUE, 120, 56, 9, sP->specie[sP->cursore]);
    for (i = 0; i < SCELTE; i++)
    {
        bool32 puntato = (i == sP->cursore);

        // quello puntato sta un poco piu' in alto: si vede da lontano
        sP->icone[i] = CreateMonIconNoPersonality(sP->specie[i], SpriteCallbackDummy,
                                                  72 + i * 48, 100 - (puntato ? 5 : 0), 0);
        if (VALIDO(sP->icone[i]))
            gSprites[sP->icone[i]].oam.priority = 0;
    }
    MettiRiquadro(72 + sP->cursore * 48, 95);

    RigaCentrata(FIN_TITOLO, 28 * 8, 1, COMPOUND_STRING("Chi ti porti dietro?"));
    StringCopy(gStringVar1, GetSpeciesName(sP->specie[sP->cursore]));
    if (sP->cromatico[sP->cursore])
        StringExpandPlaceholders(riga, COMPOUND_STRING("{STR_VAR_1} - CROMATICO!"));
    else
        StringCopy(riga, gStringVar1);
    // IL LIVELLO A CUI ARRIVA. Senza, si sceglieva alla cieca: un nome non
    // dice se quello ti serve stasera o fra dieci giornate.
    StringAppend(riga, COMPOUND_STRING("  Lv"));
    ConvertIntToDecimalStringN(gStringVar2, LivelloSfidanteOggi(),
                               STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(riga, gStringVar2);
    RigaCentrata(FIN_NOME, 28 * 8, 1, riga);
    RigaCentrata(FIN_AIUTO, 28 * 8, 1,
                 COMPOUND_STRING("{DPAD_LEFTRIGHT} guarda  {A_BUTTON} prendi  {B_BUTTON} indietro"));
    ChiudiDisegno(FALSE);
}

// Il premio che non e' entrato in squadra, in attesa che tu decida chi
// lasciare andare. Sta fuori dalla memoria che la schermata si libera
// uscendo: deve sopravvivere alla schermata stessa.
static struct Pokemon sInAttesa;

// ------------------------------------------------------------------- l'uso --
static void Consegna(void)
{
    if (MODO_COLLAUDO) DebugPrintf("PREMIO: consegnato");
    u32 specie = sP->specie[sP->cursore];
    bool32 cromatico = sP->cromatico[sP->cursore];
    struct Pokemon nuovo;
    u32 i, max = MAX_PER_STAT_IVS;

    CreateMon(&nuovo, specie, LivelloSfidanteOggi(), Random32(), OTID_STRUCT_PLAYER_ID);
    // E LE MOSSE. CreateMon non le da': le mettono le funzioni che la
    // avvolgono, e questa e' quella nuda. Senza, il premio arrivava senza
    // nemmeno una mossa e in campo attaccava a testate.
    //
    // E' la seconda cosa che CreateMon non fa e sembra facesse: l'altra sono
    // le statistiche, che restano a zero. Vedi CalculateMonStats qui sotto.
    GiveMonInitialMoveset(&nuovo);
    if (MODO_COLLAUDO)
        DebugPrintf("PREMIO: creato specie %d liv %d PSmax %d", specie,
                    LivelloSfidanteOggi(), GetMonData(&nuovo, MON_DATA_MAX_HP));
    SetMonData(&nuovo, MON_DATA_IS_SHINY, &cromatico);
    if (cromatico)
    {
        // "I cromatici sono piu' forti": valori individuali al massimo.
        for (i = 0; i < NUM_STATS; i++)
            SetMonData(&nuovo, MON_DATA_HP_IV + i, &max);
    }
    // SEMPRE. CreateMon in questa espansione NON calcola le statistiche: le
    // lascia a zero finche' non lo chiedi. Chiamandolo solo per i cromatici,
    // tutti gli altri arrivavano con zero punti salute, cioe' svenuti.
    CalculateMonStats(&nuovo);
    // IN FORZE. Alcuni arrivavano esausti: dopo aver toccato valori
    // individuali e statistiche i punti salute restavano quelli di prima, e
    // per certe specie voleva dire zero. Un premio non si consegna svenuto.
    {
        u32 pieni = GetMonData(&nuovo, MON_DATA_MAX_HP);
        u32 niente = 0;

        SetMonData(&nuovo, MON_DATA_HP, &pieni);
        SetMonData(&nuovo, MON_DATA_STATUS, &niente);
        if (MODO_COLLAUDO)
            DebugPrintf("PREMIO: specie %d liv %d - PS %d su %d",
                        specie, GetMonData(&nuovo, MON_DATA_LEVEL),
                        GetMonData(&nuovo, MON_DATA_HP), pieni);
    }

    // SQUADRA PIENA: NON SI DECIDE DA SOLI.
    //
    // Qui il settimo Pokemon veniva scritto sopra a gPlayerParty[VAR_0x8006],
    // e VAR_0x8006 non lo riempiva nessuno: in pratica il premio cancellava il
    // primo della squadra, senza chiedere e senza dirlo. Adesso resta in
    // attesa, e a scegliere chi lasciare andare e' il giocatore.
    if (CalculatePlayerPartyCount() < PARTY_SIZE)
    {
        gPlayerParty[CalculatePlayerPartyCount()] = nuovo;
        gSpecialVar_0x8007 = FALSE;
    }
    else
    {
        sInAttesa = nuovo;
        gSpecialVar_0x8007 = TRUE;
    }
    CalculatePlayerPartyCount();

    gSpecialVar_0x8004 = specie;
    gSpecialVar_0x8005 = cromatico;
    StringCopy(gStringVar1, GetSpeciesName(specie));
}

static void Esci(void)
{
    Pulisci();
    FreeMonIconPalettes();
    FreeAllWindowBuffers();
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void Task_Premio(u8 taskId)
{
    s32 passo = 0;

    if (gPaletteFade.active)
        return;

    if (JOY_NEW(DPAD_LEFT))       passo = -1;
    else if (JOY_NEW(DPAD_RIGHT)) passo = 1;

    switch (sP->fase)
    {
    case FASE_STRADA:
        if (passo != 0 || JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_DOWN))
        {
            sP->cursore ^= 1;
            PlaySE(SE_SELECT); DisegnaStrada();
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (sP->cursore == 1)
            {
                gSpecialVar_Result = PREMIO_STRUMENTO;
                gSpecialVar_0x8004 = sP->strumento;
                StringCopy(gStringVar1, GetItemName(sP->strumento));
                AddBagItem(sP->strumento, 1);
                DestroyTask(taskId);
                Esci();
                return;
            }
            sP->fase = FASE_POKEMON;
            sP->cursore = 0;
            DisegnaPokemon();
        }
        break;

    case FASE_POKEMON:
        if (passo != 0)
        {
            sP->cursore = (sP->cursore + SCELTE + passo) % SCELTE;
            PlaySE(SE_SELECT); DisegnaPokemon();
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            Consegna();
            gSpecialVar_Result = PREMIO_POKEMON;
            DestroyTask(taskId);
            Esci();
            return;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            sP->fase = FASE_STRADA;
            sP->cursore = 0;
            DisegnaStrada();
        }
        break;
    }
}

static void VBlank_Premio(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Premio(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

// Lo stesso apparecchio serve a tutte e due le schermate: fondo, finestre,
// tavolozze. Cambia solo quello che ci si disegna sopra.
static void PreparaSchermo(void)
{
    u32 i;

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBg, ARRAY_COUNT(sBg));
    InitWindows(sFinestre);
    DeactivateAllTextPrinters();
    ClearScheduledBgCopiesToVram();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    ResetAllPicSprites();
    LoadMonIconPalettes();
    LoadSpriteSheet(&sFogliaRiquadro);
    LoadSpritePalette(&sPaletteRiquadro);

    // la cornice della modale ha bisogno delle sue tessere e della sua
    // tavolozza: senza, il bordo esce come spazzatura
    LoadMessageBoxAndBorderGfx();
    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    gPlttBufferUnfaded[0] = RGB(6, 8, 13);
    gPlttBufferFaded[0] = RGB(6, 8, 13);
    ShowBg(0);
    (void)i;
}

void CB2_SchermataPremio(void)
{
    u32 i;

    if (MODO_COLLAUDO) DebugPrintf("PREMIO: schermata aperta");
    PreparaSchermo();

    memset(sP, 0, sizeof(*sP));
    sP->grande = NESSUNO;
    sP->riquadro = SPRITE_NONE;
    sP->ball = SPRITE_NONE;
    sP->oggetto = SPRITE_NONE;
    for (i = 0; i < SCELTE; i++)
        sP->icone[i] = SPRITE_NONE;
    Sorteggia();

    DisegnaStrada();

    CreateTask(Task_Premio, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(DISPSTAT_VBLANK);
    SetVBlankCallback(VBlank_Premio);
    SetMainCallback2(CB2_Premio);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP
                                | DISPCNT_BG0_ON | DISPCNT_OBJ_ON);
}

// il special che la fa partire dallo script
void ApriSchermataPremio(void)
{
    SetMainCallback2(CB2_SchermataPremio);
}

// --------------------------------------------------------- i passivi -------
// Ogni cinque vittorie. Si offre solo quello che non hai gia': un elenco di
// bonus gia' presi non e' una scelta.
static void RaccogliPassivi(void)
{
    u32 liberi[QUANTI_PASSIVI], quanti = 0, i;

    for (i = 0; i < QUANTI_PASSIVI; i++)
        if (!HaPassivo(1 << i))
            liberi[quanti++] = i;

    sP->quantiOfferti = 0;
    while (sP->quantiOfferti < 3 && quanti > 0)
    {
        u32 preso = Random() % quanti;

        sP->offerti[sP->quantiOfferti++] = liberi[preso];
        liberi[preso] = liberi[--quanti];
    }
}

static void DisegnaPassivo(void)
{
    u32 i;

    Pulisci();
    SoloModale(TRUE);
    RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_TIT,
                 COMPOUND_STRING("La Lega ti riconosce qualcosa."));
    for (i = 0; i < sP->quantiOfferti; i++)
    {
        u32 y = RIGA_UNO + i * 16;

        Riga(FIN_MODALE, X_FRECCIA, y,
             i == sP->cursore ? COMPOUND_STRING("{RIGHT_ARROW}") : COMPOUND_STRING(" "));
        Riga(FIN_MODALE, 20, y, NomePassivo(sP->offerti[i]));
    }
    // La descrizione sotto l'ULTIMA voce, non a un'altezza fissa: con tre
    // scelte quell'altezza cadeva sopra la terza.
    if (sP->quantiOfferti != 0)
        RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_UNO + sP->quantiOfferti * 16 + 2,
                     DescrizionePassivo(sP->offerti[sP->cursore]));
    RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_AIUTO,
                 COMPOUND_STRING("{DPAD_UPDOWN} scegli    {A_BUTTON} prendi"));
    ChiudiDisegno(TRUE);
}

static void Task_Passivo(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if ((JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_LEFT)) && sP->quantiOfferti != 0)
    {
        sP->cursore = (sP->cursore + sP->quantiOfferti - 1) % sP->quantiOfferti;
        PlaySE(SE_SELECT); DisegnaPassivo();
    }
    else if ((JOY_NEW(DPAD_DOWN) || JOY_NEW(DPAD_RIGHT)) && sP->quantiOfferti != 0)
    {
        sP->cursore = (sP->cursore + 1) % sP->quantiOfferti;
        PlaySE(SE_SELECT); DisegnaPassivo();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sP->quantiOfferti != 0)
        {
            PrendiPassivo(1 << sP->offerti[sP->cursore]);
            if (MODO_COLLAUDO) DebugPrintf("PASSIVO: preso il %d, ora VAR=%d", sP->offerti[sP->cursore], VarGet(VAR_PASSIVI));
            StringCopy(gStringVar1, NomePassivo(sP->offerti[sP->cursore]));
        }
        DestroyTask(taskId);
        Esci();
    }
}

void CB2_SchermataPassivo(void)
{
    if (MODO_COLLAUDO) DebugPrintf("PASSIVO: schermata aperta");
    PreparaSchermo();
    memset(sP, 0, sizeof(*sP));
    sP->grande = NESSUNO;
    sP->riquadro = SPRITE_NONE;
    sP->ball = SPRITE_NONE;
    sP->oggetto = SPRITE_NONE;
    RaccogliPassivi();
    DisegnaPassivo();

    CreateTask(Task_Passivo, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(DISPSTAT_VBLANK);
    SetVBlankCallback(VBlank_Premio);
    SetMainCallback2(CB2_Premio);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP
                                | DISPCNT_BG0_ON | DISPCNT_OBJ_ON);
}

void ApriSchermataPassivo(void)
{
    SetMainCallback2(CB2_SchermataPassivo);
}

// e' il momento? Lo chiede lo script prima di aprire la schermata.
u16 TempoDelPassivo(void)
{
    u32 i;

    if (!TempoDiPassivo())
        return FALSE;
    for (i = 0; i < QUANTI_PASSIVI; i++)
        if (!HaPassivo(1 << i))
            return TRUE;
    return FALSE;   // li hai gia' tutti
}

// LO STRUMENTO SI DA' SUBITO.
//
// Un ferrivecchi che finisce in borsa e' un ferrivecchi che ti dimentichi:
// dopo cinque lotte non ricordi piu' di averlo vinto. Il momento in cui
// serve decidere a chi darlo e' quello in cui te lo consegnano.
//
// L'oggetto arriva in VAR_0x8006 (VAR_0x8004 lo riscrive ChoosePartyMon con
// il posto scelto), e chi lo teneva prima se lo vede restituire in borsa
// invece di perderlo.
void DaiStrumentoAlMon(void)
{
    u32 posto = VarGet(VAR_0x8004);
    u16 nuovo = VarGet(VAR_0x8006);
    u16 vecchio;

    if (posto >= CalculatePlayerPartyCount() || nuovo == ITEM_NONE)
    {
        gSpecialVar_Result = FALSE;
        return;
    }

    vecchio = GetMonData(&gPlayerParty[posto], MON_DATA_HELD_ITEM, NULL);
    if (vecchio != ITEM_NONE)
        AddBagItem(vecchio, 1);

    SetMonData(&gPlayerParty[posto], MON_DATA_HELD_ITEM, &nuovo);
    RemoveBagItem(nuovo, 1);

    GetMonData(&gPlayerParty[posto], MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);
    StringCopy(gStringVar2, GetItemName(nuovo));
    gSpecialVar_Result = TRUE;
}

// Chi lasci andare. Il posto lo sceglie ChoosePartyMon e lo lascia in
// VAR_0x8004; qui si scambia, e il nome di chi esce finisce in gStringVar2
// perche' un addio senza nome non e' un addio.
void SostituisciConPremio(void)
{
    u32 posto = VarGet(VAR_0x8004);

    if (posto >= CalculatePlayerPartyCount())
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    GetMonData(&gPlayerParty[posto], MON_DATA_NICKNAME, gStringVar2);
    StringGet_Nickname(gStringVar2);
    gPlayerParty[posto] = sInAttesa;
    CalculatePlayerPartyCount();
    gSpecialVar_Result = TRUE;
}
