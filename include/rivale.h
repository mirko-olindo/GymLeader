#ifndef GUARD_RIVALE_H
#define GUARD_RIVALE_H

// IL RIVALE: un capopalestra nuovo come te, aperto lo stesso giorno, di un
// tipo che batte il tuo. La sua fama cresce da sola; ogni tanto viene a
// sfidarti. Vedi src/rivale.c.

#define RIVALE_OGNI   5     // ogni quanti giorni bussa
#define RIVALE_DAL    3     // il primo giorno in cui puo' bussare

u16 OggiRivale(void);
u16 EsitoRivale(void);
u32 SquadraRivale(u16 *specie, s32 *bonus);
void DescriviRivale(u8 *dest);
bool32 TrainerERivale(u32 trainerNum);
const u8 *NomeTipoPalestra(u32 tipo);

#endif // GUARD_RIVALE_H
