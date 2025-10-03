#ifndef POKEMONGLACEVOL_H
#define POKEMONGLACEVOL_H

#include "Pokemon.h"

class PokemonGlaceVol : public Pokemon {
public:
    PokemonGlaceVol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Glace", "Vol", hp, attaque, degat_attaque) {
        faiblesses["Feu"] = 2.0;
        faiblesses["Roche"] = 2.0;
        faiblesses["Electrik"] = 2.0;
        faiblesses["Plante"] = 0.5;
    }
};

#endif