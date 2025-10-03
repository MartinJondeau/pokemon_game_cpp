#ifndef POKEMONFEUVOL_H
#define POKEMONFEUVOL_H

#include "Pokemon.h"

class PokemonFeuVol : public Pokemon {
public:
    PokemonFeuVol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Feu", "Vol", hp, attaque, degat_attaque) {
        faiblesses["Eau"] = 2.0;
        faiblesses["Roche"] = 2.0;
        faiblesses["Sol"] = 2.0;
        faiblesses["Plante"] = 0.5;
        faiblesses["Electrik"] = 2.0;
    }
};

#endif