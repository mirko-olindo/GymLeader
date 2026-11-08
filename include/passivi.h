#ifndef GUARD_PASSIVI_H
#define GUARD_PASSIVI_H

// I BONUS PASSIVI — uno ogni cinque vittorie.
//
// Stanno tutti in VAR_PASSIVI, un bit per uno: si accumulano e non si
// perdono. Sono la spina dorsale della corsa — e' quello che fa la
// differenza fra la decima vittoria e la trentesima, molto piu' dei
// Pokemon che raccogli per strada.

#define PASSIVO_FURIA       (1 << 0)   // i tuoi colpi fanno di piu'
#define PASSIVO_CORAZZA     (1 << 1)   // i colpi che prendi fanno di meno
#define PASSIVO_VAMPIRISMO  (1 << 2)   // ti curi con i danni che infliggi
#define PASSIVO_FORTUNA     (1 << 3)   // colpisci a segno piu' spesso
#define PASSIVO_SLANCIO     (1 << 4)   // i tuoi Pokemon sono piu' veloci
#define QUANTI_PASSIVI      5

#define VITTORIE_PER_PASSIVO 5

bool32 HaPassivo(u32 quale);
void PrendiPassivo(u32 quale);
bool32 TempoDiPassivo(void);
const u8 *NomePassivo(u32 quale);
const u8 *DescrizionePassivo(u32 quale);
u32 uq4_12_BonusCapopalestra(u32 battlerAtk, u32 battlerDef);
bool32 ProvaVampirismo(u32 battlerAtk);

// lo staff: chi e', quanti sono, dove stanno, cosa ti dicono
u32 RitrattoStaff(u32 i);
u32 QuantoStaff(void);
void PreparaStaff(void);
u16 InfoProssimo(void);

#endif // GUARD_PASSIVI_H
