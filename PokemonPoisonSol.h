#ifndef POKEMONPOISONSOL_H
#define POKEMONPOISONSOL_H

#include "Pokemon.h"

class PokemonPoisonSol : public Pokemon {
public:
    PokemonPoisonSol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Poison", "Sol", hp, attaque, degat_attaque) {
        faiblesses["Sol"] = 2.0;
        faiblesses["Poison"] = 0.5;
        faiblesses["Eau"] = 2.0;
        faiblesses["Glace"]=2.0;
        faiblesses["Roche"] = 0.5;
    }
};

#endif