#ifndef POKEMONDRAGON_H
#define POKEMONDRAGON_H

#include "Pokemon.h"

class PokemonDragon : public Pokemon {
public:
    PokemonDragon(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Dragon", "", hp, attaque, degat_attaque) {
        faiblesses["Glace"] = 2.0;
        faiblesses["Dragon"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Eau"] = 0.5;
        faiblesses["Plante"] = 0.5;
        faiblesses["Electrik"] = 0.5;
    }
};

#endif