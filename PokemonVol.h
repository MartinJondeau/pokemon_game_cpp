#ifndef POKEMONVOL_H
#define POKEMONVOL_H

#include "Pokemon.h"

class PokemonVol : public Pokemon {
public:
    PokemonVol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Vol", "", hp, attaque, degat_attaque) {
        faiblesses["Electrik"] = 2.0;
        faiblesses["Roche"] = 2.0;
        faiblesses["Glace"] = 2.0;
        faiblesses["Plante"] = 0.5;
    }
};

#endif