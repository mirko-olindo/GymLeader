#ifndef GUARD_ELITE_H
#define GUARD_ELITE_H

// Dodici tipi bloccati, dodici Elite, dodici flag: batti l'Elite Erba e apri
// l'Erba. Non "sblocca tutto": sblocca QUELLO.
#define TIPI_APERTI_SUBITO 6
#define TIPI_DA_APRIRE    12
// il primo Elite nella tabella degli allenatori (dopo i 12 sfidanti e l'asso)
#define PRIMO_ELITE       13
// il Buio, cioe' JUSTINA: e' sempre la prima che incontri
#define ELITE_BUIO         2

bool32 TipoSbloccato(u32 indiceTipo);
u16 SorteggiaElite(void);
void ProvaEliteInTesta(void);
void SbloccaTipoElite(void);
void SbloccaTipoPerNumero(u32 i);

#endif // GUARD_ELITE_H
