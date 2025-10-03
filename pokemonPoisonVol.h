#ifndef POKEMONPOISONVOL_H
#define POKEMONPOISONVOL_H

#include "Pokemon.h"

class PokemonPoisonVol : public Pokemon {
public:
    PokemonPoisonVol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Poison", "Vol", hp, attaque, degat_attaque) {
        faiblesses["Sol"] = 2.0;
        faiblesses["Plante"] = 0.5;
        faiblesses["Poison"] = 0.5;
        faiblesses["Electrik"] = 2.0;
        faiblesses["Roche"] = 2.0;
        faiblesses["Glace"] = 2.0;
    }
};

#endif