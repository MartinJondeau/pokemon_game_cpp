#ifndef Entraineur_h
#define Entraineur_h
#include <string>
#include <vector>
#include <iostream>
#include "Pokemon.h"
#include "Interagir.h"
using namespace std;

class Entraineur{
    protected:
    string nom;
    vector<Pokemon> equipe;

    public:
    Entraineur(string nom);
    void AjoutPokemon(Pokemon p);

    string getNom();
    vector<Pokemon>& getEquipe();
    void setEquipe(vector<Pokemon>& nouvelleEquipe);

    void interraction() const;

};





#endif