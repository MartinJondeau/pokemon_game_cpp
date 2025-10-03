#ifndef POKEMONROCHEEAU_H
#define POKEMONROCHEEAU_H

#include "Pokemon.h"

class PokemonRocheEau : public Pokemon {
public:
    PokemonRocheEau(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Roche", "Eau", hp, attaque, degat_attaque) {
        faiblesses["Plante"] = 2.0;
        faiblesses["Sol"] = 2.0;
        faiblesses["Feu"] = 0.5;
        faiblesses["Poison"] = 0.5;
        faiblesses["Vol"]=0.5;
        faiblesses["Electrik"] = 2.0;
        faiblesses["Glace"]=0.5;
    }
};

#endif