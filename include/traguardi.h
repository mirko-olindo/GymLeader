#ifndef GUARD_TRAGUARDI_H
#define GUARD_TRAGUARDI_H

// I TRAGUARDI: il motore della corsa, a numeri chiari (src/traguardi.c).
#define TORNEO_VITTORIE   10    // per l'invito al torneo...
#define TORNEO_ELITE       2    // ...e quanti Elite battuti
#define ELITE_PER_LEGGENDA 2    // ogni due Elite, una spedizione in regalo

enum {
    TRAGUARDO_NIENTE,
    TRAGUARDO_FAMA_1,       // fama 50: uno strumento raro
    TRAGUARDO_FAMA_2,       // fama 150: premio raro, il primo cromatico
    TRAGUARDO_FAMA_3,       // fama 300: spedizione per un leggendario
    TRAGUARDO_LEGGENDA,     // ogni 2 Elite: spedizione per un leggendario
};

void EliteBattutoInCorsa(void);
bool32 InvitoAlTorneo(void);
u16 TraguardoDelGiorno(void);
void ObiettivoDelGiorno(void);
void ScriviObiettivo(u8 *dest);
u16 GiocatoreQui(void);
void NumeriDelTorneo(void);
void TraguardoFama1NonRitirato(void);

#endif // GUARD_TRAGUARDI_H
