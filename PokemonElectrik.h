#ifndef POKEMONELECTRIK_H
#define POKEMONELECTRIK_H

#include "Pokemon.h"

class PokemonElectrik : public Pokemon {
public:
    PokemonElectrik(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Electrik", "", hp, attaque, degat_attaque) {
        faiblesses["Vol"] = 0.5;
        faiblesses["Electrik"] = 0.5;
        faiblesses["Sol"] = 2.0;
    }
    
};

#endif