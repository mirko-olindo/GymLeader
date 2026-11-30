// I TRAGUARDI — il motore della corsa, a numeri chiari.
//
// Prima il torneo arrivava quando un tuo Pokemon toccava il livello 40, e la
// fama serviva a poco: numeri che salivano senza dire dove portavano. Adesso
// ogni mattina il funzionario dice l'obiettivo, e ci sono traguardi con un
// premio vero:
//
//   · IL TORNEO: 10 vittorie e 2 Elite battuti in questa corsa;
//   · OGNI 2 ELITE battuti: una spedizione per un leggendario, gratis;
//   · LA FAMA: a 50 uno strumento raro, a 150 un premio raro (cromatico),
//     a 300 una spedizione per un leggendario.
//
// Il bit di ogni premio ritirato sta in VAR_TRAGUARDI; le spedizioni per gli
// Elite si contano a parte (bit 8 in su: quante ne hai gia' avute).

#include "global.h"
#include "config/palestra.h"
#include "atti.h"
#include "event_data.h"
#include "string_util.h"
#include "text.h"
#include "traguardi.h"

#define BIT_FAMA_1   (1 << 0)
#define BIT_FAMA_2   (1 << 1)
#define BIT_FAMA_3   (1 << 2)
#define SPEDIZIONI_SHIFT 8

static u32 Ritirati(void)
{
    return VarGet(VAR_TRAGUARDI);
}

void EliteBattutoInCorsa(void)
{
    VarSet(VAR_ELITE_BATTUTI, VarGet(VAR_ELITE_BATTUTI) + 1);
}

bool32 InvitoAlTorneo(void)
{
    return VarGet(VAR_VITTORIE) >= TORNEO_VITTORIE
        && VarGet(VAR_ELITE_BATTUTI) >= TORNEO_ELITE;
}

// La mattina: c'e' un premio da ritirare? Uno alla volta, il primo che c'e'.
u16 TraguardoDelGiorno(void)
{
    u32 fama = VarGet(VAR_FAMA), r = Ritirati();
    u32 spedizioniDate = r >> SPEDIZIONI_SHIFT;
    u32 spedizioniDovute = VarGet(VAR_ELITE_BATTUTI) / ELITE_PER_LEGGENDA;
    // Alla Lega non si parte (bussano e basta), e nemmeno con l'invito al
    // torneo in sospeso: la spedizione aspetta, non si perde.
    bool32 siParte = AttoCorrente() != ATTO_LEGA && VarGet(VAR_TORNEO) == 0;

    if (siParte && spedizioniDovute > spedizioniDate)
    {
        VarSet(VAR_TRAGUARDI, (r & 0xFF) | ((spedizioniDate + 1) << SPEDIZIONI_SHIFT));
        return TRAGUARDO_LEGGENDA;
    }
    if (fama >= 50 && !(r & BIT_FAMA_1))
    {
        VarSet(VAR_TRAGUARDI, r | BIT_FAMA_1);
        return TRAGUARDO_FAMA_1;
    }
    if (fama >= 150 && !(r & BIT_FAMA_2))
    {
        VarSet(VAR_TRAGUARDI, r | BIT_FAMA_2);
        return TRAGUARDO_FAMA_2;
    }
    if (siParte && fama >= 300 && !(r & BIT_FAMA_3))
    {
        VarSet(VAR_TRAGUARDI, r | BIT_FAMA_3);
        return TRAGUARDO_FAMA_3;
    }
    return TRAGUARDO_NIENTE;
}

// direttamente in dest: gStringVar1 non si tocca, puo' servire a chi chiama
static u8 *Numero(u8 *dest, u32 n)
{
    return ConvertIntToDecimalStringN(dest, n, STR_CONV_MODE_LEFT_ALIGN, 4);
}

// Una riga: il prossimo obiettivo, coi numeri a che punto sei.
void ScriviObiettivo(u8 *dest)
{
    u32 v = VarGet(VAR_VITTORIE), e = VarGet(VAR_ELITE_BATTUTI), fama = VarGet(VAR_FAMA);

    if (AttoCorrente() == ATTO_PALESTRA && VarGet(VAR_TORNEO) == 0)
    {
        dest = StringCopy(dest, COMPOUND_STRING("TORNEO: vittorie "));
        dest = Numero(dest, v < TORNEO_VITTORIE ? v : TORNEO_VITTORIE);
        dest = StringCopy(dest, COMPOUND_STRING("/"));
        dest = Numero(dest, TORNEO_VITTORIE);
        dest = StringCopy(dest, COMPOUND_STRING(", Elite "));
        dest = Numero(dest, e < TORNEO_ELITE ? e : TORNEO_ELITE);
        dest = StringCopy(dest, COMPOUND_STRING("/"));
        Numero(dest, TORNEO_ELITE);
        return;
    }
    if (fama < 300)
    {
        dest = StringCopy(dest, COMPOUND_STRING("FAMA "));
        dest = Numero(dest, fama);
        dest = StringCopy(dest, COMPOUND_STRING(": premio a "));
        Numero(dest, fama < 50 ? 50 : fama < 150 ? 150 : 300);
        return;
    }
    dest = StringCopy(dest, COMPOUND_STRING("LEGGENDA: Elite battuti "));
    Numero(dest, e);
}

// Per il funzionario, la mattina: l'obiettivo in gStringVar4.
void ObiettivoDelGiorno(void)
{
    u8 *p = StringCopy(gStringVar4, COMPOUND_STRING("Obiettivo di oggi:\n"));

    ScriviObiettivo(p);
}

// VAR_0x8004, VAR_0x8005: e' qui il giocatore?
u16 GiocatoreQui(void)
{
    return gSaveBlock1Ptr->pos.x == gSpecialVar_0x8004
        && gSaveBlock1Ptr->pos.y == gSpecialVar_0x8005;
}

// Per il messaggio dell'invito: i numeri dalle costanti, non scritti a mano.
void NumeriDelTorneo(void)
{
    ConvertIntToDecimalStringN(gStringVar1, TORNEO_VITTORIE, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, TORNEO_ELITE, STR_CONV_MODE_LEFT_ALIGN, 3);
}

// Se il regalo dei 50 di fama non entra nella borsa, il traguardo resta da
// ritirare: domattina si riprova.
void TraguardoFama1NonRitirato(void)
{
    VarSet(VAR_TRAGUARDI, VarGet(VAR_TRAGUARDI) & ~BIT_FAMA_1);
}
