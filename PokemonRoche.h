#ifndef POKEMONROCHE_H
#define POKEMONROCHE_H

#include "Pokemon.h"

class PokemonRoche : public Pokemon {
public:
    PokemonRoche(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Roche", "", hp, attaque, degat_attaque) {
        faiblesses["Eau"] = 2.0;
        faiblesses["Plante"] = 2.0;
        faiblesses["Sol"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Poison"] = 0.5;
        faiblesses["Vol"]=0.5;
    }
};

#endif