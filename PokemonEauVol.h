#ifndef POKEMONEAUVOL_H
#define POKEMONEAUVOL_H

#include "Pokemon.h"

class PokemonEauVol : public Pokemon {
public:
    PokemonEauVol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Eau", "Vol", hp, attaque, degat_attaque) {
        faiblesses["Electrik"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Eau"] = 0.5;
        faiblesses["Roche"] = 2.0;
    }
};

#endif