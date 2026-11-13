#ifndef GUARD_ELITE_H
#define GUARD_ELITE_H

// Dodici tipi bloccati, dodici Elite, dodici flag: batti l'Elite Erba e apri
// l'Erba. Non "sblocca tutto": sblocca QUELLO.
#define TIPI_APERTI_SUBITO 6
#define TIPI_DA_APRIRE    12
// DOVE COMINCIANO GLI ELITE nella fila. NON si scrive a mano.
//
// Era 13, che era giusto con dodici sfidanti. Aggiungendone sedici gli Elite
// sono slittati a 29, ma questo numero e' rimasto indietro: il gioco metteva
// in fondo alla giornata l'indice 15, che e' uno sfidante qualunque. Justina
// non arrivava mai, e non c'era modo di accorgersene se non giocando.
//
// Adesso lo dice monta_sfidanti.py, che e' l'unico che sa quanti sono.
// I primi due arrivano in ordine, non a sorte: JUSTINA e poi MIRMO. Le
// prime due facce che incontri sono quelle che ti restano addosso, e due
// facce sorteggiate non fanno un inizio — fanno un campione statistico.
// Dalla terza in poi si sorteggia fra i tipi ancora chiusi.
#define ELITE_ERBA         0
#define ELITE_BUIO         2

bool32 TipoSbloccato(u32 indiceTipo);
// Cosa dice SorteggiaElite
#define ELITE_TUTTI_APERTI 0    // non ne resta nessuno: tocca all'asso
#define ELITE_OGGI         1    // c'e', in VAR_SFIDA_4
#define ELITE_A_RIPOSO     2    // ti ha appena battuto uno: oggi niente Elite
// dopo una sconfitta contro un Elite, quanti giorni di soli sfidanti
#define GIORNI_SENZA_ELITE 2

u16 SorteggiaElite(void);
void EliteTiHaBattuto(u32 quale);
void ProvaEliteInTesta(void);
u16 SbloccaTipoElite(void);
void SbloccaTipoPerNumero(u32 i);

#endif // GUARD_ELITE_H
