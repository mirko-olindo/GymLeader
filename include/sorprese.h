#ifndef GUARD_SORPRESE_H
#define GUARD_SORPRESE_H

// LE SORPRESE. Cosa sono sta in design/segreti.md: chi gioca non lo sa.

enum {
    SORPRESA_NIENTE,
    SORPRESA_NATALE,
    SORPRESA_CAPODANNO,
    SORPRESA_HALLOWEEN,
    SORPRESA_VENERDI17,
    SORPRESA_LUCCICANTE,
    SORPRESA_SPECCHIO,
    SORPRESA_AUTORE,
};

enum {
    INTERRUZIONE_NIENTE,
    INTERRUZIONE_AVVISTAMENTO,
    INTERRUZIONE_GIORNALISTA,
    INTERRUZIONE_AUTOGRAFO,
};

u16 SorpresaDelGiorno(void);
u16 QualeInterruzione(void);
void PreparaAvvistamento(void);
u16 EsitoSpecchio(void);
void NomiSegreti(void);
void RegaloDiHalloween(void);
void RegaloDellAutore(void);
bool32 TrainerESpecchio(u32 trainerNum);
u32 SquadraSpecchio(struct Pokemon *party);
s32 LivelliInPiuOggi(void);
bool32 PremioSempreCromatico(void);
u32 TettoInPiuOggi(void);

#endif // GUARD_SORPRESE_H
