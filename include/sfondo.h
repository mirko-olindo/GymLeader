#ifndef GUARD_SFONDO_H
#define GUARD_SFONDO_H

// GLI SFONDI delle nostre schermate (assets/tools/sfondi.py).
// Stanno sullo strato 1, dietro il testo: tessere da charBase 2, mappa 30,
// tavolozza 14. Chi li usa mette SFONDO_BG_TEMPLATE fra i suoi strati.
enum { SFONDO_BACHECA, SFONDO_PREMI, SFONDO_SCHEDA, SFONDO_CREAZIONE };

#define SFONDO_BG_TEMPLATE \
    { .bg = 1, .charBaseIndex = 2, .mapBaseIndex = 30, .priority = 3 }

void CaricaSfondo(u32 quale);

#endif // GUARD_SFONDO_H
