#ifndef GUARD_LEGGENDE_H
#define GUARD_LEGGENDE_H

// LE LEGGENDE: una spedizione per ogni leggendario.
// I dati (chi, dove, che prova) li scrive assets/tools/monta_leggende.py in
// include/leggende_dati.h. Qui solo la forma.

enum { PROVA_SCONTRO, PROVA_GUARDIANI, PROVA_INSEGUIMENTO, PROVA_COPPIA };
// Chi ti giudica: certi vengono solo a chi e' famoso, altri solo a chi si fa
// rispettare. Ma lo dice la voce: non si parte per niente.
enum { GIUDIZIO_NESSUNO, GIUDIZIO_FAMA, GIUDIZIO_RISPETTO };

struct Luogo
{
    const u8 *nome;
    u16 gruppo, numero;
    u8 arrivoX, arrivoY;
    u8 fuga1X, fuga1Y, fuga2X, fuga2Y;   // dove scappa chi scappa
    u8 mappaX, mappaY;                   // dove sta sulla mappa di Hoenn
};

struct Leggenda
{
    u16 specie, compagno, flag;
    u8 luogo, prova, giudizio;
    u16 soglia;
};

// per la schermata della voce (premio.c)
u32 SorteggiaVoci(u16 *specie, u32 quante);
void ScegliVoce(u32 specie);
const u8 *ProvaInBreve(u32 specie);
void TitoloDellaVoce(u32 specie, u8 *dest);
u32 LivelloDellaVoce(u32 specie);
bool32 LeggendaRegistrata(u32 specie);
u32 QuanteRegistrate(void);
u32 QuanteLeggendeInTutto(void);
u32 SpecieDellaLeggenda(u32 i);
bool32 LeggendaNumeroPresa(u32 i);
const u8 *LuogoDellaLeggenda(u32 i);
u32 IndiceDellaVoce(u32 specie);

// il registro resta fra una corsa e l'altra (torneo.c)
#define BYTE_REGISTRO 16
void ConservaRegistro(u8 *bit);
void RipristinaRegistro(const u8 *bit);

// la schermata della voce (voce.c)
void ApriVoci(void);
void PosizioneSullaMappa(u32 specie, s16 *x, s16 *y);

// specials
void PartiPerLaLeggenda(void);
u16 QualeProva(void);
u16 ProssimoNascondiglio(void);
void LottaGuardiani(void);
u16 GuardianiBattuti(void);
void LottaLeggenda(void);
u16 EsitoLeggenda(void);

#endif // GUARD_LEGGENDE_H
