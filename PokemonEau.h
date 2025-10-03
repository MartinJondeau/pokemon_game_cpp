#ifndef POKEMONEAU_H
#define POKEMONEAU_H

#include "Pokemon.h"

class PokemonEau : public Pokemon {
public:
    PokemonEau(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Eau", "", hp, attaque, degat_attaque) {
        faiblesses["Plante"] = 2.0;
        faiblesses["Electrik"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Eau"] = 0.5;
        faiblesses["Glace"]=0.5;
    }
};

#endif