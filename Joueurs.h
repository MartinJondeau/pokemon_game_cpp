#ifndef JOUEURS_H
#define JOUEURS_H
#include <string>
using namespace std;
#include "Entraineur.h"
#include"Pokemon.h"
#include <algorithm>

class Joueurs : public Entraineur {
private:
    int badges;
    int win;
    int loose;
    vector<string> listeBadges;

public:
    Joueurs(string nom, int b, int w, int l)
        : Entraineur(nom),  badges(b), win(w), loose(l) {listeBadges = vector<string>();}
    
    int getBadges() const { return badges; }
    int getWins() const { return win; }
    int getLosses() const { return loose; }
    vector<string>& getListeBadges() {return listeBadges;}

    void setBadges(int b) { badges = b; }
    void setWins(int w) { win = w; }
    void setLosses(int l) { loose = l; }
    void setListeBadges(vector<string> listeb) {listeBadges=listeb;}
    
    void ajouterBadge() { this->badges+=1; }
    void ajouterWin() { this->win+=1; }
    void ajouterLoss() { this->loose+=1; }

    void Statistiques(){
        cout<<"\nBilan de "<<nom<<" :"<<endl;
        cout<<win<<" victoire(s)"<<endl;
        cout<<loose<<" defaite(s)"<<endl;
        cout<<badges<<" badges obtenus "<<endl;
        cout << "\nInventaire des badges : " <<endl;
        for(int i=0;i<listeBadges.size();i++)
        {
            cout << listeBadges[i] << endl;
        }
    }

    void swapEquipe(int i, int j) {
        if (i >= 0 && i < equipe.size() && j >= 0 && j < equipe.size()) {
            std::swap(equipe[i], equipe[j]);
        }
    }
    bool testBadge(string badge){
        bool test  =true;
        for(int i=0;i<listeBadges.size();i++){
            if (listeBadges[i]==badge){
                test=false;
            }
        }
        return test;
    }
    void choisirEquipeAllegro(map<string, Pokemon*>& pokemonsDisponibles, ALLEGRO_FONT* font, ALLEGRO_EVENT_QUEUE* queue, vector<Pokemon>& equipe) {
        const int NB_POKEMON_A_CHOISIR = 6;
        const int MARGIN = 10;
        const int TILE_WIDTH = 240;
        const int TILE_HEIGHT = 50;

        vector<string> nomsPokemon;
        for (const auto& pair : pokemonsDisponibles) {
            nomsPokemon.push_back(pair.first);
        }

        int nbColonnes = 6;
        int nbLignes = (nomsPokemon.size() + nbColonnes - 1) / nbColonnes;
        bool finChoix = false;

        while (!finChoix) {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_textf(font, al_map_rgb(255, 255, 255), 50, 10, 0,
                "Cliquez pour choisir %d Pokémon", NB_POKEMON_A_CHOISIR - (int)equipe.size());

            // Affichage des Pokémon
            for (int i = 0; i < nomsPokemon.size(); ++i) {
                int row = i / nbColonnes;
                int col = i % nbColonnes;
                int x = MARGIN + col * (TILE_WIDTH + MARGIN);
                int y = 50 + row * (TILE_HEIGHT + MARGIN);

                string nom = nomsPokemon[i];
                bool dejaChoisi = any_of(equipe.begin(), equipe.end(), [&](const Pokemon& p) { return p.getNom() == nom; });

                ALLEGRO_COLOR color = dejaChoisi ? al_map_rgb(128, 128, 128) : al_map_rgb(255, 255, 0);
                al_draw_filled_rectangle(x, y, x + TILE_WIDTH, y + TILE_HEIGHT, color);
                al_draw_text(font, al_map_rgb(0, 0, 0), x + 10, y + 10, 0, nom.c_str());
            }

            // Bouton Valider
            int validerX = 50;
            int validerY = 70 + nbLignes * (TILE_HEIGHT + MARGIN);
            al_draw_filled_rectangle(validerX, validerY, validerX + 190, validerY + 50, al_map_rgb(0, 255, 0));
            al_draw_text(font, al_map_rgb(0, 0, 0), validerX + 25, validerY + 10, 0, "Valider");

            al_flip_display();

            ALLEGRO_EVENT ev;
            al_wait_for_event(queue, &ev);

            if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
                int mx = ev.mouse.x;
                int my = ev.mouse.y;

                // Vérifie clic sur bouton Valider
                if (mx >= validerX && mx <= validerX + 190 && my >= validerY && my <= validerY + 50) {
                    if (equipe.size() == NB_POKEMON_A_CHOISIR) {
                        finChoix = true;
                        
                        continue;
                    }
                }

                // Vérifie clic sur un Pokémon
                for (int i = 0; i < nomsPokemon.size(); ++i) {
                    int row = i / nbColonnes;
                    int col = i % nbColonnes;
                    int x = MARGIN + col * (TILE_WIDTH + MARGIN);
                    int y = 50 + row * (TILE_HEIGHT + MARGIN);

                    if (mx >= x && mx <= x + TILE_WIDTH && my >= y && my <= y + TILE_HEIGHT) {
                        string nom = nomsPokemon[i];
                        bool dejaChoisi = any_of(equipe.begin(), equipe.end(), [&](const Pokemon& p) { return p.getNom() == nom; });
                        if (!dejaChoisi && equipe.size() < NB_POKEMON_A_CHOISIR) {
                            equipe.push_back(*pokemonsDisponibles[nom]);
                            equipe.back().interraction();
                        }
                    }
                }
            }
            else if (ev.type == ALLEGRO_EVENT_KEY_DOWN && ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                equipe.clear();
                finChoix = true;
            }
        }
    }
};

#endif