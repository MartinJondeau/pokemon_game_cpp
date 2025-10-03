#ifndef POKEMONEAUPOISON_H
#define POKEMONEAUPOISON_H

#include "Pokemon.h"

class PokemonEauPoison : public Pokemon {
public:
    PokemonEauPoison(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Eau", "Poison", hp, attaque, degat_attaque) {
        faiblesses["Electrik"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Eau"] = 0.5;
        faiblesses["Glace"]=0.5;
        faiblesses["Sol"] = 2.0;
        faiblesses["Poison"] = 0.5;
    }
};

#endif