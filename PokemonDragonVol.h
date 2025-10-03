#ifndef POKEMONDRAGONVOL_H
#define POKEMONDRAGONVOL_H

#include "Pokemon.h"

class PokemonDragonVol : public Pokemon {
public:
    PokemonDragonVol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Dragon", "Vol", hp, attaque, degat_attaque) {
        faiblesses["Glace"] = 2.0;
        faiblesses["Dragon"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Eau"] = 0.5;
        faiblesses["Plante"] = 0.5;
        faiblesses["Roche"] = 2.0;
    }
};

#endif