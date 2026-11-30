// LA CREAZIONE DEL CAPOPALESTRA
//
// Le cinque scelte con cui comincia la partita, su una schermata sua invece
// che dentro la palestra: chi sei, come ti chiami, di che tipo, con quale
// squadra. Le cose importanti si guardano, non si leggono in
// una lista — quindi qui si vedono gli sprite veri degli allenatori e dei
// Pokemon.

#include "global.h"
#include "field_player_avatar.h"
#include "sfondo.h"
#include "battle_main.h"
#include "bg.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainers.h"
#include "config/palestra.h"
#include "creazione.h"
#include "elite.h"
#include "palestre.h"
#include "decompress.h"
#include "malloc.h"
#include "event_data.h"
#include "field_effect.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "naming_screen.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "script_pokemon_util.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "constants/pokemon.h"
#include "trainer.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "fotografo.h"
#include "m4a.h"
#include "title_screen.h"
#include "data.h"
#include "nomi_elite.h"
#include "constants/opponents.h"

enum {
    PASSO_PROLOGO,
    PASSO_SALUTO,
    PASSO_AVATAR,
    PASSO_NOME,
    PASSO_TIPO,
    PASSO_SQUADRA,
    PASSO_FINE,
};

// DUE, non quattro. Red e Leaf mandano il gioco in crash uscendo dalla
// schermata del nome (provato al banco: con l'aspetto 3 si schianta sempre,
// con l'aspetto 1 arriva in palestra). Il guasto non e' il ritratto — l'ho
// gia' messo in sicurezza — quindi sta piu' a fondo nei corpi di Kanto.
// Meglio due che funzionano che quattro di cui due rompono la partita.
#define N_CORPI      10
#define N_TIPI       18
#define N_TIPI_APERTI 6
// DUE. Si combatte sempre in doppio, quindi la coppia di partenza e' la
// scelta vera: non "quale e' piu' forte" ma "quali due stanno insieme".
// Il resto della squadra si compone vincendo.
#define SQUADRA_MAX  2
#define MAX_CANDIDATI 160
#define COLONNE       5
#define RIGHE         3
#define PER_PAGINA   (COLONNE * RIGHE)

// CreatePicSprite non restituisce SPRITE_NONE quando fallisce: restituisce
// 0xFFFF. Salvarlo in un u8 lo tronca a 0xFF, e leggere gSprites[255] esce
// dall'array: da li' venivano gli sprite neri e i caratteri sparsi a schermo.
#define NESSUNO      0xFFFF
#define VALIDO(id)   ((id) < MAX_SPRITES)

#define FIN_TITOLO   0
#define FIN_NOME     1
#define FIN_AIUTO    2

struct Creazione
{
    u8 passo;
    u8 avatar;
    u8 tipo;
    u8 presi;
    u16 squadra[SQUADRA_MAX];
    u16 candidati[MAX_CANDIDATI];
    u16 quanti;
    u16 cursore;
    u16 prima;              // primo elemento della pagina
    u16 grande;             // sprite grande in mostra (u16! vedi NESSUNO)
    u8 icone[PER_PAGINA];
    u8 bolli[PER_PAGINA];   // il segno sui gia' presi
    u8 riferimenti[4];      // i Pokemon di riferimento del tipo
    u8 riquadro;            // il cursore sulla griglia
    u8 pagina;              // a che punto del discorso siamo
    u8 evoluto[(NUM_SPECIES + 7) / 8];   // chi e' gia' un'evoluzione
    bool8 avviata;          // distingue l'avvio dal ritorno dal nome
    u16 tempo;              // il prologo: fotogrammi dall'inizio
    u16 asso;               // il prologo: lo sprite del Pokemon dell'Elite
};

// La struttura NON sta nell'heap: la schermata del nome puo' rimescolarlo, e
// al ritorno il puntatore sarebbe spazzatura. In EWRAM sopravvive a tutto.
static EWRAM_DATA struct Creazione sDati = {0};
static struct Creazione *const sC = &sDati;

// I CORPI. I primi due sono i protagonisti di Smeraldo, con la divisa del
// tipo; gli altri sono allenatori del gioco e personaggi del pacco Helyut, coi
// loro vestiti. VAR_ASPETTO li conta da 1: Brendan 1, May 2, (3 e 4 erano Red e
// Leaf, che si schiantavano), poi dal 5. La tabella degli sprite in campo sta
// in field_player_avatar.c (sCorpiCapopalestra), stesso ordine.
static const u8 sNomiCorpi[N_CORPI][14] = {
    _("BRENDAN"), _("MAY"), _("KARATEKA"), _("PSICHICO"), _("BELLEZZA"),
    _("STREGA"), _("CHITARRISTA"), _("ESPLORATORE"), _("CAMPEGGIANTE"), _("SCOLARA"),
};
static const u8 sPicCorpi[N_CORPI] = {
    TRAINER_PIC_BRENDAN, TRAINER_PIC_MAY, TRAINER_PIC_BLACK_BELT, TRAINER_PIC_PSYCHIC_M,
    TRAINER_PIC_BEAUTY, TRAINER_PIC_HEX_MANIAC, TRAINER_PIC_GUITARIST,
    TRAINER_PIC_RUIN_MANIAC, TRAINER_PIC_PICNICKER, TRAINER_PIC_LASS,
};
static const u8 sAspettoCorpi[N_CORPI] = { 1, 2, 5, 6, 7, 8, 9, 10, 11, 12 };

static u32 CorpoDaAspetto(u32 aspetto)
{
    u32 i;

    for (i = 0; i < N_CORPI; i++)
        if (sAspettoCorpi[i] == aspetto)
            return i;
    return 0;
}
// I sei aperti stanno per primi. Gli altri si vedono ma non si scelgono:
// e' la promessa della partita successiva, non un elenco morto.
static const u8 sTipiScelti[N_TIPI] = {
    TYPE_FIRE, TYPE_WATER, TYPE_ELECTRIC, TYPE_GHOST, TYPE_STEEL, TYPE_FAIRY,
    TYPE_GRASS, TYPE_PSYCHIC, TYPE_DARK, TYPE_DRAGON, TYPE_FIGHTING, TYPE_FLYING,
    TYPE_GROUND, TYPE_ROCK, TYPE_BUG, TYPE_POISON, TYPE_ICE, TYPE_NORMAL,
};

// Il tipo vero (TYPE_*) di una palestra, dall'indice di VAR_TIPO (1..18).
// Una tabella sola: premi, palestre e creazione la leggono tutti da qui.
u32 TipoVeroDi(u32 tipoPalestra)
{
    if (tipoPalestra < 1 || tipoPalestra > N_TIPI)
        tipoPalestra = 1;
    return sTipiScelti[tipoPalestra - 1];
}

static bool32 TipoAperto(u32 i)
{
    // Una flag per tipo, non una sola per tutti: l'apre l'Elite di QUEL tipo.
    return TipoSbloccato(i);
}
// Quattro facce note per OGNI tipo, anche per quelli ancora chiusi: vedere
// cosa ti aspetta e' meta' del motivo per rigiocare.
static const u16 sRiferimenti[N_TIPI][4] = {
    {SPECIES_CHARIZARD, SPECIES_ARCANINE, SPECIES_TORCHIC,  SPECIES_CHANDELURE},
    {SPECIES_BLASTOISE, SPECIES_GYARADOS, SPECIES_MUDKIP,   SPECIES_MILOTIC},
    {SPECIES_PIKACHU,   SPECIES_JOLTEON,  SPECIES_MANECTRIC,SPECIES_MAGNEZONE},
    {SPECIES_GENGAR,    SPECIES_BANETTE,  SPECIES_DUSKNOIR, SPECIES_MIMIKYU},
    {SPECIES_STEELIX,   SPECIES_SKARMORY, SPECIES_METAGROSS,SPECIES_AGGRON},
    {SPECIES_GARDEVOIR, SPECIES_CLEFABLE, SPECIES_TOGEKISS, SPECIES_SYLVEON},
    {SPECIES_SCEPTILE,  SPECIES_ROSERADE, SPECIES_VENUSAUR, SPECIES_BRELOOM},
    {SPECIES_ALAKAZAM,  SPECIES_ESPEON,   SPECIES_MEDICHAM, SPECIES_REUNICLUS},
    {SPECIES_UMBREON,   SPECIES_ABSOL,    SPECIES_HOUNDOOM, SPECIES_HYDREIGON},
    {SPECIES_SALAMENCE, SPECIES_DRAGONITE,SPECIES_GARCHOMP, SPECIES_ALTARIA},
    {SPECIES_MACHAMP,   SPECIES_LUCARIO,  SPECIES_HARIYAMA, SPECIES_HITMONLEE},
    {SPECIES_PIDGEOT,   SPECIES_SWELLOW,  SPECIES_STARAPTOR,SPECIES_NOIVERN},
    {SPECIES_FLYGON,    SPECIES_DONPHAN,  SPECIES_EXCADRILL,SPECIES_SWAMPERT},
    {SPECIES_GOLEM,     SPECIES_TYRANITAR,SPECIES_LUNATONE, SPECIES_RHYPERIOR},
    {SPECIES_SCIZOR,    SPECIES_HERACROSS,SPECIES_VOLCARONA,SPECIES_BEAUTIFLY},
    {SPECIES_CROBAT,    SPECIES_MUK,      SPECIES_NIDOKING, SPECIES_TOXICROAK},
    {SPECIES_GLALIE,    SPECIES_WALREIN,  SPECIES_WEAVILE,  SPECIES_FROSLASS},
    {SPECIES_SLAKING,   SPECIES_SNORLAX,  SPECIES_BLISSEY,  SPECIES_ZANGOOSE},
};

// I quattro Pokemon noti di un tipo (indice 0..17): il rivale ci fa la squadra.
u32 RiferimentoDelTipo(u32 tipo, u32 i)
{
    if (tipo >= N_TIPI)
        tipo = 0;
    return sRiferimenti[tipo][i % 4];
}


// I nomi dei tipi che ha il gioco sono in inglese. Questi sono i nostri.
static const u8 sNomiTipi[N_TIPI][12] = {
    _("FUOCO"), _("ACQUA"), _("ELETTRO"), _("SPETTRO"), _("ACCIAIO"), _("FOLLETTO"),
    _("ERBA"), _("PSICO"), _("BUIO"), _("DRAGO"), _("LOTTA"), _("VOLANTE"),
    _("TERRA"), _("ROCCIA"), _("COLEOTTERO"), _("VELENO"), _("GHIACCIO"), _("NORMALE"),
};
static const struct BgTemplate sBg[] = {
    { .bg = 0, .charBaseIndex = 0, .mapBaseIndex = 31, .priority = 0 },
    SFONDO_BG_TEMPLATE,
};


#define TAG_SEGNAPOSTO 5001
#define TAG_PRESO      5003
static const u32 sPreso_Gfx[] = INCGFX_U32("graphics/capopalestra/preso.png", ".4bpp");
static const u16 sPreso_Pal[] = INCGFX_U16("graphics/capopalestra/preso.png", ".gbapal");
static const struct SpriteSheet sFogliaPreso = { sPreso_Gfx, 8 * 8 / 2, TAG_PRESO };
static const struct SpritePalette sPalettePreso = { sPreso_Pal, TAG_PRESO };
static const struct OamData sOamPreso = {
    .shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 0,
};
static const struct SpriteTemplate sModelloPreso = {
    .tileTag = TAG_PRESO, .paletteTag = TAG_PRESO, .oam = &sOamPreso,
    .anims = gDummySpriteAnimTable, .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
};

// LE TARGHETTE DEGLI SPRITE GRANDI — qui stava il bug delle sagome nere.
//
// A CreateTrainerPicSprite/CreateMonPicSprite si passa una targhetta, ma
// l'engine NON carica la tavolozza sotto quella: la carica sotto la sua
// (GetTrainerPicTag per gli allenatori, il numero di specie per i Pokemon) e
// poi cerca la NOSTRA nel modello. Non trovandola, IndexOfSpritePaletteTag
// restituisce 0xFF, che in OAM sono quattro bit: palette 15, mai caricata.
// Da li' venivano gli allenatori neri e i Pokemon invisibili.
//
// Quindi si passano le targhette che usa lui, e tornano a combaciare.
#define TARGA_ALLENATORE(pic)  GetTrainerPicTag((pic), TRUE)
#define TARGA_MON(specie)      (specie)
static const u32 sSegnaposto_Gfx[] = INCGFX_U32("graphics/capopalestra/segnaposto.png", ".4bpp");
static const u16 sSegnaposto_Pal[] = INCGFX_U16("graphics/capopalestra/segnaposto.png", ".gbapal");
static const struct SpriteSheet sFogliaSegnaposto = { sSegnaposto_Gfx, 16 * 16 / 2, TAG_SEGNAPOSTO };
static const struct SpritePalette sPaletteSegnaposto = { sSegnaposto_Pal, TAG_SEGNAPOSTO };
static const struct OamData sOamSegnaposto = {
    .shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 0,
};
static void PulsaRiquadro(struct Sprite *sprite);
static const struct SpriteTemplate sModelloSegnaposto = {
    .tileTag = TAG_SEGNAPOSTO, .paletteTag = TAG_SEGNAPOSTO, .oam = &sOamSegnaposto,
    .anims = gDummySpriteAnimTable, .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable, .callback = PulsaRiquadro,
};

static const struct WindowTemplate sFinestre[] = {
    [FIN_TITOLO] = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 1,
                     .width = 28, .height = 2, .paletteNum = 15, .baseBlock = 1 },
    [FIN_NOME]   = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 14,
                     .width = 28, .height = 2, .paletteNum = 15, .baseBlock = 57 },
    [FIN_AIUTO]  = { .bg = 0, .tilemapLeft = 1, .tilemapTop = 18,
                     .width = 28, .height = 2, .paletteNum = 15, .baseBlock = 113 },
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

// IL CURSORE: un riquadro dorato che CIRCONDA l'icona puntata.
//
// La freccia sopra non funzionava: piccola, sopra un'icona che gia' si muove,
// e in una griglia fitta l'occhio non la trovava. Un riquadro attorno si vede
// senza cercarlo, ed e' quello che fa il gioco stesso nelle sue liste.
#define TAG_RIQUADRO 5000
static const u32 sRiquadro_Gfx[] = INCGFX_U32("graphics/capopalestra/riquadro.png", ".4bpp");
static const u16 sRiquadro_Pal[] = INCGFX_U16("graphics/capopalestra/riquadro.png", ".gbapal");
static const struct SpriteSheet sFogliaRiquadro = { sRiquadro_Gfx, 32 * 32 / 2, TAG_RIQUADRO };
static const struct SpritePalette sPaletteRiquadro = { sRiquadro_Pal, TAG_RIQUADRO };
static const struct OamData sOamRiquadro = {
    .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1,
};
static void PulsaRiquadro(struct Sprite *sprite);
static const struct SpriteTemplate sModelloRiquadro = {
    .tileTag = TAG_RIQUADRO, .paletteTag = TAG_RIQUADRO, .oam = &sOamRiquadro,
    .anims = gDummySpriteAnimTable, .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable, .callback = PulsaRiquadro,
};

// e pulsa piano, cosi' si nota anche stando fermi
static void PulsaRiquadro(struct Sprite *sprite)
{
    if (++sprite->data[0] > 28)
    {
        sprite->data[0] = 0;
        sprite->invisible ^= 1;
    }
}

static void CB2_Creazione(void);
static void VBlank_Creazione(void);
static void Task_Creazione(u8 taskId);
static void MostraPasso(void);
static void PuliscoSprite(void);

// ---------------------------------------------------------------- utilita' --
static void Scrivi(u8 fin, const u8 *testo, bool8 centrato)
{
    u32 x = centrato ? GetStringCenterAlignXOffset(FONT_NORMAL, testo, 28 * 8) : 0;

    FillWindowPixelBuffer(fin, PIXEL_FILL(PANNELLO));
    AddTextPrinterParameterized3(fin, FONT_NORMAL, x, 1, sSuScuro, TEXT_SKIP_DRAW, testo);
    CopyWindowToVram(fin, COPYWIN_GFX);
}

static void PuliscoSprite(void)
{
    u32 i;

    if (VALIDO(sC->grande))
        FreeAndDestroyTrainerPicSprite(sC->grande);
    sC->grande = NESSUNO;
    if (sC->riquadro != SPRITE_NONE)
    {
        DestroySprite(&gSprites[sC->riquadro]);
        sC->riquadro = SPRITE_NONE;
    }
    for (i = 0; i < PER_PAGINA; i++)
    {
        if (VALIDO(sC->icone[i]))
            FreeAndDestroyMonIconSprite(&gSprites[sC->icone[i]]);
        sC->icone[i] = SPRITE_NONE;
        if (VALIDO(sC->bolli[i]))
            DestroySprite(&gSprites[sC->bolli[i]]);
        sC->bolli[i] = SPRITE_NONE;
    }
    for (i = 0; i < 4; i++)
    {
        if (VALIDO(sC->riferimenti[i]))
            FreeAndDestroyMonIconSprite(&gSprites[sC->riferimenti[i]]);
        sC->riferimenti[i] = SPRITE_NONE;
    }
}

// Chi e' gia' l'evoluzione di qualcun altro. Si costruisce una volta sola
// scorrendo tutte le tabelle di evoluzione: farlo per ogni specie sarebbe un
// milione di confronti.
static void SegnaLeEvoluzioni(void)
{
    u32 specie, i;

    memset(sC->evoluto, 0, sizeof(sC->evoluto));
    for (specie = 1; specie < NUM_SPECIES; specie++)
    {
        const struct Evolution *evo;

        // GetSpeciesEvolutions passa da SanitizeSpeciesId, che su una specie
        // compilata fuori dal gioco fa scattare l'assert e la schermata blu.
        if (!IsSpeciesEnabled(specie))
            continue;
        evo = GetSpeciesEvolutions(specie);
        if (evo == NULL)
            continue;
        for (i = 0; evo[i].method != EVOLUTIONS_END; i++)
        {
            u32 t = evo[i].targetSpecies;

            if (t > 0 && t < NUM_SPECIES)
                sC->evoluto[t / 8] |= 1 << (t % 8);
        }
    }
}

static bool32 EUnaFormaBase(u32 specie)
{
    return !(sC->evoluto[specie / 8] & (1 << (specie % 8)));
}

// Solo forme base, niente leggendari, niente forme regionali o mega: sono i
// Pokemon con cui un capopalestra comincia davvero, e cresceranno con te.
static bool32 VaBene(u32 specie)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[specie];

    if (!IsSpeciesEnabled(specie))   // specie compilate fuori dal gioco
        return FALSE;
    if (info->baseHP == 0)
        return FALSE;
    if (info->isRestrictedLegendary || info->isSubLegendary || info->isMythical
     || info->isUltraBeast || info->isParadox || info->isTotem)
        return FALSE;
    if (info->isMegaEvolution || info->isPrimalReversion || info->isUltraBurst
     || info->isGigantamax || info->isTeraForm)
        return FALSE;
    if (info->isAlolanForm || info->isGalarianForm || info->isHisuianForm
     || info->isPaldeanForm)
        return FALSE;
    return EUnaFormaBase(specie);
}

static void RaccogliCandidati(void)
{
    u32 specie, t = sTipiScelti[sC->tipo];

    SegnaLeEvoluzioni();
    sC->quanti = 0;
    for (specie = 1; specie < NUM_SPECIES && sC->quanti < MAX_CANDIDATI; specie++)
    {
        if (!VaBene(specie))
            continue;
        if (GetSpeciesType(specie, 0) != t && GetSpeciesType(specie, 1) != t)
            continue;
        sC->candidati[sC->quanti++] = specie;
    }
}

// -------------------------------------------------------------- i disegni --
// IL FUNZIONARIO DELLA LEGA — la prima faccia che vedi.
// Prima di scegliere qualsiasi cosa bisogna sapere che mestiere si sta per
// fare: non sei un ragazzo che parte all'avventura, sei quello che sta
// dall'altra parte della porta.
#define PAGINE_SALUTO 5
static const u8 sSaluto[PAGINE_SALUTO][2][40] = {
    {_("Lega Pokemon di Hoenn."), _("Ufficio autorizzazioni.")},
    {_("La sua domanda e' stata accolta."), _("Le assegniamo una palestra.")},
    {_("Non partira' per nessun viaggio."), _("Sara' la gente a venire da lei.")},
    {_("Ogni mattina qualcuno bussera'."), _("Lei decide chi merita la medaglia.")},
    {_("Prima pero' dobbiamo registrarla."), _("Cominciamo.")},
};

// IL PROLOGO — prima del funzionario, la posta in gioco.
//
// Una regione, otto palestre, e dodici Elite che un giorno busseranno alla
// tua porta: ognuno entra in scena col suo asso, quello che megaevolve. Poi
// il titolo. Tutto a tempo; A salta.
#define CARTELLO      110       // fotogrammi di un cartello di testo
#define PASSAGGIO      58       // fotogrammi di un Elite
#define ENTRA          14
#define ESCE           12

static const u8 sTipoElite[QUANTI_ELITE][12] = {
    _("ERBA"), _("PSICO"), _("BUIO"), _("DRAGO"), _("LOTTA"), _("VOLANTE"),
    _("TERRA"), _("ROCCIA"), _("COLEOTTERO"), _("VELENO"), _("GHIACCIO"), _("NORMALE"),
};
static const u16 sRitrattoElite[QUANTI_ELITE] = {
    TRAINER_PIC_MIRMO, TRAINER_PIC_ODILLA, TRAINER_PIC_JUSTINA, TRAINER_PIC_DRAGO,
    TRAINER_PIC_TITO, TRAINER_PIC_ALDA, TRAINER_PIC_GERO, TRAINER_PIC_PIETRO,
    TRAINER_PIC_NINO, TRAINER_PIC_TOFFI, TRAINER_PIC_GELA, TRAINER_PIC_PEPO,
};
static const u16 sAssoElite[QUANTI_ELITE] = {
    SPECIES_ABOMASNOW_MEGA, SPECIES_GARDEVOIR_MEGA, SPECIES_GRENINJA,   // Justina: niente Mega
    SPECIES_SALAMENCE_MEGA, SPECIES_LUCARIO_MEGA, SPECIES_PIDGEOT_MEGA,
    SPECIES_GARCHOMP_MEGA, SPECIES_TYRANITAR_MEGA, SPECIES_SCIZOR_MEGA,
    SPECIES_GENGAR_MEGA, SPECIES_GLALIE_MEGA, SPECIES_KANGASKHAN_MEGA,
};
static const u8 *const sCartelliPrima[][2] = {
    { COMPOUND_STRING("HOENN."), COMPOUND_STRING("Otto palestre. Una Lega.") },
    { COMPOUND_STRING("Sopra tutti, dodici ELITE."), COMPOUND_STRING("Non hanno mai perso.") },
};
static const u8 *const sCartelliDopo[][2] = {
    { COMPOUND_STRING("Ognuno, un giorno,"), COMPOUND_STRING("bussera' alla tua porta.") },
    { COMPOUND_STRING("Da oggi, la porta e' la tua."), COMPOUND_STRING("{A_BUTTON} comincia") },
};
#define PRIMA_ELITE   (ARRAY_COUNT(sCartelliPrima) * CARTELLO)
#define FINE_ELITE    (PRIMA_ELITE + QUANTI_ELITE * PASSAGGIO)
#define FINE_PROLOGO  (FINE_ELITE + ARRAY_COUNT(sCartelliDopo) * CARTELLO)

// LA TARGA del titolo, la stessa della schermata iniziale (monta_titolo.py):
// 128x32, due sprite da 64x32 affiancati.
#define TAG_TARGA 0x7A11
static const u32 sTarga_Gfx[] = INCGFX_U32("graphics/title_screen/emerald_version.png", ".4bpp", "-mwidth 8 -mheight 4");
static const u16 sTarga_Pal[] = INCGFX_U16("graphics/title_screen/emerald_version.png", ".gbapal");
static const struct SpriteSheet sFogliaTarga = { sTarga_Gfx, 128 * 32 / 2, TAG_TARGA };
static const struct SpritePalette sPaletteTarga = { sTarga_Pal, TAG_TARGA };
static const struct OamData sOamTarga = {
    .shape = SPRITE_SHAPE(64x32), .size = SPRITE_SIZE(64x32), .priority = 0,
};
static const struct SpriteTemplate sModelloTarga = {
    .tileTag = TAG_TARGA, .paletteTag = TAG_TARGA, .oam = &sOamTarga,
    .anims = gDummySpriteAnimTable, .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy,
};
static EWRAM_DATA u8 sTarga[2] = {0};

static void MettiTarga(void)
{
    u32 i;

    LoadSpriteSheet(&sFogliaTarga);
    LoadSpritePalette(&sPaletteTarga);
    for (i = 0; i < 2; i++)
    {
        sTarga[i] = CreateSprite(&sModelloTarga, 88 + i * 64, 76, 0);
        if (sTarga[i] < MAX_SPRITES)
            gSprites[sTarga[i]].oam.tileNum += i * 32;
    }
}

static void TogliTarga(void)
{
    u32 i;

    for (i = 0; i < 2; i++)
        if (sTarga[i] < MAX_SPRITES)
            DestroySprite(&gSprites[sTarga[i]]);
    sTarga[0] = sTarga[1] = SPRITE_NONE;
    FreeSpriteTilesByTag(TAG_TARGA);
    FreeSpritePaletteByTag(TAG_TARGA);
}

static void TogliAsso(void)
{
    if (VALIDO(sC->asso))
        FreeAndDestroyMonPicSprite(sC->asso);
    sC->asso = NESSUNO;
}

static void Cartello(const u8 *sopra, const u8 *sotto)
{
    PuliscoSprite();
    TogliAsso();
    Scrivi(FIN_TITOLO, sopra, TRUE);
    Scrivi(FIN_NOME, sotto, TRUE);
}

// DUE MODI. Come TRAILER (dal titolo, se non tocchi niente) fa tutto: la
// sfilata dei dodici e il titolo, poi torna al titolo. Per una NUOVA PARTITA
// la sfilata l'hai gia' vista: restano i cartelli, poi il funzionario.
static EWRAM_DATA bool8 sTrailer = FALSE;
#define TITOLO_TRAILER  150     // quanto resta il titolo, nel trailer

// Un fotogramma del prologo. Restituisce TRUE quando e' finito.
static bool32 Prologo(void)
{
    u32 t;

    // nuova partita: dai cartelli si salta direttamente al dopo-sfilata
    if (!sTrailer && sC->tempo == PRIMA_ELITE)
        sC->tempo = FINE_ELITE;
    t = sC->tempo++;

    if (t < PRIMA_ELITE)
    {
        if (t % CARTELLO == 0)
            Cartello(sCartelliPrima[t / CARTELLO][0], sCartelliPrima[t / CARTELLO][1]);
        return FALSE;
    }
    if (t < FINE_ELITE)
    {
        u32 e = (t - PRIMA_ELITE) / PASSAGGIO, f = (t - PRIMA_ELITE) % PASSAGGIO;
        s32 dx = 0;

        if (f == 0)
        {
            u16 pic = sRitrattoElite[e];
            u8 riga[40];

            PuliscoSprite();
            TogliAsso();
            // l'etichetta della tavolozza DEVE essere la specie: e' quella con cui
            // CreateMonPicSprite la carica. Con un'altra lo sprite usciva nero.
            sC->asso = CreateMonPicSprite(sAssoElite[e], FALSE, 0, TRUE, 280, 72, 10, sAssoElite[e]);
            sC->grande = CreateTrainerPicSprite(pic, TRUE, -40, 72, 8, TARGA_ALLENATORE(pic));
            StringCopy(riga, COMPOUND_STRING("ELITE "));
            StringAppend(riga, sNomiElite[e]);
            Scrivi(FIN_TITOLO, riga, TRUE);
            StringCopy(riga, sTipoElite[e]);
            StringAppend(riga, COMPOUND_STRING("  -  "));
            if (e != ELITE_BUIO)        // Justina non megaevolve: ha la regia
                StringAppend(riga, COMPOUND_STRING("MEGA "));
            StringAppend(riga, GetSpeciesName(sAssoElite[e]));
            Scrivi(FIN_NOME, riga, TRUE);
            PlaySE(SE_M_RAZOR_WIND);
        }
        // entra da fuori, resta, esce dall'altra parte
        if (f < ENTRA)
            dx = (ENTRA - f) * 10;
        else if (f >= PASSAGGIO - ESCE)
            dx = -(s32)(f - (PASSAGGIO - ESCE)) * 14;
        if (VALIDO(sC->grande))
            gSprites[sC->grande].x = 76 - dx;
        if (VALIDO(sC->asso))
            gSprites[sC->asso].x = 168 + dx;
        return FALSE;
    }
    if (sTrailer && t >= FINE_PROLOGO - CARTELLO + TITOLO_TRAILER)
        return TRUE;
    if (!sTrailer && t >= FINE_PROLOGO - 1)
    {
        sC->tempo = FINE_PROLOGO - 1;   // sul titolo si resta: A comincia
        return FALSE;
    }
    if (t < FINE_PROLOGO)
    {
        u32 k = (t - FINE_ELITE) / CARTELLO;

        if ((t - FINE_ELITE) % CARTELLO == 0)
        {
            Cartello(sCartelliDopo[k][0], sCartelliDopo[k][1]);
            // il titolo arriva con un lampo
            if (k == ARRAY_COUNT(sCartelliDopo) - 1)
            {
                MettiTarga();
                PlaySE(SE_THUNDER);
                BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITE);
            }
        }
        return FALSE;
    }
    return TRUE;
}

static void CB2_DalTrailerAlTitolo(void)
{
    CB2_Creazione();
    if (!gPaletteFade.active)
    {
        // la musica degli Elite si ferma: il titolo riattacca la sua
        m4aMPlayStop(&gMPlayInfo_BGM);
        sTrailer = FALSE;
        SetMainCallback2(CB2_InitTitleScreen);
    }
}

// Dal titolo, dopo un po' che nessuno tocca niente.
void AvviaTrailer(void)
{
    sTrailer = TRUE;
    CB2_CreazioneCapopalestra();
}

static void FinePrologo(void)
{
    if (sTrailer)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_DalTrailerAlTitolo);
        return;
    }
    TogliTarga();
    PuliscoSprite();
    TogliAsso();
    FadeOutBGM(4);
    // lo sfondo dell'ufficio torna per il funzionario
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON);
    sC->passo = PASSO_SALUTO;
    sC->pagina = 0;
    MostraPasso();
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
}

static void DisegnaSaluto(void)
{
    PuliscoSprite();
    sC->grande = CreateTrainerPicSprite(TRAINER_PIC_GENTLEMAN, TRUE, 120, 64, 8,
                                        TARGA_ALLENATORE(TRAINER_PIC_GENTLEMAN));
    Scrivi(FIN_TITOLO, sSaluto[sC->pagina][0], TRUE);
    Scrivi(FIN_NOME, sSaluto[sC->pagina][1], TRUE);
    Scrivi(FIN_AIUTO, COMPOUND_STRING("{A_BUTTON} avanti"), TRUE);
}

static void DisegnaAvatar(void)
{
    PuliscoSprite();
    // Slot 8: le sei palette delle icone occupano 0..5 e la freccia la 6.
    // Caricando lo sprite grande sullo slot 0 si mangiava i colori dei Pokemon.
    sC->grande = CreateTrainerPicSprite(sPicCorpi[sC->avatar], TRUE, 120, 72, 8,
                                        TARGA_ALLENATORE(sPicCorpi[sC->avatar]));
    Scrivi(FIN_TITOLO, COMPOUND_STRING("Chi vedranno entrare?"), TRUE);
    // sotto, a quale sei: con dieci corpi serve sapere quanti ne restano
    {
        u8 riga[16];

        ConvertIntToDecimalStringN(riga, sC->avatar + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringAppend(riga, COMPOUND_STRING(" / "));
        ConvertIntToDecimalStringN(gStringVar1, N_CORPI, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringAppend(riga, gStringVar1);
        Scrivi(FIN_NOME, riga, TRUE);
    }
    Scrivi(FIN_AIUTO, COMPOUND_STRING("{DPAD_LEFTRIGHT} scegli    {A_BUTTON} conferma"), TRUE);
}

static void DisegnaTipo(void)
{
    u8 riga[40];
    u32 i;

    PuliscoSprite();
    Scrivi(FIN_TITOLO, COMPOUND_STRING("Di che tipo e' la tua palestra?"), TRUE);
    StringCopy(riga, sNomiTipi[sC->tipo]);
    // i Pokemon si vedono sempre, aperto o chiuso che sia
    for (i = 0; i < 4; i++)
        sC->riferimenti[i] = CreateMonIconNoPersonality(sRiferimenti[sC->tipo][i],
                                                        SpriteCallbackDummy,
                                                        40 + i * 48, 80, 0);
    if (TipoAperto(sC->tipo))
    {
        Scrivi(FIN_NOME, riga, TRUE);
        Scrivi(FIN_AIUTO, COMPOUND_STRING("{DPAD_LEFTRIGHT} scegli    {A_BUTTON} conferma"), TRUE);
    }
    else
    {
        StringCopy(gStringVar1, riga);
        StringExpandPlaceholders(gStringVar4,
            COMPOUND_STRING("{STR_VAR_1} - chiuso"));
        Scrivi(FIN_NOME, gStringVar4, TRUE);
        Scrivi(FIN_AIUTO,
               COMPOUND_STRING("Si apre finendo una partita."), TRUE);
    }
}

static bool32 GiaPreso(u32 specie)
{
    u32 i;

    for (i = 0; i < sC->presi; i++)
        if (sC->squadra[i] == specie)
            return TRUE;
    return FALSE;
}

static void DisegnaSquadra(void)
{
    u8 riga[40];
    u32 i;

    PuliscoSprite();
    for (i = 0; i < PER_PAGINA && sC->prima + i < sC->quanti; i++)
    {
        bool32 puntato = (sC->prima + i == sC->cursore);

        u32 cx = 22 + (i % COLONNE) * 34;
        // quello puntato sta un poco piu' in alto: si vede da lontano quale
        // hai sotto mano
        u32 cy = 44 + (i / COLONNE) * 34 - (puntato ? 5 : 0);

        sC->icone[i] = CreateMonIconNoPersonality(sC->candidati[sC->prima + i],
                                                  SpriteCallbackDummy, cx, cy, 0);
        if (GiaPreso(sC->candidati[sC->prima + i]))
            sC->bolli[i] = CreateSprite(&sModelloPreso, cx + 10, cy + 10, 0);
    }
    sC->grande = CreateMonPicSprite(sC->candidati[sC->cursore], FALSE, 0, TRUE,
                                    206, 80, 9, TARGA_MON(sC->candidati[sC->cursore]));
    // il riquadro attorno all'icona puntata
    if (!VALIDO(sC->riquadro))
        sC->riquadro = CreateSprite(&sModelloRiquadro, 0, 0, 0);
    if (VALIDO(sC->riquadro))
    {
        u32 p = sC->cursore - sC->prima;

        gSprites[sC->riquadro].x = 22 + (p % COLONNE) * 34;
        gSprites[sC->riquadro].y = 44 + (p / COLONNE) * 34 - 5;
        gSprites[sC->riquadro].invisible = FALSE;
        gSprites[sC->riquadro].data[0] = 0;
    }
    ConvertIntToDecimalStringN(gStringVar1, sC->presi, STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, sC->cursore + 1, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, sC->quanti, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(riga, GetSpeciesName(sC->candidati[sC->cursore]));
    Scrivi(FIN_TITOLO, riga, TRUE);
    StringExpandPlaceholders(gStringVar4,
        COMPOUND_STRING("presi {STR_VAR_1}/2   {DPAD_UPDOWN}{DPAD_LEFTRIGHT} scorri   {A_BUTTON} scegli"));
    Scrivi(FIN_AIUTO, gStringVar4, TRUE);
    // TRASPARENTE: qui ci passa la terza riga delle icone, e un pannello le
    // copriva a meta'
    FillWindowPixelBuffer(FIN_NOME, PIXEL_FILL(0));
    CopyWindowToVram(FIN_NOME, COPYWIN_GFX);
}

static void MostraPasso(void)
{
    switch (sC->passo)
    {
    case PASSO_SALUTO:  DisegnaSaluto();  break;
    case PASSO_AVATAR:  DisegnaAvatar();  break;
    case PASSO_TIPO:    DisegnaTipo();    break;
    case PASSO_SQUADRA: DisegnaSquadra(); break;
    }
    ScheduleBgCopyTilemapToVram(0);
}

// ------------------------------------------------------------------ l'uso --
static void Task_Creazione(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    switch (sC->passo)
    {
    case PASSO_PROLOGO:
        if (JOY_NEW(A_BUTTON | START_BUTTON) || Prologo())
            FinePrologo();
        break;
    case PASSO_SALUTO:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (++sC->pagina >= PAGINE_SALUTO)
                sC->passo = PASSO_AVATAR;
            MostraPasso();
        }
        break;

    case PASSO_AVATAR:
        if (JOY_NEW(DPAD_LEFT))
        {
            sC->avatar = (sC->avatar + N_CORPI - 1) % N_CORPI;
            PlaySE(SE_SELECT); MostraPasso();
        }
        else if (JOY_NEW(DPAD_RIGHT))
        {
            sC->avatar = (sC->avatar + 1) % N_CORPI;
            PlaySE(SE_SELECT); MostraPasso();
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (MODO_COLLAUDO) DebugPrintf("TAPPA 1: scelto avatar %d", sC->avatar);
            VarSet(VAR_ASPETTO, sAspettoCorpi[sC->avatar]);
            // il genere prima del nome: e' lui a decidere la faccia che
            // compare accanto alla tastiera
            gSaveBlock2Ptr->playerGender = SessoDelCorpo(sAspettoCorpi[sC->avatar]);
            // Il cambio schermata NON si fa qui: si accende la dissolvenza e
            // ci pensa PASSO_NOME al fotogramma dopo. Farlo nello stesso
            // istante del tasto mandava tutto in crash.
            sC->passo = PASSO_NOME;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
        break;

    // Il nome sta in mezzo, e al ritorno si riprende dal TIPO: da dove
    // ripartire lo dice VAR_ASPETTO, non la memoria di lavoro.
    case PASSO_NOME:
        PuliscoSprite();
        FreeMonIconPalettes();
        FreeAllWindowBuffers();
        DestroyTask(taskId);
        if (MODO_COLLAUDO) DebugPrintf("TAPPA 2: entro nella schermata del nome");
        DoNamingScreen(NAMING_SCREEN_PLAYER, gSaveBlock2Ptr->playerName,
                       gSaveBlock2Ptr->playerGender, 0, 0,
                       CB2_CreazioneCapopalestra);
        break;

    case PASSO_TIPO:
        if (JOY_NEW(DPAD_LEFT))
        {
            sC->tipo = (sC->tipo + N_TIPI - 1) % N_TIPI;
            PlaySE(SE_SELECT); MostraPasso();
        }
        else if (JOY_NEW(DPAD_RIGHT))
        {
            sC->tipo = (sC->tipo + 1) % N_TIPI;
            PlaySE(SE_SELECT); MostraPasso();
        }
        else if (JOY_NEW(A_BUTTON))
        {
            if (!TipoAperto(sC->tipo))
            {
                PlaySE(SE_FAILURE);
                break;
            }
            PlaySE(SE_SELECT);
            VarSet(VAR_TIPO, sC->tipo + 1);
            RaccogliCandidati();
            sC->cursore = 0;
            sC->prima = 0;
            sC->presi = 0;
            sC->passo = PASSO_SQUADRA;
            MostraPasso();
        }
        break;

    case PASSO_SQUADRA:
    {
        s32 passo = 0;

        if (JOY_NEW(DPAD_LEFT))       passo = -1;
        else if (JOY_NEW(DPAD_RIGHT)) passo = 1;
        else if (JOY_NEW(DPAD_UP))    passo = -COLONNE;
        else if (JOY_NEW(DPAD_DOWN))  passo = COLONNE;

        if (passo != 0 && sC->quanti != 0)
        {
            s32 dove = (s32)sC->cursore + passo;

            if (dove < 0)
                dove = 0;
            if (dove >= (s32)sC->quanti)
                dove = sC->quanti - 1;
            sC->cursore = dove;
            if (sC->cursore < sC->prima)
                sC->prima = (sC->cursore / COLONNE) * COLONNE;
            else if (sC->cursore >= sC->prima + PER_PAGINA)
                sC->prima = (sC->cursore / COLONNE) * COLONNE - (PER_PAGINA - COLONNE);
            PlaySE(SE_SELECT); MostraPasso();
        }
        else if (JOY_NEW(A_BUTTON) && sC->quanti != 0)
        {
            if (GiaPreso(sC->candidati[sC->cursore]))
            {
                PlaySE(SE_FAILURE);
                break;
            }
            PlaySE(SE_SELECT);
            sC->squadra[sC->presi++] = sC->candidati[sC->cursore];
            if (sC->presi >= SQUADRA_MAX)
            {
                u32 i;

                for (i = 0; i < SQUADRA_MAX; i++)
                    ScriptGiveMon(sC->squadra[i], 5, ITEM_NONE);
                sC->passo = PASSO_FINE;
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            }
            else
            {
                MostraPasso();
            }
        }
        break;
    }

    // FINE: si entra nel mondo con una chiamata nostra, senza niente di
    // esterno in mezzo fra le scelte e la palestra.
    case PASSO_FINE:
        if (MODO_COLLAUDO) DebugPrintf("TAPPA 4: scelte finite, vado nel mondo");
        PuliscoSprite();
        FreeMonIconPalettes();
        FreeAllWindowBuffers();
        sC->avviata = FALSE;
        DestroyTask(taskId);
        SetMainCallback2(CB2_NewGameAppenaCreato);
        break;
    }
}

// ------------------------------------------------------------- l'ingresso --
static void VBlank_Creazione(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_Creazione(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

// Chiamata prima di mandare il giocatore alla schermata del nome: lo stato
// sta in EWRAM e sopravvive a tutto, quindi va pulito a mano.
// La creazione e' gia' cominciata? La risposta NON puo' stare in EWRAM: fra
// una scelta e l'altra passa la schermata del nome, e al ritorno la nostra
// struttura risultava azzerata. VAR_ASPETTO invece sta nel salvataggio, e
// vale zero solo prima che tu scelga la faccia.
bool32 CreazioneInCorso(void)
{
    return VarGet(VAR_ASPETTO) != 0;
}

void AzzeraCreazione(void)
{
    if (MODO_COLLAUDO) DebugPrintf("AZZERO lo stato della creazione (da %08X)",
                                   (u32)__builtin_return_address(0));
    memset(sDati.evoluto, 0, sizeof(sDati.evoluto));
    sDati.passo = PASSO_PROLOGO;
    sTrailer = FALSE;       // una partita nuova non e' mai il trailer
    sDati.avviata = FALSE;
}

void CB2_CreazioneCapopalestra(void)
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
    LoadSpriteSheet(&sFogliaSegnaposto);
    LoadSpritePalette(&sPaletteSegnaposto);
    LoadSpriteSheet(&sFogliaPreso);
    LoadSpritePalette(&sPalettePreso);

    // Se stiamo tornando dalla schermata del nome NON si azzera niente: lo
    // stato sta in EWRAM apposta, e ricominciare da capo era il difetto di
    // prima. AzzeraCreazione() mette avviata a FALSE per una partita nuova.
    // Da dove si riparte lo dice VAR_ASPETTO, non la memoria di lavoro:
    // tornando dalla schermata del nome la struttura risulta azzerata, e
    // fidarsene faceva ricominciare tutto da capo in cerchio, fino al crash.
    memset(sC, 0, sizeof(*sC));
    if (sTrailer)
    {
        sC->passo = PASSO_PROLOGO;
    }
    else if (VarGet(VAR_ASPETTO) != 0)
    {
        sC->avatar = CorpoDaAspetto(VarGet(VAR_ASPETTO));
        sC->passo = PASSO_TIPO;      // la faccia e il nome sono gia' scelti
    }
    else
    {
        // il prologo solo per chi non sta collaudando: al pilota non serve
        sC->passo = (MODO_COLLAUDO || FotografoAcceso()) ? PASSO_SALUTO : PASSO_PROLOGO;
        if (MODO_COLLAUDO)
            sC->avatar = COLLAUDO_AVATAR;
    }
    sC->avviata = TRUE;
    if (MODO_COLLAUDO) DebugPrintf("TAPPA 3: creazione, passo %d", sC->passo);
    // gli sprite sono stati azzerati poco fa: si riparte da zero
    sC->grande = NESSUNO;
    sC->asso = NESSUNO;
    sTarga[0] = sTarga[1] = SPRITE_NONE;
    sC->riquadro = SPRITE_NONE;
    for (i = 0; i < PER_PAGINA; i++)
    {
        sC->icone[i] = SPRITE_NONE;
        sC->bolli[i] = SPRITE_NONE;
    }
    for (i = 0; i < 4; i++)
        sC->riferimenti[i] = SPRITE_NONE;

    // il fondo: una tinta piena, che fa risaltare gli sprite senza rubare
    // l'occhio
    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    gPlttBufferUnfaded[0] = RGB(6, 8, 13);
    gPlttBufferFaded[0] = RGB(6, 8, 13);

    for (i = 0; i < 3; i++)
        PutWindowTilemap(i);
    CaricaSfondo(SFONDO_CREAZIONE);
    ShowBg(0);
    MostraPasso();

    CreateTask(Task_Creazione, 0);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(DISPSTAT_VBLANK);
    SetVBlankCallback(VBlank_Creazione);
    SetMainCallback2(CB2_Creazione);
    // BG1 NON si accende qui: lo accende MostraVedutaCitta quando ha
    // qualcosa da mostrare. Acceso e vuoto mostrava VRAM sporca.
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON);
    // il prologo si recita sul nero, con la musica della sfida
    if (sC->passo == PASSO_PROLOGO)
    {
        // nel trailer i tasti li ascolta il prologo stesso: niente pagina
        // del funzionario, niente fondo dell'ufficio
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON);
        gPlttBufferUnfaded[0] = RGB(1, 1, 3);
        gPlttBufferFaded[0] = RGB(1, 1, 3);
        PlayBGM(MUS_VS_ELITE_FOUR);
    }
}
