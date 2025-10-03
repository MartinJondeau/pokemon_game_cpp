#ifndef Pokemon_h
#define Pokemon_h
#include "Interagir.h"
#include <string>
#include <map>
using namespace std;

class Pokemon : public Interagir{
    protected:
    string nom;
    string type1;
    string type2;
    int* hp;
    string attaque;
    int degat_attaque;
    map<string, double> faiblesses;

    public:
    Pokemon(string nom,string type1,int* hp,string attaque,int degat_attaque);
    Pokemon(string nom,string type1,string type2,int* hp,string attaque,int degat_attaque);

    string getNom() const;
    void setNom(string nom);
    string getType1() const;
    string getType2()const;
    int getHp() const;
    void setHp(int hp);
    string getAttaque();
    int getDegat_attaque();
    void setDegat_attaque(int degat_attaque);
    
    void Afficher();

    double getMultiplicateur(string typeAttaque);
    void Attaquer(Pokemon& cible);
    void interraction() const;
};


#endif 
