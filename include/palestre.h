// Generato da monta_palestre.py — dove porta ogni tipo.
#ifndef GUARD_PALESTRE_H
#define GUARD_PALESTRE_H

// La postazione e' dove cominci la corsa; l'ingresso e' dove RIENTRI,
// per esempio tornando dal torneo. Non sono lo stesso posto apposta:
// la giornata la apre un trigger sulla postazione, e un trigger sotto
// i piedi di chi ci e' gia' fermo non scatta. Rientrare dalla porta e
// rimettersi al posto e' cio' che fa ricominciare.
struct PostoInPalestra { u16 gruppo, numero, x, y, ingressoX, ingressoY; };
static const struct PostoInPalestra sPalestreDelTipo[6] = {
    { MAP_GROUP(MAP_PALESTRA_FUOCO), MAP_NUM(MAP_PALESTRA_FUOCO), 11, 6, 11, 15 },
    { MAP_GROUP(MAP_PALESTRA_ACQUA), MAP_NUM(MAP_PALESTRA_ACQUA), 11, 6, 11, 15 },
    { MAP_GROUP(MAP_PALESTRA_ELETTRO), MAP_NUM(MAP_PALESTRA_ELETTRO), 11, 6, 11, 15 },
    { MAP_GROUP(MAP_PALESTRA_SPETTRO), MAP_NUM(MAP_PALESTRA_SPETTRO), 11, 6, 11, 15 },
    { MAP_GROUP(MAP_PALESTRA_ACCIAIO), MAP_NUM(MAP_PALESTRA_ACCIAIO), 11, 6, 11, 15 },
    { MAP_GROUP(MAP_PALESTRA_FOLLETTO), MAP_NUM(MAP_PALESTRA_FOLLETTO), 11, 6, 11, 15 },
};

#endif // GUARD_PALESTRE_H
