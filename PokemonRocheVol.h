#ifndef POKEMONROCHEVOL_H
#define POKEMONROCHEVOL_H

#include "Pokemon.h"

class PokemonRocheVol : public Pokemon {
public:
    PokemonRocheVol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Roche", "Vol", hp, attaque, degat_attaque) {
        faiblesses["Eau"] = 2.0;
        faiblesses["Sol"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Poison"] = 0.5;
        faiblesses["Vol"]=0.5;
        faiblesses["Electrik"] = 2.0;
        faiblesses["Roche"] = 2.0;
        faiblesses["Glace"] = 2.0;
    }
};

#endif