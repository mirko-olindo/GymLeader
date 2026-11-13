// Gli sfondi disegnati delle nostre schermate: bacheca, premi, scheda,
// creazione. Li genera e converte assets/tools/sfondi.py.
#include "global.h"
#include "bg.h"
#include "palette.h"
#include "sfondo.h"

#define TESSERE (30 * 20)

static const u32 sBacheca_Gfx[] = INCGFX_U32("graphics/capopalestra/sfondo_bacheca.png", ".4bpp");
static const u16 sBacheca_Pal[] = INCGFX_U16("graphics/capopalestra/sfondo_bacheca.png", ".gbapal");
static const u16 sBacheca_Map[] = INCBIN_U16("graphics/capopalestra/sfondo_bacheca.bin");
static const u32 sPremi_Gfx[] = INCGFX_U32("graphics/capopalestra/sfondo_premi.png", ".4bpp");
static const u16 sPremi_Pal[] = INCGFX_U16("graphics/capopalestra/sfondo_premi.png", ".gbapal");
static const u16 sPremi_Map[] = INCBIN_U16("graphics/capopalestra/sfondo_premi.bin");
static const u32 sScheda_Gfx[] = INCGFX_U32("graphics/capopalestra/sfondo_scheda.png", ".4bpp");
static const u16 sScheda_Pal[] = INCGFX_U16("graphics/capopalestra/sfondo_scheda.png", ".gbapal");
static const u16 sScheda_Map[] = INCBIN_U16("graphics/capopalestra/sfondo_scheda.bin");
static const u32 sCreazione_Gfx[] = INCGFX_U32("graphics/capopalestra/sfondo_creazione.png", ".4bpp");
static const u16 sCreazione_Pal[] = INCGFX_U16("graphics/capopalestra/sfondo_creazione.png", ".gbapal");
static const u16 sCreazione_Map[] = INCBIN_U16("graphics/capopalestra/sfondo_creazione.bin");

static const struct { const u32 *gfx; const u16 *pal; const u16 *map; } sSfondi[] = {
    [SFONDO_BACHECA]   = { sBacheca_Gfx, sBacheca_Pal, sBacheca_Map },
    [SFONDO_PREMI]     = { sPremi_Gfx, sPremi_Pal, sPremi_Map },
    [SFONDO_SCHEDA]    = { sScheda_Gfx, sScheda_Pal, sScheda_Map },
    [SFONDO_CREAZIONE] = { sCreazione_Gfx, sCreazione_Pal, sCreazione_Map },
};

void CaricaSfondo(u32 quale)
{
    if (quale >= ARRAY_COUNT(sSfondi))
        quale = SFONDO_PREMI;
    LoadBgTiles(1, sSfondi[quale].gfx, TESSERE * TILE_SIZE_4BPP, 0);
    LoadBgTilemap(1, sSfondi[quale].map, 32 * 20 * 2, 0);
    LoadPalette(sSfondi[quale].pal, BG_PLTT_ID(14), PLTT_SIZE_4BPP);
    ShowBg(1);
}
