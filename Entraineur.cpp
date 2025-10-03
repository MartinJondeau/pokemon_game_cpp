using namespace std;
#include "Entraineur.h"
#include <iostream>

Entraineur::Entraineur(string nom){
    this->nom=nom;
}

void Entraineur::AjoutPokemon(Pokemon p) {
    vector<string> tabType;
    if (equipe.size() < 6) {
        equipe.push_back(p);
        
    } else {
        cout << "Impossible d ajouter " << p.getNom() << " : l equipe est deja pleine (6 max) !" << endl;
    }
}
string Entraineur::getNom() {
    return nom;
}

vector<Pokemon>& Entraineur::getEquipe() {
    return equipe;
}
void Entraineur::setEquipe(vector<Pokemon>& nouvelleEquipe) {
    equipe = nouvelleEquipe;
}
void Entraineur::interraction() const {
    cout << nom << " : Tu m'as deja battu..." << endl;
}

