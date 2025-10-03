#ifndef POKEMONPLANTE_H
#define POKEMONPLANTE_H

#include "Pokemon.h"

class PokemonPlante : public Pokemon {
public:
    PokemonPlante(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Plante", "", hp, attaque, degat_attaque) {
        faiblesses["Feu"] = 2.0;
        faiblesses["Poison"] = 2.0;
        faiblesses["Glace"]=2.0;
        faiblesses["Vol"]=2.0;
        faiblesses["Sol"] = 0.5;
        faiblesses["Eau"] = 0.5;
        faiblesses["Roche"] = 0.5;
    }
};

#endif