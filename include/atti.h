#ifndef GUARD_ATTI_H
#define GUARD_ATTI_H

// I TRE ATTI
//
// Non sono tre giochi diversi: e' la stessa giornata, con chi bussa che
// cambia. Quello che cambia davvero e' il rischio.
//
//   I   IL CAPOPALESTRA  quattro sfidanti e un Elite. Perdere costa rispetto.
//   II  IL TITOLO        i capipalestra vengono a prenderti il posto, uno per
//                        giornata. Perdere contro uno di loro finisce la corsa.
//   III LA LEGA          bussano solo Elite e capipalestra. Ogni sconfitta e'
//                        l'ultima.
#define ATTO_PALESTRA  1
#define ATTO_TITOLO    2
#define ATTO_LEGA      3

u16 AttoCorrente(void);
u16 SorteggiaGiornata(void);
u16 SconfittaFatale(void);
u16 SegnaCapoBattuto(void);
u16 CapoDelGiorno(void);
u16 GiornataDiLega(void);
u16 QuantiSprite(void);
bool32 CapoGiaBattuto(u32 i);
void SegnaCapoPerNumero(u32 i);

#endif // GUARD_ATTI_H
