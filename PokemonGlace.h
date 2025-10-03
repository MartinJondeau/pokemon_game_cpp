#ifndef POKEMONGLACE_H
#define POKEMONGLACE_H

#include "Pokemon.h"

class PokemonGlace : public Pokemon {
public:
    PokemonGlace(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Glace", "", hp, attaque, degat_attaque) {
        faiblesses["Feu"] = 2.0;
        faiblesses["Roche"] = 2.0;
        faiblesses["Glace"] = 0.5;
    }
};

#endif