#ifndef POKEMONSOL_H
#define POKEMONSOL_H

#include "Pokemon.h"

class PokemonSol : public Pokemon {
public:
    PokemonSol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Sol", "", hp, attaque, degat_attaque) {
        faiblesses["Eau"] = 2.0;
        faiblesses["Plante"] = 2.0;
        faiblesses["Glace"]=2.0;
        faiblesses["Poison"] = 0.5;
        faiblesses["Roche"] = 0.5;
    }
};

#endif