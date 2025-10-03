#ifndef POKEMONPOISON_H
#define POKEMONPOISON_H

#include "Pokemon.h"

class PokemonPoison : public Pokemon {
public:
    PokemonPoison(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Poison", "", hp, attaque, degat_attaque) {
        faiblesses["Sol"] = 2.0;
        faiblesses["Plante"] = 0.5;
        faiblesses["Poison"] = 0.5;
    }
};

#endif