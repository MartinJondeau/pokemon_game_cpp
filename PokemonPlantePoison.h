#ifndef POKEMONPLANTEPOISON_H
#define POKEMONPLANTEPOISON_H

#include "Pokemon.h"

class PokemonPlantePoison : public Pokemon {
public:
    PokemonPlantePoison(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Plante", "Poison", hp, attaque, degat_attaque) {
        faiblesses["Feu"] = 2.0; 
        faiblesses["Roche"] = 0.5;
        faiblesses["Vol"] = 2.0; 
        faiblesses["Glace"] = 2.0; 
        faiblesses["Eau"] = 0.5;     
    }
};

#endif