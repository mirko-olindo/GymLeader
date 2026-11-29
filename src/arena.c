// L'ARENA.
//
// Ogni palestra ha il suo clima, ma SOLO in battaglia: fuori la stanza
// resta una stanza. Il meteo entra dal condotto che l'expansion usa per
// il meteo overworld (FIELD_EFFECT_OVERWORLD_*): qui gli diciamo che
// "fuori" c'e' il clima dell'arena, e lui fa il resto — sole, pioggia,
// sabbia, e i terreni via B_THUNDERSTORM_TERRAIN e B_OVERWORLD_FOG.
//
// La logica del vantaggio di casa: hai scelto un tipo, l'arena pesa
// quella scelta. Spettro e' l'eccezione voluta: il buio non aiuta nessuno.

#include "global.h"
#include "arena.h"
#include "field_weather.h"
#include "constants/weather.h"
#include "constants/map_groups.h"
#include "palette.h"
#include "constants/rgb.h"

static bool32 SonoInMappa(u16 mappa)
{
    return gSaveBlock1Ptr->location.mapGroup == (mappa >> 8)
        && gSaveBlock1Ptr->location.mapNum == (mappa & 0xFF);
}

// Il meteo che la battaglia deve credere di avere intorno.
// Fuori dalle palestre risponde il meteo vero.
u8 MeteoDellArena(void)
{
    if (SonoInMappa(MAP_PALESTRA_FUOCO))
        return WEATHER_DROUGHT;
    if (SonoInMappa(MAP_PALESTRA_ACQUA))
        return WEATHER_DOWNPOUR;
    if (SonoInMappa(MAP_PALESTRA_ELETTRO))
        return WEATHER_RAIN_THUNDERSTORM;
    if (SonoInMappa(MAP_PALESTRA_FOLLETTO))
        return WEATHER_FOG_HORIZONTAL;
    if (SonoInMappa(MAP_PALESTRA_ACCIAIO))
        return WEATHER_SANDSTORM;
    // gli altri: solo dove un clima aiuta davvero il tipo
    if (SonoInMappa(MAP_PALESTRA_ERBA))
        return WEATHER_DROUGHT;
    if (SonoInMappa(MAP_PALESTRA_GHIACCIO))
        return WEATHER_SNOW;
    if (SonoInMappa(MAP_PALESTRA_ROCCIA) || SonoInMappa(MAP_PALESTRA_TERRA))
        return WEATHER_SANDSTORM;
    // Spettro: nessun effetto, di proposito.
    return GetCurrentWeather();
}

// LA GRADAZIONE.
//
// Ogni palestra e' lo stesso posto acceso da una luce diversa: si
// desatura un po' il colore originale e gli si mette sopra una
// dominante. Costa zero byte di ROM — i tileset restano quelli — e
// sei stanze identiche diventano sei posti diversi.
//
// I numeri sono in 256esimi: 256 = neutro, 371 = +45%.
struct Gradazione
{
    u16 mappa;
    u16 desatura;   // 0 = colore intatto, 256 = grigio pieno
    u16 rosso, verde, blu;
};

static const struct Gradazione sGradazioni[] =
{
    { MAP_PALESTRA_FUOCO,    192, 371, 200, 141 },  // fornace
    { MAP_PALESTRA_ACQUA,    179, 141, 243, 371 },  // sott'acqua
    { MAP_PALESTRA_ELETTRO,  166, 346, 307, 128 },  // luce al neon
    { MAP_PALESTRA_FOLLETTO, 154, 346, 230, 320 },  // rosa polveroso
    { MAP_PALESTRA_SPETTRO,  205, 205, 154, 294 },  // viola sporco
    { MAP_PALESTRA_ACCIAIO,  218, 243, 256, 294 },  // acciaio freddo
};

static const struct Gradazione *GradazioneQui(void)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sGradazioni); i++)
        if (SonoInMappa(sGradazioni[i].mappa))
            return &sGradazioni[i];
    return NULL;
}

// Applica la gradazione a un pezzo di tavolozza gia' caricato.
// Fuori dalle palestre non tocca niente.
void GradaLaTavolozza(u16 offset, u16 quanti)
{
    const struct Gradazione *g = GradazioneQui();
    u32 i;

    if (g == NULL)
        return;

    for (i = offset; i < offset + quanti; i++)
    {
        u32 colore = gPlttBufferUnfaded[i];
        u32 r = GET_R(colore), v = GET_G(colore), b = GET_B(colore);
        u32 grigio = (r * 77 + v * 151 + b * 28) >> 8;

        r = (r * (256 - g->desatura) + grigio * g->desatura) >> 8;
        v = (v * (256 - g->desatura) + grigio * g->desatura) >> 8;
        b = (b * (256 - g->desatura) + grigio * g->desatura) >> 8;

        r = (r * g->rosso) >> 8;
        v = (v * g->verde) >> 8;
        b = (b * g->blu)   >> 8;

        if (r > 31) r = 31;
        if (v > 31) v = 31;
        if (b > 31) b = 31;

        gPlttBufferUnfaded[i] = gPlttBufferFaded[i] = RGB(r, v, b);
    }
}
