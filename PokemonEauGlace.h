#ifndef POKEMONEAUGLACE_H
#define POKEMONEAUGLACE_H

#include "Pokemon.h"

class PokemonEauGlace : public Pokemon {
public:
    PokemonEauGlace(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Eau", "Glace", hp, attaque, degat_attaque) {
        faiblesses["Plante"] = 2.0;
        faiblesses["Electrik"] = 2.0;
        faiblesses["Eau"] = 0.5;
        faiblesses["Glace"]=0.5;
        faiblesses["Roche"] = 2.0;
    }
};

#endif