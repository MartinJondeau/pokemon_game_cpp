#ifndef MAITRE_H
#define MAITRE_H
#include <fstream>
#include <sstream>
#include "Entraineur.h"

class Maitre : public Entraineur {
    public:
    Maitre(string nom)
        : Entraineur(nom){}

    void AfficheMaitre(){
        cout << "Equipe du Maitre " << nom << " :" << endl;
        for (int i=0;i<equipe.size();i++) {
                equipe[i].Afficher();
        }
    }
    void chargerMaitre(const std::string& cheminCSV, map<string, Pokemon*>& pokemonsDisponibles) {
        std::ifstream fichier(cheminCSV);
        std::string ligne;

        if (!fichier.is_open()) {
            std::cerr << "Erreur ouverture du fichier: " << cheminCSV << std::endl;
            exit(1);
        }

        // Lire l'en-tête
        std::getline(fichier, ligne);

        // Lire la ligne du maître
        std::getline(fichier, ligne);
        std::stringstream ss(ligne);
        std::string champ;

        // Lire nom du maître
        std::getline(ss, champ, ',');

        while (std::getline(ss, champ, ',')) {
            if (pokemonsDisponibles.find(champ) != pokemonsDisponibles.end()) {
                this->AjoutPokemon(*pokemonsDisponibles[champ]);
            }
            else {
                std::cerr << "Erreur : Pokémon " << champ << " inconnu dans le pokedex." << std::endl;
            }
        }
    }
};

#endif