// IL FOTOGRAFO — la partita vera, giocata da sola, fotografata.
//
// Nella ROM normale gFotografo vale 0 e qui non succede niente. Lo script
// assets/tools/gioca_e_fotografa.sh copia la ROM, mette gFotografo a 1 nella
// copia e la fa girare nel simulatore senza schermo. Allora:
//
//   · il gioco preme A da solo (e ogni tanto Start, giu', destra: cosi' si
//     passano titolo, menu, dialoghi, scelte e lotte);
//   · ogni FOTO_OGNI fotogrammi stampa registri, colori, sprite e VRAM, che
//     assets/tools/fotografa.py ricompone in PNG;
//   · dopo FOTO_MASSIMO foto esce.
//
// La creazione si salta (come COLLAUDO_SALTA_SCELTE): si parte in palestra.

#include "global.h"
#include "gpu_regs.h"
#include "main.h"
#include "overworld.h"
#include "fotografo.h"

bool32 SchermataNomeAperta(void);

// const ma volatile: lo script lo riscrive nella copia della ROM
const volatile u8 gFotografo = 0;

#define FOTO_OGNI     90
#define FOTO_MASSIMO  260

#define REG_DEBUG_ENABLE (*(vu16 *)0x4FFF780)
#define REG_DEBUG_FLAGS  (*(vu16 *)0x4FFF700)
#define REG_DEBUG_STRING ((char *)0x4FFF600)

static EWRAM_DATA u32 sFotogrammi = 0;
static EWRAM_DATA u32 sFoto = 0;

static const char sHex[] = "0123456789abcdef";

static void Scrivi(const char *testo)
{
    u32 i = 0;

    while (testo[i] != '\0' && i < 250)
    {
        REG_DEBUG_STRING[i] = testo[i];
        i++;
    }
    REG_DEBUG_STRING[i] = '\0';
    REG_DEBUG_FLAGS = 3 | 0x100;
}

static char *Numero(char *p, u32 n)
{
    char tmp[12];
    u32 k = 0;

    do { tmp[k++] = '0' + n % 10; n /= 10; } while (n != 0);
    while (k > 0)
        *p++ = tmp[--k];
    return p;
}

static void Blocco(const char *etichetta, const u8 *da, u32 quanti)
{
    char riga[220];
    u32 i, j;

    for (i = 0; i < quanti; i += 64)
    {
        char *p = riga;
        const char *e = "@F ";

        while (*e) *p++ = *e++;
        e = etichetta;
        while (*e) *p++ = *e++;
        *p++ = ' ';
        p = Numero(p, i);
        *p++ = ' ';
        for (j = 0; j < 64; j++)
        {
            *p++ = sHex[da[i + j] >> 4];
            *p++ = sHex[da[i + j] & 15];
        }
        *p = '\0';
        Scrivi(riga);
    }
}

static void Scatta(void)
{
    u16 reg[16];
    char nome[48], *p;

    reg[0] = REG_DISPCNT;
    reg[1] = REG_BG0CNT; reg[2] = REG_BG1CNT; reg[3] = REG_BG2CNT; reg[4] = REG_BG3CNT;
    reg[5] = GetGpuReg(REG_OFFSET_BG0HOFS); reg[6] = GetGpuReg(REG_OFFSET_BG0VOFS);
    reg[7] = GetGpuReg(REG_OFFSET_BG1HOFS); reg[8] = GetGpuReg(REG_OFFSET_BG1VOFS);
    reg[9] = GetGpuReg(REG_OFFSET_BG2HOFS); reg[10] = GetGpuReg(REG_OFFSET_BG2VOFS);
    reg[11] = GetGpuReg(REG_OFFSET_BG3HOFS); reg[12] = GetGpuReg(REG_OFFSET_BG3VOFS);
    reg[13] = REG_BLDCNT; reg[14] = REG_BLDY; reg[15] = 0;

    p = nome;
    {
        const char *e = "@F INIZIO foto";
        while (*e) *p++ = *e++;
    }
    if (sFoto < 100) *p++ = '0';
    if (sFoto < 10) *p++ = '0';
    p = Numero(p, sFoto);
    *p = '\0';
    Scrivi(nome);
    Blocco("REG", (const u8 *)reg, 32);
    Blocco("PAL", (const u8 *)PLTT, PLTT_SIZE);
    Blocco("OAM", (const u8 *)OAM, OAM_SIZE);
    Blocco("VRAM", (const u8 *)VRAM, 0x18000);
    Scrivi("@F FINE");
}

bool32 FotografoAcceso(void)
{
    return gFotografo != 0;
}

// Quale situazione: 1 partita nuova, 2 giorno avanzato (vedi overworld.c).
u32 FotografoScena(void)
{
    return gFotografo;
}

// Ogni fotogramma, da ReadKeys: restituisce i tasti da premere.
u16 FotografoTasti(void)
{
    u16 tasti = 0;
    u32 f = ++sFotogrammi;

    if (gFotografo == 0)
        return 0;
    if (f == 1)
        REG_DEBUG_ENABLE = 0xC0DE;
    // Nella schermata del nome: Start (va su OK) e poi A per confermare.
    if (SchermataNomeAperta())
    {
        if (f % 20 == 0)
            tasti |= START_BUTTON;
        else if (f % 20 == 10)
            tasti |= A_BUTTON;
        goto scatto;
    }
    // A ogni 10 fotogrammi; Start ogni tanto per titolo e menu all'inizio;
    // B di rado, per uscire dai menu dove A porta per sbaglio (squadra,
    // riepilogo).
    if (f % 10 == 0)
        tasti |= A_BUTTON;
    // Start solo prima di arrivare nel mondo (titolo, menu): in palestra
    // apriva il menu e il pilota finiva nel Pokedex
    if (gMain.callback2 != CB2_Overworld && f < 1200 && f % 97 == 0)
        tasti |= START_BUTTON;
    if (f % 131 == 0)
        tasti |= B_BUTTON;
    // in lotta sceglie l'IA anche per te (IsAiVsAiBattle): qui solo i testi
scatto:
    // le lotte si fotografano di rado: le foto servono ai momenti fra una
    // lotta e l'altra (mattina, bacheca, premi, pausa)
    if (f % FOTO_OGNI == 45 && (!gMain.inBattle || (f / FOTO_OGNI) % 6 == 0))
    {
        Scatta();
        if (++sFoto >= FOTO_MASSIMO)
        {
            register u32 codice asm("r0") = 0;
            asm volatile("swi 0x3" :: "r" (codice));
        }
    }
    return tasti;
}

// Un'anomalia recuperabile: il testo del controllo (senza i valori) e
// l'indirizzo di chi l'ha chiamato, che arm-none-eabi-addr2line traduce.
void FotografoAnomalia(const char *fmt, const void *dove)
{
    char riga[200], *p = riga;
    const char *e = "@A ";
    u32 a = (u32)dove, k;

    while (*e) *p++ = *e++;
    for (k = 0; k < 8; k++)
        *p++ = sHex[(a >> (28 - 4 * k)) & 15];
    *p++ = ' ';
    for (k = 0; fmt[k] != '\0' && k < 150; k++)
        *p++ = fmt[k];
    *p = '\0';
    if (sFotogrammi < 2)
        REG_DEBUG_ENABLE = 0xC0DE;
    Scrivi(riga);
}
