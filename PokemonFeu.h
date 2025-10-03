#ifndef POKEMONFEU_H
#define POKEMONFEU_H

#include "Pokemon.h"

class PokemonFeu : public Pokemon {
public:
    PokemonFeu(string nom, int* hp, string attaque, int degat_attaque)
        : Pokemon(nom, "Feu", "", hp, attaque, degat_attaque) {
        faiblesses["Eau"] = 2.0;
        faiblesses["Roche"] = 2.0;
        faiblesses["Sol"] = 2.0;
        faiblesses["Plante"] = 0.5;
        faiblesses["Glace"]=0.5;
    }
};

#endif