// Generato da monta_palestre.py — dove porta ogni tipo.
#ifndef GUARD_PALESTRE_H
#define GUARD_PALESTRE_H

// La postazione e' dove cominci la corsa; l'ingresso e' dove RIENTRI,
// per esempio tornando dal torneo. Non sono lo stesso posto apposta:
// la giornata la apre un trigger sulla postazione, e un trigger sotto
// i piedi di chi ci e' gia' fermo non scatta. Rientrare dalla porta e
// rimettersi al posto e' cio' che fa ricominciare.
struct PostoInPalestra { u16 gruppo, numero, x, y, ingressoX, ingressoY; };
static const struct PostoInPalestra sPalestreDelTipo[18] = {
    { MAP_GROUP(MAP_PALESTRA_FUOCO), MAP_NUM(MAP_PALESTRA_FUOCO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_ACQUA), MAP_NUM(MAP_PALESTRA_ACQUA), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_ELETTRO), MAP_NUM(MAP_PALESTRA_ELETTRO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_SPETTRO), MAP_NUM(MAP_PALESTRA_SPETTRO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_ACCIAIO), MAP_NUM(MAP_PALESTRA_ACCIAIO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_FOLLETTO), MAP_NUM(MAP_PALESTRA_FOLLETTO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_ERBA), MAP_NUM(MAP_PALESTRA_ERBA), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_PSICO), MAP_NUM(MAP_PALESTRA_PSICO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_BUIO), MAP_NUM(MAP_PALESTRA_BUIO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_DRAGO), MAP_NUM(MAP_PALESTRA_DRAGO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_LOTTA), MAP_NUM(MAP_PALESTRA_LOTTA), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_VOLANTE), MAP_NUM(MAP_PALESTRA_VOLANTE), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_TERRA), MAP_NUM(MAP_PALESTRA_TERRA), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_ROCCIA), MAP_NUM(MAP_PALESTRA_ROCCIA), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_COLEOTTERO), MAP_NUM(MAP_PALESTRA_COLEOTTERO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_VELENO), MAP_NUM(MAP_PALESTRA_VELENO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_GHIACCIO), MAP_NUM(MAP_PALESTRA_GHIACCIO), 8, 3, 8, 14 },
    { MAP_GROUP(MAP_PALESTRA_NORMALE), MAP_NUM(MAP_PALESTRA_NORMALE), 8, 3, 8, 14 },
};

#endif // GUARD_PALESTRE_H
