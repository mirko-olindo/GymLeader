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
#include "battle_setup.h"
#include "script_pokemon_util.h"
#include "constants/opponents.h"
#include "constants/flags.h"
#include "nomi_elite.h"
#include "leggende.h"
#include "sfondo.h"
#include "sorprese.h"
#include "trainer.h"

#define SCELTE        3          // quanti Pokemon si offrono
#define PROB_CROMATICO 10        // uno su dieci
#define MAX_CANDIDATI 400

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
#define MOD_Y       3
#define MOD_L      22
// PIU' ALTA DI PRIMA.
//
// Con undici caselle le tre scelte finivano a y=52 e la descrizione partiva a
// y=54: si scrivevano addosso, e a schermo si leggeva un impasto. La modale
// sta a cinque caselle dal bordo, e lo schermo ne e' alto venti: quattordici
// ci stanno comode.
#define MOD_A      16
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
    u8 modo;                    // PREMIO_MODO_*, letto da VAR_PREMIO
    u16 ritratto;               // lo staff: il ritratto di chi si presenta
    u8 carte[3];                // la bacheca: le carte di oggi
    u8 quanteCarte;
    u8 iconeCarte[3];
};

static EWRAM_DATA struct Premio sDati = {0};
static struct Premio *const sP = &sDati;

static const struct BgTemplate sBg[] = {
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 0 },
    SFONDO_BG_TEMPLATE,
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
// LEGGIBILITA'. Prima il testo bianco stava su fondo trasparente, cioe' sopra
// lo sfondo disegnato: dove il disegno era chiaro spariva. E la finestra al
// centro aveva fondo bianco e testo bianco. Adesso: le fasce sono pannelli
// scuri del colore della palestra (indice 14 della tavolozza del box, vedi
// monta_box.py) con testo bianco; la finestra al centro e' bianca con testo
// scuro, come i box di Pokemon.
#define PANNELLO 14
static const u8 sSuScuro[] = { PANNELLO, TEXT_COLOR_WHITE, 10 };
static const u8 sSuBianco[] = { TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY };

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

// --- chi si offre ----------------------------------------------------------
//
// LA CURVA. Prima si pescava fra TUTTE le specie del tipo, leggendari
// compresi, con la stessa probabilita': il giorno uno poteva uscire un
// leggendario, il giorno trenta un Caterpie. Adesso:
//
//  · si offre la forma che quella specie avrebbe AL LIVELLO DI OGGI (un
//    Charmander al 40 arriva Charizard), con lo stesso calcolo degli sfidanti;
//  · c'e' un TETTO di forza (la somma delle statistiche base) che sale col
//    livello, e il RISPETTO lo alza: chi si fa rispettare riceve di meglio;
//  · e un PAVIMENTO, perche' al livello quaranta un Luvdisc non e' un premio;
//  · i leggendari non escono qui: si guadagnano con la VOCE della bacheca.
//
// L'OSPITE. Una squadra di un tipo solo ha sempre le stesse debolezze, e in
// doppio si paga. Ogni tanto uno dei tre e' di un altro tipo, scelto fra
// quelli che coprono i tuoi punti deboli; la spedizione ne offre tre.

static bool32 Leggendario(u32 specie)
{
    const struct SpeciesInfo *i = &gSpeciesInfo[specie];

    return i->isRestrictedLegendary || i->isSubLegendary || i->isMythical
        || i->isUltraBeast || i->isParadox;
}

// Si scartano solo le forme che da sole non esistono.
static bool32 Esiste(u32 specie)
{
    const struct SpeciesInfo *info;

    if (specie == SPECIES_NONE || specie >= NUM_SPECIES || !IsSpeciesEnabled(specie))
        return FALSE;
    info = &gSpeciesInfo[specie];
    if (info->baseHP == 0)
        return FALSE;
    return !(info->isMegaEvolution || info->isPrimalReversion || info->isUltraBurst
          || info->isGigantamax || info->isTeraForm || info->isTotem);
}

static bool32 DiTipo(u32 specie, u32 tipo)
{
    return GetSpeciesType(specie, 0) == tipo || GetSpeciesType(specie, 1) == tipo;
}

static u32 Forza(u32 specie)
{
    const struct SpeciesInfo *i = &gSpeciesInfo[specie];

    return i->baseHP + i->baseAttack + i->baseDefense
         + i->baseSpAttack + i->baseSpDefense + i->baseSpeed;
}

static u32 Tetto(u32 extra)
{
    u32 rispetto = VarGet(VAR_RISPETTO);

    if (rispetto > 120)
        rispetto = 120;
    return 330 + LivelloSfidanteOggi() * 6 + rispetto / 2 + extra;
}

// Chi copre le debolezze di ogni tipo: i tipi che battono quelli che ti
// battono. Nell'ordine di VAR_TIPO (1..18), come la creazione.
static const u8 sOspiti[QUANTE_PALESTRE][3] = {
    {TYPE_GRASS,    TYPE_GRASS,    TYPE_GROUND},    // Fuoco: Acqua, Terra, Roccia
    {TYPE_GROUND,   TYPE_FIRE,     TYPE_GROUND},    // Acqua: Erba, Elettro
    {TYPE_WATER,    TYPE_GRASS,    TYPE_ICE},       // Elettro: Terra
    {TYPE_DARK,     TYPE_FAIRY,    TYPE_NORMAL},    // Spettro: Spettro, Buio
    {TYPE_WATER,    TYPE_PSYCHIC,  TYPE_FLYING},    // Acciaio: Fuoco, Lotta, Terra
    {TYPE_GROUND,   TYPE_STEEL,    TYPE_GROUND},    // Folletto: Veleno, Acciaio
    {TYPE_FIRE,     TYPE_FLYING,   TYPE_STEEL},     // Erba: Fuoco, Volante, Veleno, Coleottero, Ghiaccio
    {TYPE_DARK,     TYPE_FAIRY,    TYPE_STEEL},     // Psico: Buio, Spettro, Coleottero
    {TYPE_FIGHTING, TYPE_FAIRY,    TYPE_FIRE},      // Buio: Lotta, Folletto, Coleottero
    {TYPE_STEEL,    TYPE_FAIRY,    TYPE_STEEL},     // Drago: Ghiaccio, Drago, Folletto
    {TYPE_PSYCHIC,  TYPE_FLYING,   TYPE_STEEL},     // Lotta: Psico, Volante, Folletto
    {TYPE_ELECTRIC, TYPE_STEEL,    TYPE_ROCK},      // Volante: Elettro, Ghiaccio, Roccia
    {TYPE_GRASS,    TYPE_FIRE,     TYPE_WATER},     // Terra: Acqua, Erba, Ghiaccio
    {TYPE_STEEL,    TYPE_GRASS,    TYPE_WATER},     // Roccia: Acqua, Erba, Lotta, Terra, Acciaio
    {TYPE_FLYING,   TYPE_ROCK,     TYPE_WATER},     // Coleottero: Fuoco, Volante, Roccia
    {TYPE_GROUND,   TYPE_STEEL,    TYPE_DARK},      // Veleno: Terra, Psico
    {TYPE_WATER,    TYPE_ELECTRIC, TYPE_GRASS},     // Ghiaccio: Fuoco, Lotta, Roccia, Acciaio
    {TYPE_PSYCHIC,  TYPE_FLYING,   TYPE_GHOST},     // Normale: Lotta
};

static u32 TipoPalestraCorrente(void)
{
    u32 t = VarGet(VAR_TIPO);

    return (t >= 1 && t <= QUANTE_PALESTRE) ? t : 1;
}

// Riempie l'urna: le forme che si possono offrire oggi.
//   tipi/quantiTipi  i tipi ammessi
//   leggende         TRUE: solo leggendari (e niente tetto)
static u32 Urna(u16 *urna, const u8 *tipi, u32 quantiTipi, bool32 leggende, u32 extra)
{
    u32 liv = LivelloSfidanteOggi(), tetto = Tetto(extra), quanti = 0, specie, i, j, t;
    u32 pavimento = tetto > 200 ? tetto - 200 : 0;
    u32 giro;

    // due giri: se col pavimento restano troppo pochi, lo si toglie
    for (giro = 0; giro < 2; giro++)
    {
        quanti = 0;
        for (specie = 1; specie < NUM_SPECIES && quanti < MAX_CANDIDATI; specie++)
        {
            u32 forma;
            bool32 ok = FALSE;

            if (!Esiste(specie) || Leggendario(specie) != leggende)
                continue;
            forma = leggende ? specie : FormaPerLivello(specie, liv, specie);
            if (!Esiste(forma))
                continue;
            for (t = 0; t < quantiTipi; t++)
                if (DiTipo(forma, tipi[t]))
                    ok = TRUE;
            if (!ok)
                continue;
            if (!leggende && (Forza(forma) > tetto || (giro == 0 && Forza(forma) < pavimento)))
                continue;
            // la stessa forma arriva da piu' specie (Charmander e Charmeleon
            // al 40 sono tutti e due Charizard): una volta sola
            for (j = 0; j < quanti; j++)
                if (urna[j] == forma)
                    break;
            if (j == quanti)
                urna[quanti++] = forma;
        }
        if (quanti >= 6 || leggende)
            break;
    }
    (void)i;
    return quanti;
}

// Per i passanti (src/passanti.c): quanti Pokemon diversi di quei tipi, della
// forma e della forza giuste per oggi. Restituisce quanti ne ha trovati.
u32 PescaSquadraDelTipo(const u8 *tipi, u32 quantiTipi, u16 *fuori, u32 quanti)
{
    u16 *urna = Alloc(MAX_CANDIDATI * sizeof(u16));
    u32 n, presi = 0, prova;

    if (urna == NULL)
        return 0;
    n = Urna(urna, tipi, quantiTipi, FALSE, 0);
    for (prova = 0; prova < 60 && presi < quanti && n > 0; prova++)
    {
        u32 k = Random() % n, j;

        for (j = 0; j < presi; j++)
            if (fuori[j] == urna[k])
                break;
        if (j == presi)
            fuori[presi++] = urna[k];
    }
    Free(urna);
    if (presi == 0)
        fuori[presi++] = SPECIES_EEVEE;
    return presi;
}

static u32 Pesca(const u16 *urna, u32 quanti, u32 giaPresi)
{
    u32 prova, j, s;

    for (prova = 0; prova < 20 && quanti > 0; prova++)
    {
        s = urna[Random() % quanti];
        for (j = 0; j < giaPresi; j++)
            if (sP->specie[j] == s)
                break;
        if (j == giaPresi)
            return s;
    }
    return quanti ? urna[Random() % quanti] : SPECIES_NONE;
}

static void Sorteggia(void)
{
    u16 *urna = Alloc(MAX_CANDIDATI * sizeof(u16));
    u16 *ospiti = Alloc(MAX_CANDIDATI * sizeof(u16));
    u32 palestra = TipoPalestraCorrente();
    u8 suo = TipoVeroDi(palestra);
    u32 nUrna = 0, nOspiti = 0, i, extra = 0;

    if (sP->modo == PREMIO_MODO_RARO)
        extra = 80;
    extra += TettoInPiuOggi();
    // LA VOCE: tre leggende, ognuna col suo posto e la sua prova. Non si
    // pescano qui: le sceglie leggende.c, che sa chi ti ritiene degno e
    // cosa manca al registro.
    if (sP->modo == PREMIO_MODO_LEGGENDA)
    {
        u32 n = SorteggiaVoci(sP->specie, SCELTE);

        for (i = 0; i < SCELTE; i++)
        {
            if (i >= n)
                sP->specie[i] = n > 0 ? sP->specie[0] : SPECIES_RAYQUAZA;
            sP->cromatico[i] = FALSE;
        }
        if (urna != NULL)
            Free(urna);
        if (ospiti != NULL)
            Free(ospiti);
        return;
    }
    if (urna != NULL)
    {
        if (sP->modo == PREMIO_MODO_LEGGENDA)
        {
            nUrna = Urna(urna, &suo, 1, TRUE, 0);
            if (nUrna < SCELTE)
            {
                // del tuo tipo ce ne sono pochi: la voce parla anche d'altro
                static const u8 sTutti[] = {
                    TYPE_NORMAL, TYPE_FIGHTING, TYPE_FLYING, TYPE_POISON, TYPE_GROUND,
                    TYPE_ROCK, TYPE_BUG, TYPE_GHOST, TYPE_STEEL, TYPE_FIRE, TYPE_WATER,
                    TYPE_GRASS, TYPE_ELECTRIC, TYPE_PSYCHIC, TYPE_ICE, TYPE_DRAGON,
                    TYPE_DARK, TYPE_FAIRY,
                };
                nUrna = Urna(urna, sTutti, ARRAY_COUNT(sTutti), TRUE, 0);
            }
        }
        else
        {
            nUrna = Urna(urna, &suo, 1, FALSE, extra);
        }
    }
    if (ospiti != NULL && sP->modo != PREMIO_MODO_LEGGENDA)
        nOspiti = Urna(ospiti, sOspiti[palestra - 1], 3, FALSE, extra);

    for (i = 0; i < SCELTE; i++)
    {
        bool32 ospite = (sP->modo == PREMIO_MODO_OSPITI)
                     || (i == SCELTE - 1 && sP->modo != PREMIO_MODO_LEGGENDA
                         && (Random() % 3) == 0);

        if (ospite && nOspiti > 0)
            sP->specie[i] = Pesca(ospiti, nOspiti, i);
        else
            sP->specie[i] = Pesca(urna, nUrna, i);
        if (sP->specie[i] == SPECIES_NONE)
            sP->specie[i] = SPECIES_BULBASAUR;
        sP->cromatico[i] = (Random() % PROB_CROMATICO) == 0 || PremioSempreCromatico();
    }
    // dopo l'asso, il primo e' cromatico di sicuro: e' il premio raro
    if (sP->modo == PREMIO_MODO_RARO)
        sP->cromatico[0] = TRUE;
    if (urna != NULL)
        Free(urna);
    if (ospiti != NULL)
        Free(ospiti);
    sP->strumento = sStrumenti[Random() % ARRAY_COUNT(sStrumenti)];
}

// ------------------------------------------------------------------ disegni --
static void Riga(u8 fin, u32 x, u32 y, const u8 *testo)
{
    AddTextPrinterParameterized3(fin, FONT_NORMAL, x, y, fin == FIN_MODALE ? sSuBianco : sSuScuro,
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
        FillWindowPixelBuffer(FIN_TITOLO, PIXEL_FILL(PANNELLO));
        FillWindowPixelBuffer(FIN_NOME, PIXEL_FILL(PANNELLO));
        FillWindowPixelBuffer(FIN_AIUTO, PIXEL_FILL(PANNELLO));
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
    if (VALIDO(sP->ritratto))
        FreeAndDestroyTrainerPicSprite(sP->ritratto);
    sP->ritratto = NESSUNO;
    for (i = 0; i < 3; i++)
    {
        if (VALIDO(sP->iconeCarte[i]))
            DestroySpriteAndFreeResources(&gSprites[sP->iconeCarte[i]]);
        sP->iconeCarte[i] = SPRITE_NONE;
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

    if (sP->modo == PREMIO_MODO_OSPITI)
        RigaCentrata(FIN_TITOLO, 28 * 8, 1, COMPOUND_STRING("Chi incontri in giro per Hoenn?"));
    else if (sP->modo == PREMIO_MODO_LEGGENDA)
    {
        // dove, e che prova: e' su questo che si sceglie
        TitoloDellaVoce(sP->specie[sP->cursore], riga);
        RigaCentrata(FIN_TITOLO, 28 * 8, 1, riga);
    }
    else
        RigaCentrata(FIN_TITOLO, 28 * 8, 1, COMPOUND_STRING("Chi ti porti dietro?"));
    StringCopy(gStringVar1, GetSpeciesName(sP->specie[sP->cursore]));
    if (sP->cromatico[sP->cursore])
        StringExpandPlaceholders(riga, COMPOUND_STRING("{STR_VAR_1} - CROMATICO!"));
    else
        StringCopy(riga, gStringVar1);
    // IL LIVELLO A CUI ARRIVA. Senza, si sceglieva alla cieca: un nome non
    // dice se quello ti serve stasera o fra dieci giornate.
    StringAppend(riga, COMPOUND_STRING("  Lv"));
    ConvertIntToDecimalStringN(gStringVar2, sP->modo == PREMIO_MODO_LEGGENDA
                                            ? LivelloDellaVoce(sP->specie[sP->cursore])
                                            : LivelloSfidanteOggi(),
                               STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(riga, gStringVar2);
    // gia' nel registro: si puo' andare lo stesso, ma lo si sa
    if (sP->modo == PREMIO_MODO_LEGGENDA && LeggendaRegistrata(sP->specie[sP->cursore]))
        StringAppend(riga, COMPOUND_STRING("  (gia' tuo)"));
    RigaCentrata(FIN_NOME, 28 * 8, 1, riga);
    if (sP->modo == PREMIO_MODO_LEGGENDA)
    {
        StringCopy(riga, COMPOUND_STRING("{A_BUTTON} parti   Registro "));
        ConvertIntToDecimalStringN(gStringVar2, QuanteRegistrate(), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(riga, gStringVar2);
        StringAppend(riga, COMPOUND_STRING("/"));
        ConvertIntToDecimalStringN(gStringVar2, QuanteLeggendeInTutto(), STR_CONV_MODE_LEFT_ALIGN, 3);
        StringAppend(riga, gStringVar2);
        RigaCentrata(FIN_AIUTO, 28 * 8, 1, riga);
    }
    else if (sP->modo == PREMIO_MODO_OSPITI)
        RigaCentrata(FIN_AIUTO, 28 * 8, 1, COMPOUND_STRING("{DPAD_LEFTRIGHT} guarda  {A_BUTTON} prendi"));
    else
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
    ConsegnaSpecie(sP->specie[sP->cursore], LivelloSfidanteOggi(), sP->cromatico[sP->cursore]);
}

// Anche le leggende arrivano cosi' (leggende.c): stessa squadra piena, stessa
// scelta di chi lasciare andare.
void ConsegnaSpecie(u32 specie, u32 livello, bool32 cromatico)
{
    struct Pokemon nuovo;
    u32 i, max = MAX_PER_STAT_IVS;

    CreateMon(&nuovo, specie, livello, Random32(), OTID_STRUCT_PLAYER_ID);
    // E LE MOSSE. CreateMon non le da': le mettono le funzioni che la
    // avvolgono, e questa e' quella nuda. Senza, il premio arrivava senza
    // nemmeno una mossa e in campo attaccava a testate.
    //
    // E' la seconda cosa che CreateMon non fa e sembra facesse: l'altra sono
    // le statistiche, che restano a zero. Vedi CalculateMonStats qui sotto.
    GiveMonInitialMoveset(&nuovo);
    if (MODO_COLLAUDO)
        DebugPrintf("PREMIO: creato specie %d liv %d PSmax %d", specie,
                    livello, GetMonData(&nuovo, MON_DATA_MAX_HP));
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
            // la voce non regala niente: dice dove andare
            if (sP->modo == PREMIO_MODO_LEGGENDA)
                ScegliVoce(sP->specie[sP->cursore]);
            else
                Consegna();
            gSpecialVar_Result = PREMIO_POKEMON;
            DestroyTask(taskId);
            Esci();
            return;
        }
        else if (JOY_NEW(B_BUTTON) && sP->modo != PREMIO_MODO_OSPITI
                                   && sP->modo != PREMIO_MODO_LEGGENDA)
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
    CaricaSfondo(SFONDO_PREMI);

    memset(sP, 0, sizeof(*sP));
    sP->grande = NESSUNO;
    sP->riquadro = SPRITE_NONE;
    sP->ball = SPRITE_NONE;
    sP->oggetto = SPRITE_NONE;
    for (i = 0; i < SCELTE; i++)
        sP->icone[i] = SPRITE_NONE;
    sP->ritratto = NESSUNO;
    for (i = 0; i < 3; i++)
        sP->iconeCarte[i] = SPRITE_NONE;
    sP->modo = VarGet(VAR_PREMIO);
    VarSet(VAR_PREMIO, PREMIO_MODO_NORMALE);
    Sorteggia();

    // la spedizione e la voce non hanno strada da scegliere: e' un Pokemon
    if (sP->modo == PREMIO_MODO_OSPITI || sP->modo == PREMIO_MODO_LEGGENDA)
    {
        sP->fase = FASE_POKEMON;
        DisegnaPokemon();
    }
    else
    {
        DisegnaStrada();
    }

    CreateTask(Task_Premio, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(DISPSTAT_VBLANK);
    SetVBlankCallback(VBlank_Premio);
    SetMainCallback2(CB2_Premio);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP
                                | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON);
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

// LO STAFF SI PRESENTA. Non una lista di parole: una persona alla volta, col
// suo ritratto in grande, il nome, cosa sa fare. Destra e sinistra per
// vedere gli altri.
static void DisegnaPassivo(void)
{
    u8 riga[48];
    u32 chi;

    Pulisci();
    SoloModale(FALSE);
    if (sP->quantiOfferti == 0)
    {
        RigaCentrata(FIN_TITOLO, 28 * 8, 1, COMPOUND_STRING("Nessuno bussa."));
        ChiudiDisegno(FALSE);
        return;
    }
    chi = sP->offerti[sP->cursore];
    // tavolozza 9: le 0..5 sono delle icone, e uno sprite grande li' sopra
    // ruba i colori a tutto il resto
    // LA TARGA dev'essere quella con cui il gioco CARICA la tavolozza
    // (GetTrainerPicTag). Con una nostra, lo sprite cercava una tavolozza mai
    // caricata e prendeva i colori di un altro; e sfogliando, quella vera non
    // si liberava mai, quindi a ogni candidato i colori peggioravano.
    sP->ritratto = CreateTrainerPicSprite(RitrattoStaff(chi), TRUE, 120, 60, 9,
                                          GetTrainerPicTag(RitrattoStaff(chi), TRUE));
    if (VALIDO(sP->ritratto))
        gSprites[sP->ritratto].oam.priority = 0;

    // CHIARO: chi e', cosa fa in numeri, per quanto vale, e i tasti.
    // Prima c'erano solo nome e una frase vaga, e nessun tasto.
    StringCopy(riga, NomePassivo(chi));
    StringAppend(riga, COMPOUND_STRING("   "));
    ConvertIntToDecimalStringN(gStringVar2, sP->cursore + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringAppend(riga, gStringVar2);
    StringAppend(riga, COMPOUND_STRING("/"));
    ConvertIntToDecimalStringN(gStringVar2, sP->quantiOfferti, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringAppend(riga, gStringVar2);
    RigaCentrata(FIN_TITOLO, 28 * 8, 1, riga);
    RigaCentrata(FIN_NOME, 28 * 8, 1, DescrizionePassivo(chi));
    RigaCentrata(FIN_AIUTO, 28 * 8, 1,
                 COMPOUND_STRING("Per questa corsa. {DPAD_LEFTRIGHT} altri {A_BUTTON} assumi"));
    ChiudiDisegno(FALSE);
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
    CaricaSfondo(SFONDO_PREMI);
    memset(sP, 0, sizeof(*sP));
    sP->grande = NESSUNO;
    sP->riquadro = SPRITE_NONE;
    sP->ball = SPRITE_NONE;
    sP->oggetto = SPRITE_NONE;
    sP->ritratto = NESSUNO;
    sP->iconeCarte[0] = sP->iconeCarte[1] = sP->iconeCarte[2] = SPRITE_NONE;
    RaccogliPassivi();
    DisegnaPassivo();

    CreateTask(Task_Passivo, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(DISPSTAT_VBLANK);
    SetVBlankCallback(VBlank_Premio);
    SetMainCallback2(CB2_Premio);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP
                                | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON);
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

// ============================================================ LA BACHECA ====
//
// Ogni mattina, prima di aprire, la bacheca della palestra: tre carte, e
// una la scegli. E' qui che FAMA e RISPETTO diventano scelte:
//
//  · la FAMA si spende. Chiudere per allenarsi, uscire in spedizione,
//    seguire una voce: costano, perche' la palestra chiusa non incassa.
//    E la fama sale soprattutto PERDENDO — il morso del gioco.
//  · il RISPETTO apre. La voce di un leggendario arriva solo a chi se lo
//    merita; e piu' rispetto hai, piu' forti sono i premi (vedi Tetto).
//  · l'ASSO in fila esce piu' spesso se sei famoso: fuori scala, ma il
//    premio dopo e' raro.

#define RISPETTO_PER_VOCE 60

struct Carta { const u8 *nome; const u8 *cosa; u16 icona; u8 costo; };
static const struct Carta sCarte[QUANTE_CARTE] = {
    [CARTA_PIENA]       = { COMPOUND_STRING("GIORNATA PIENA"),
                            COMPOUND_STRING("Cinque in fila, premi normali."), ITEM_POKE_BALL, 0 },
    [CARTA_ASSO]        = { COMPOUND_STRING("L'ASSO IN FILA"),
                            COMPOUND_STRING("Uno fuori scala. Premio raro."), ITEM_ULTRA_BALL, 0 },
    [CARTA_ALLENAMENTO] = { COMPOUND_STRING("PORTE CHIUSE"),
                            COMPOUND_STRING("Ci si allena: tutti +3 livelli."), ITEM_PROTEIN, 10 },
    [CARTA_SPEDIZIONE]  = { COMPOUND_STRING("SPEDIZIONE"),
                            COMPOUND_STRING("Fuori in Hoenn: un altro tipo."), ITEM_TOWN_MAP, 20 },
    [CARTA_VOCE]        = { COMPOUND_STRING("LA VOCE"),
                            COMPOUND_STRING("Spedizione per un leggendario."), ITEM_MYSTIC_TICKET, 30 },
};

#define RIGA_CARTA(i)  (20 + (i) * 26)
#define RIGA_COSA      96
#define RIGA_TASTI     110   // dentro il riquadro: a 116 il bordo la tagliava

static void RaccogliCarte(void)
{
    u8 possibili[4];
    u32 n = 0, fama = VarGet(VAR_FAMA), asso;

    asso = 20 + fama * 50 / FAMA_PER_ASSO;
    if (asso > 80)
        asso = 80;
    // LA VOCE. Prima una per corsa; adesso le leggende sono tante e il
    // registro le tiene da una corsa all'altra, quindi puo' tornare. Ma non
    // ogni mattina: un quarto delle volte, di piu' se sei molto rispettato.
    if (VarGet(VAR_RISPETTO) >= RISPETTO_PER_VOCE)
    {
        u32 voce = 25 + (VarGet(VAR_RISPETTO) - RISPETTO_PER_VOCE) / 2;

        if (voce > 60)
            voce = 60;
        if ((Random() % 100) < voce)
            possibili[n++] = CARTA_VOCE;
    }
    if ((Random() % 100) < asso)
        possibili[n++] = CARTA_ASSO;
    possibili[n++] = CARTA_ALLENAMENTO;
    possibili[n++] = CARTA_SPEDIZIONE;

    sP->carte[0] = CARTA_PIENA;
    sP->quanteCarte = 1;
    if (n > 0 && possibili[0] == CARTA_VOCE)
    {
        sP->carte[sP->quanteCarte++] = CARTA_VOCE;
        possibili[0] = possibili[--n];
    }
    while (sP->quanteCarte < 3 && n > 0)
    {
        u32 k = Random() % n;

        sP->carte[sP->quanteCarte++] = possibili[k];
        possibili[k] = possibili[--n];
    }
}

static void DisegnaBacheca(void)
{
    u8 riga[48];
    u32 i, fama = VarGet(VAR_FAMA);

    Pulisci();
    SoloModale(TRUE);

    Riga(FIN_MODALE, 8, RIGA_TIT, COMPOUND_STRING("BACHECA"));
    StringCopy(riga, COMPOUND_STRING("Fama "));
    ConvertIntToDecimalStringN(gStringVar2, fama, STR_CONV_MODE_LEFT_ALIGN, 4);
    StringAppend(riga, gStringVar2);
    StringAppend(riga, COMPOUND_STRING("  Rispetto "));
    ConvertIntToDecimalStringN(gStringVar2, VarGet(VAR_RISPETTO), STR_CONV_MODE_LEFT_ALIGN, 4);
    StringAppend(riga, gStringVar2);
    Riga(FIN_MODALE, MOD_L * 8 - 8 - GetStringWidth(FONT_NORMAL, riga, 0), RIGA_TIT, riga);

    for (i = 0; i < sP->quanteCarte; i++)
    {
        const struct Carta *c = &sCarte[sP->carte[i]];

        sP->iconeCarte[i] = AddItemIconSprite(TAG_BALL + 10 + i, TAG_BALL + 10 + i, c->icona);
        if (VALIDO(sP->iconeCarte[i]))
        {
            gSprites[sP->iconeCarte[i]].x = ICONA_X;
            gSprites[sP->iconeCarte[i]].y = MOD_Y * 8 + RIGA_CARTA(i) + 8;
            gSprites[sP->iconeCarte[i]].x2 = gSprites[sP->iconeCarte[i]].y2 = 0;
            gSprites[sP->iconeCarte[i]].oam.priority = 0;
        }
        Riga(FIN_MODALE, X_FRECCIA, RIGA_CARTA(i),
             i == sP->cursore ? COMPOUND_STRING("{RIGHT_ARROW}") : COMPOUND_STRING(" "));
        Riga(FIN_MODALE, X_NOME, RIGA_CARTA(i), c->nome);
        // il costo SOTTO il nome, piccolo: a destra si accavallava coi nomi
        // lunghi ("GIORNATA PIENAgratis")
        if (c->costo == 0)
        {
            StringCopy(riga, COMPOUND_STRING("gratis"));
        }
        else
        {
            StringCopy(riga, COMPOUND_STRING("costa "));
            ConvertIntToDecimalStringN(gStringVar2, c->costo, STR_CONV_MODE_LEFT_ALIGN, 3);
            StringAppend(riga, gStringVar2);
            StringAppend(riga, COMPOUND_STRING(" fama"));
        }
        AddTextPrinterParameterized3(FIN_MODALE, FONT_SMALL, X_NOME, RIGA_CARTA(i) + 13,
                                     sSuBianco, TEXT_SKIP_DRAW, riga);
    }
    {
        const struct Carta *c = &sCarte[sP->carte[sP->cursore]];

        if (c->costo > fama)
            RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_COSA,
                         COMPOUND_STRING("Non hai abbastanza fama."));
        else
            RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_COSA, c->cosa);
    }
    RigaCentrata(FIN_MODALE, MOD_L * 8, RIGA_TASTI,
                 COMPOUND_STRING("{DPAD_UPDOWN} scegli    {A_BUTTON} conferma"));
    ChiudiDisegno(TRUE);
}

static void Task_Bacheca(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_LEFT))
    {
        sP->cursore = (sP->cursore + sP->quanteCarte - 1) % sP->quanteCarte;
        PlaySE(SE_SELECT); DisegnaBacheca();
    }
    else if (JOY_NEW(DPAD_DOWN) || JOY_NEW(DPAD_RIGHT))
    {
        sP->cursore = (sP->cursore + 1) % sP->quanteCarte;
        PlaySE(SE_SELECT); DisegnaBacheca();
    }
    else if (JOY_NEW(A_BUTTON))
    {
        u32 carta = sP->carte[sP->cursore];
        u32 fama = VarGet(VAR_FAMA);

        if (sCarte[carta].costo > fama)
        {
            PlaySE(SE_FAILURE);
            return;
        }
        PlaySE(SE_SELECT);
        VarSet(VAR_FAMA, fama - sCarte[carta].costo);
        FlagSet(FLAG_BACHECA_FATTA);
        if (carta == CARTA_VOCE)
            FlagSet(FLAG_VOCE_SENTITA);
        gSpecialVar_Result = carta;
        DestroyTask(taskId);
        Esci();
    }
}

void CB2_SchermataBacheca(void)
{
    u32 i;

    PreparaSchermo();
    CaricaSfondo(SFONDO_BACHECA);
    memset(sP, 0, sizeof(*sP));
    sP->grande = NESSUNO;
    sP->riquadro = SPRITE_NONE;
    sP->ball = SPRITE_NONE;
    sP->oggetto = SPRITE_NONE;
    sP->ritratto = NESSUNO;
    for (i = 0; i < SCELTE; i++)
        sP->icone[i] = SPRITE_NONE;
    for (i = 0; i < 3; i++)
        sP->iconeCarte[i] = SPRITE_NONE;
    RaccogliCarte();
    DisegnaBacheca();

    CreateTask(Task_Bacheca, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(DISPSTAT_VBLANK);
    SetVBlankCallback(VBlank_Premio);
    SetMainCallback2(CB2_Premio);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP
                                | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON);
}

void ApriBacheca(void)
{
    SetMainCallback2(CB2_SchermataBacheca);
}

// --- quello che le carte fanno ------------------------------------------------
static const u16 sFila[] = {
    VAR_SFIDA_0, VAR_SFIDA_1, VAR_SFIDA_2, VAR_SFIDA_3, VAR_SFIDA_4,
};

// L'asso prende il posto di uno sfidante qualunque (mai di un Elite o di un
// capopalestra, e mai del primo: si comincia con calma).
void MettiAsso(void)
{
    u8 liberi[ARRAY_COUNT(sFila)];
    u32 k, n = 0;

    for (k = 1; k < ARRAY_COUNT(sFila); k++)
        if (VarGet(sFila[k]) < QUANTI_SFIDANTI)
            liberi[n++] = k;
    if (n != 0)
        VarSet(sFila[liberi[Random() % n]], QUANTI_SFIDANTI);
}

// Porte chiuse: tutta la squadra sale di tre livelli.
void AllenaSquadra(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u32 specie = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
        u32 liv, exp;

        if (specie == SPECIES_NONE || specie == SPECIES_EGG)
            continue;
        liv = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL) + 3;
        if (liv > MAX_LEVEL)
            liv = MAX_LEVEL;
        exp = gExperienceTables[gSpeciesInfo[specie].growthRate][liv];
        SetMonData(&gPlayerParty[i], MON_DATA_EXP, &exp);
        SetMonData(&gPlayerParty[i], MON_DATA_LEVEL, &liv);
        CalculateMonStats(&gPlayerParty[i]);
    }
    HealPlayerParty();
}

// Dopo una vittoria: se era l'asso, il premio e' quello raro.
void ModoPremioDopoLotta(void)
{
    if (TRAINER_BATTLE_PARAM.opponentA == SFIDANTE_PRIMO + QUANTI_SFIDANTI)
        VarSet(VAR_PREMIO, PREMIO_MODO_RARO);
}
