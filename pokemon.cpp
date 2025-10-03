using namespace std;
#include "Pokemon.h"
#include <iostream>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <sstream>

Pokemon::Pokemon(string nom,string type1,string type2,int* hp,string attaque,int degat_attaque){
    this->nom=nom;
    this->type1=type1;
    this->type2=type2;
    this->hp=hp;
    this->attaque=attaque;
    this->degat_attaque=degat_attaque;

}

Pokemon::Pokemon(string nom,string type1,int* hp,string attaque,int degat_attaque){
    this->nom=nom;
    this->type1=type1;
    this->hp=hp;
    this->attaque=attaque;
    this->degat_attaque=degat_attaque;
}

string Pokemon::getNom() const {return nom;}
void Pokemon::setNom(string nom){this->nom=nom;}
string Pokemon::getType1()const{return type1;}
string Pokemon::getType2() const {return type2;}
int Pokemon::getHp() const{return *hp;}
void Pokemon::setHp(int newhp){*hp=newhp;}
string Pokemon::getAttaque(){return attaque;}
int Pokemon::getDegat_attaque(){return degat_attaque;}
void Pokemon::setDegat_attaque(int degat_attaque){this->degat_attaque=degat_attaque;}

void Pokemon::interraction() const {
    cout << nom<<" : Je suis pret a combattre !!" << endl;
}
double Pokemon::getMultiplicateur(string typeAttaque) {
    return (faiblesses.find(typeAttaque) != faiblesses.end()) ? faiblesses[typeAttaque] : 1.0;
}

void Pokemon::Afficher() {
    cout << nom << " | Type : " << type1 << (type2 != "" ? "/" + type2 : "") << " | HP : " << *hp << endl;
}

void Pokemon::Attaquer(Pokemon& cible) {
    cout<<this->nom<<" attaque "<<cible.getNom()<<" avec "<<this->attaque<<endl;
    double mult = cible.getMultiplicateur(type1);
    if (!type2.empty()){
            mult *= cible.getMultiplicateur(type2);
    }
    int degats = degat_attaque * mult;
    cible.setHp(max(0, cible.getHp() - degats));
    cout << cible.getNom()<< " subit " <<degats<< " degats (x" << mult << ") et a "<<cible.getHp()<< " HP restants.\n"<<endl;
}


