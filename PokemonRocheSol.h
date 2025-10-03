#ifndef POKEMONROCHESOL_H
#define POKEMONROCHESOL_H

#include "Pokemon.h"

class PokemonRocheSol : public Pokemon {
public:
    PokemonRocheSol(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Roche", "Sol", hp, attaque, degat_attaque) {
        faiblesses["Eau"] = 2.0;
        faiblesses["Plante"] = 2.0;
        faiblesses["Sol"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Poison"] = 0.5;
        faiblesses["Vol"]=0.5;
        faiblesses["Glace"]=2.0;
        faiblesses["Roche"] = 0.5;
    }
};

#endif