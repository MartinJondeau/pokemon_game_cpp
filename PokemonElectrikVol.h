#ifndef POKEMONELECTRIKVOL_H
#define POKEMONELECTRIKVOL_H

#include "Pokemon.h"

class PokemonElectrikVol : public Pokemon {
public:
    PokemonElectrikVol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Electrik", "Vol", hp, attaque, degat_attaque) {
        faiblesses["Vol"] = 0.5;
        faiblesses["Sol"] = 2.0;
        faiblesses["Roche"] = 2.0;
        faiblesses["Glace"] = 2.0;
        faiblesses["Plante"] = 0.5;
    }
};

#endif