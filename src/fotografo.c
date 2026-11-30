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
#include "battle_main.h"
#include "battle.h"
#include "battle_controllers.h"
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

void HandleInputChooseMove(enum BattlerId battler);

static bool32 NelMenuMosse(void)
{
    u32 i;

    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
        if (gBattlerControllerFuncs[i] == HandleInputChooseMove)
            return TRUE;
    return FALSE;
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
    // in lotta i suoi Pokemon non cadono mai: il veleno, la confusione e il
    // danno minimo li portavano a KO, e il menu del cambio lo incastrava
    if (gMain.inBattle)
    {
        u32 b;

        for (b = 0; b < gBattlersCount; b++)
            if (GetBattlerSide(b) == B_SIDE_PLAYER && gBattleMons[b].hp != 0)
                gBattleMons[b].hp = gBattleMons[b].maxHP;
    }
    // In lotta ma in un altro menu. Se e' la squadra dopo un KO bisogna
    // scegliere: giu' e A (sul primo in piedi, poi "in campo"). Se ci si e'
    // finiti per sbaglio (borsa), ogni tanto B fa uscire.
    if (gMain.inBattle && gMain.callback2 != BattleMainCB2)
    {
        if (f % 40 == 20)
            tasti |= B_BUTTON;
        else if (f % 10 == 4)
            tasti |= DPAD_DOWN;
        else if (f % 10 == 0)
            tasti |= A_BUTTON;
        goto scatto;
    }
    if (f % 10 == 0)
        tasti |= A_BUTTON;
    // Start solo prima di arrivare nel mondo (titolo, menu): in palestra
    // apriva il menu e il pilota finiva nel Pokedex
    if (gMain.callback2 != CB2_Overworld && f < 1200 && f % 97 == 0)
        tasti |= START_BUTTON;
    if (f % 131 == 0)
        tasti |= B_BUTTON;
    // In lotta preme come un giocatore: A attacca, e ogni tanto le frecce
    // cambiano mossa (con solo A si restava su una mossa senza PP). Non si
    // usa la modalita' IA contro IA del motore: nelle lotte singole, dopo un
    // KO, salta in memoria che non e' codice. I danni li regola passivi.c.
    // Prima di A, cursore in alto a sinistra: "Lotta", poi la prima mossa.
    // Con le frecce a caso finiva su "Fuga" e chiedeva di arrendersi in eterno.
    // (una freccia per fotogramma: insieme il menu ne prende una sola)
    if (gMain.inBattle && f % 10 == 3)
        tasti |= DPAD_UP;
    if (gMain.inBattle && f % 10 == 6)
        tasti |= DPAD_LEFT;
    // nel menu delle mosse, una volta su tre la seconda: la prima puo' essere
    // bloccata (Provocazione). Solo li': nel menu d'azione destra e' la Borsa.
    if (gMain.inBattle && f % 10 == 8 && (f / 10) % 3 == 0 && NelMenuMosse())
        tasti |= DPAD_RIGHT;
scatto:
    // le lotte si fotografano di rado: le foto servono ai momenti fra una
    // lotta e l'altra (mattina, bacheca, premi, pausa)
    // (nella scena 3, quella degli Elite, le lotte si fotografano tutte)
    if (f % FOTO_OGNI == 45 && (!gMain.inBattle || gFotografo == 3 || (f / FOTO_OGNI) % 6 == 0))
    {
        Scatta();
        if (++sFoto >= (gFotografo == 3 ? FOTO_MASSIMO * 3 : FOTO_MASSIMO))
        {
            register u32 codice asm("r0") = 0;
            asm volatile("swi 0x3" :: "r" (codice));
        }
    }
    return tasti;
}

// Un'anomalia: file, riga e chi ha chiamato. Poi si esce: il recupero dopo
// un controllo fallito non e' affidabile, e una partita impazzita scriveva
// trenta gigabyte di "Illegal opcode".
void FotografoAnomalia(const char *file, int riga, const void *dove)
{
    char testo[200], *p = testo;
    const char *e = "@A ";
    u32 a = (u32)dove, k;

    while (*e) *p++ = *e++;
    for (k = 0; k < 8; k++)
        *p++ = sHex[(a >> (28 - 4 * k)) & 15];
    *p++ = ' ';
    for (k = 0; file[k] != '\0' && k < 120; k++)
        *p++ = file[k];
    *p++ = ':';
    p = Numero(p, riga);
    *p = '\0';
    REG_DEBUG_ENABLE = 0xC0DE;
    Scrivi(testo);
    {
        register u32 codice asm("r0") = 1;
        asm volatile("swi 0x3" :: "r" (codice));
    }
}
