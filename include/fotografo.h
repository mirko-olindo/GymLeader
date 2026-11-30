#ifndef GUARD_FOTOGRAFO_H
#define GUARD_FOTOGRAFO_H

// la partita giocata da sola e fotografata (src/fotografo.c)
bool32 FotografoAcceso(void);
u32 FotografoScena(void);
u16 FotografoTasti(void);
void FotografoAnomalia(const char *file, int riga, const void *dove);

#endif // GUARD_FOTOGRAFO_H
