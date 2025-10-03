#ifndef LEADERS_H
#define LEADERS_H
#include <string>
#include <fstream>
#include <sstream>
#include "Entraineur.h"

class Leaders : public Entraineur {
    private:
    string gymnase;
    string badge;
    public:
    Leaders(string nom, string gym,string b)
        : Entraineur(nom),  gymnase(gym), badge(b) {}
    string getGymnase() const {
        return gymnase;
    }
    void setGymnase(const string& gym) {
        gymnase = gym;
    }
    string getBadge() const {
        return badge;
    }
    void setBadge(const string& b) {
        badge = b;
    }
    void AfficheLeader(){
        cout << "Equipe de " << nom << ", Leader du Gymnase : " <<gymnase<< endl;
        for (int i=0;i<equipe.size();i++) {
                equipe[i].Afficher();
        }
    }
    void chargerLeader(const std::string& cheminCSV, std::map<std::string, Pokemon*>& pokemonsDisponibles) {
        std::ifstream fichier(cheminCSV);
        std::string ligne;

        if (!fichier.is_open()) {
            std::cerr << "Erreur : impossible d'ouvrir le fichier " << cheminCSV << std::endl;
            exit(1);
        }

        std::getline(fichier, ligne); // Ignorer l'en-tête
        std::getline(fichier, ligne); // Lire la ligne contenant le leader et ses Pokémon

        std::stringstream ss(ligne);
        std::string champ;

        // Lire le nom du leader
        std::getline(ss, champ, ',');      


        while (std::getline(ss, champ, ',')) {
            if (pokemonsDisponibles.count(champ)) {
                this->AjoutPokemon(*pokemonsDisponibles[champ]);
            }
            else {
                std::cerr << "Pokémon inconnu : " << champ << std::endl;
            }
        }
    }

};


#endif