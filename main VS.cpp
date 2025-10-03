#include "main.h"
#include <iostream>
#include <sstream>
#include <vector>
#include "Pokemon.h" 
#include "PokemonPlantePoison.h"
#include "PokemonSol.h"
#include "PokemonFeu.h"
#include "PokemonEau.h"
#include "PokemonDragon.h"
#include "PokemonElectrik.h"
#include "PokemonGlace.h"
#include "PokemonPlante.h"
#include "PokemonPoison.h"
#include "PokemonRoche.h"
#include "PokemonVol.h"
#include "PokemonDragonVol.h"
#include "PokemonEauGlace.h"
#include "PokemonEauPoison.h"
#include "PokemonEauVol.h"
#include "PokemonElectrikVol.h"
#include "PokemonFeuVol.h"
#include "PokemonGlaceVol.h"
#include "PokemonPoisonSol.h"
#include "PokemonPoisonVol.h"
#include "PokemonRocheEau.h"
#include "PokemonRocheSol.h"
#include "PokemonRocheVol.h"
#include "Joueurs.h"
#include "Leaders.h"
#include "Entraineur.h"
#include "Maitre.h"
#include <iomanip>
#include <unordered_map>


const int WIDTH = 1536;
const int HEIGHT = 1024;

enum MenuOption { PROFIL, COMBATTRE,CHANGER_EQUIPE, QUITTER };
enum GymChoice { GYM1, GYM2, GYM3, GYM4, GYM5, MASTER, RETOUR };

MenuOption detectClick(int x, int y) {
    if (y > 100 && y < 150) return PROFIL;
    if (y > 200 && y < 250) return COMBATTRE;
    if (y > 300 && y < 350) return CHANGER_EQUIPE;
    if (y > 400 && y < 450) return QUITTER;
    return QUITTER;
}

GymChoice detectClickGym(int x, int y) {
    if (y > 100 && y < 150) return GYM1;
    if (y > 160 && y < 210) return GYM2;
    if (y > 220 && y < 270) return GYM3;
    if (y > 280 && y < 330) return GYM4;
    if (y > 340 && y < 390) return GYM5;
    if (y > 400 && y < 450) return MASTER;
    if (y > 460 && y < 500) return RETOUR;
    return RETOUR;
}

void drawTextWithOutline(ALLEGRO_FONT* font, const char* text, int x, int y, ALLEGRO_COLOR color, ALLEGRO_COLOR outlineColor) {
    const int offset = 3; // taille du contour

    // Dessiner le contour en 8 directions
    al_draw_text(font, outlineColor, x - offset, y - offset, 0, text);
    al_draw_text(font, outlineColor, x, y - offset, 0, text);
    al_draw_text(font, outlineColor, x + offset, y - offset, 0, text);
    al_draw_text(font, outlineColor, x - offset, y, 0, text);
    al_draw_text(font, outlineColor, x + offset, y, 0, text);
    al_draw_text(font, outlineColor, x - offset, y + offset, 0, text);
    al_draw_text(font, outlineColor, x, y + offset, 0, text);
    al_draw_text(font, outlineColor, x + offset, y + offset, 0, text);

    // Dessiner le texte principal
    al_draw_text(font, color, x, y, 0, text);
}

void drawMenu(ALLEGRO_FONT* font) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    ALLEGRO_BITMAP* menu = al_load_bitmap("image/menu.png");
    al_draw_bitmap(menu, 0, 0, 0);
    al_draw_text(font, al_map_rgb(0, 0,0), 100, 100, 0, "1. Mon profil");
    al_draw_text(font, al_map_rgb(0, 0, 0), 100, 200, 0, "2. Combattre");
    al_draw_text(font, al_map_rgb(0, 0, 0), 100, 300, 0, "3. Changer l ordre");
    al_draw_text(font, al_map_rgb(0, 0, 0), 100, 400, 0, "0. Quitter");
    al_flip_display();
}

void drawProfil(Joueurs& j1, ALLEGRO_FONT* font) {
    std::stringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf();  // sauvegarder le buffer actuel de cout
    std::cout.rdbuf(buffer.rdbuf());              // rediriger cout vers le stringstream
    j1.Statistiques();                            // s'écrit dans buffer

    std::cout.rdbuf(oldCout);
    al_clear_to_color(al_map_rgb(0, 0, 0));
    const int IMAGE_SIZE = 120;
    const int MARGIN = 120;
    const std::vector<Pokemon>& equipe = j1.getEquipe();

    for (size_t i = 0; i < equipe.size(); ++i) {
        const Pokemon& p = equipe[i];
        std::string nom = p.getNom();
        std::string type1 = p.getType1();
        std::string type2 = p.getType2();
        std::string types = type1 + (type2 != "" ? "/" + type2 : "");
        std::string hp = "HP : " + std::to_string(p.getHp());

        std::string chemin = "image/" + nom + ".png";

        ALLEGRO_BITMAP* image = al_load_bitmap(chemin.c_str());
        int x = MARGIN + i * (IMAGE_SIZE + MARGIN);
        int y = 50;

        if (image) {
            al_draw_scaled_bitmap(image, 0, 0, al_get_bitmap_width(image), al_get_bitmap_height(image),
                x, y, IMAGE_SIZE, IMAGE_SIZE, 0);
            al_destroy_bitmap(image);
        }
        else {
            al_draw_filled_rectangle(x, y, x + IMAGE_SIZE, y + IMAGE_SIZE, al_map_rgb(255, 0, 0));
        }

        // Centrage du texte sous chaque image
        int centerX = x + IMAGE_SIZE / 2;
        int lineSpacing = 28;

        al_draw_text(font, al_map_rgb(255, 255, 255), centerX, y + IMAGE_SIZE + 10, ALLEGRO_ALIGN_CENTER, nom.c_str());
        al_draw_text(font, al_map_rgb(200, 200, 200), centerX, y + IMAGE_SIZE + 10 + lineSpacing, ALLEGRO_ALIGN_CENTER, types.c_str());
        al_draw_text(font, al_map_rgb(200, 200, 200), centerX, y + IMAGE_SIZE + 10 + 2 * lineSpacing, ALLEGRO_ALIGN_CENTER, hp.c_str());
    }
    al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 100, 350, 1000, 30, 0, buffer.str().c_str());
    al_draw_text(font, al_map_rgb(255, 255, 255), 100, 800, 0, "Cliquez pour revenir au menu...");
    al_flip_display();
}

void drawChangerEquipe(Joueurs& j1, ALLEGRO_FONT* font) {
    int selection1 = -1, selection2 = -1;
    bool done = false;

    while (!done) {
        al_clear_to_color(al_map_rgb(0, 0, 0));
        const int IMAGE_SIZE = 120;
        const int MARGIN = 110;
        const std::vector<Pokemon>& equipe = j1.getEquipe();

        // Affichage des Pokémon
        for (int i = 0; i < equipe.size(); ++i) {
            std::string nom = equipe[i].getNom();
            std::string chemin = "image/" + nom + ".png";

            ALLEGRO_BITMAP* image = al_load_bitmap(chemin.c_str());
            int x = MARGIN + i * (IMAGE_SIZE + MARGIN);
            int y = 50;

            if (image) {
                al_draw_scaled_bitmap(image, 0, 0, al_get_bitmap_width(image), al_get_bitmap_height(image),
                    x, y, IMAGE_SIZE, IMAGE_SIZE, 0);
                al_destroy_bitmap(image);
            }
            else {
                al_draw_filled_rectangle(x, y, x + IMAGE_SIZE, y + IMAGE_SIZE, al_map_rgb(255, 0, 0));
            }

            // Affichage du nom et de l'indice
            std::string label = nom;
            al_draw_text(font, al_map_rgb(255, 255, 255), x, y + IMAGE_SIZE + 5, 0, label.c_str());

            if ((int)i == selection1) {
                al_draw_text(font, al_map_rgb(0, 255, 0), x, y + IMAGE_SIZE + 30, 0, "Sélectionné");
            }
        }

        al_draw_text(font, al_map_rgb(255, 255, 255), 100, 700, 0, "Cliquez sur 2 Pokémon à intervertir. Cliquez ailleurs pour revenir au menu.");
        al_flip_display();

        // Attente d'un clic
        ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
        al_register_event_source(queue, al_get_mouse_event_source());

        ALLEGRO_EVENT ev;
        al_wait_for_event(queue, &ev);

        if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            int mx = ev.mouse.x;
            int my = ev.mouse.y;

            bool clickedOnPokemon = false;

            for (int i = 0; i < equipe.size(); ++i) {
                int x = MARGIN + i * (IMAGE_SIZE + MARGIN);
                int y = 50;

                if (mx >= x && mx <= x + IMAGE_SIZE && my >= y && my <= y + IMAGE_SIZE) {
                    clickedOnPokemon = true;
                    if (selection1 == -1) {
                        selection1 = i;
                    }
                    else {
                        selection2 = i;
                        j1.swapEquipe(selection1, selection2);
                        selection1 = -1;
                        selection2 = -1;
                        break;
                    }
                }
            }
            if (!clickedOnPokemon) {
                done = true;  // clic en dehors : retour au menu
            }
        }
    }
}

void drawGyms(ALLEGRO_FONT* font) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_text(font, al_map_rgb(255, 255, 255), 100, 100, 0, "1. Gymnase Joliberges");
    al_draw_text(font, al_map_rgb(255, 255, 255), 100, 160, 0, "2. Gymnase Verchamps");
    al_draw_text(font, al_map_rgb(255, 255, 255), 100, 220, 0, "3. Gymnase Rivamar");
    al_draw_text(font, al_map_rgb(255, 255, 255), 100, 280, 0, "4. Gymnase Vestigion");
    al_draw_text(font, al_map_rgb(255, 255, 255), 100, 340, 0, "5. Gymnase Charbourg");
    al_draw_text(font, al_map_rgb(255, 255, 255), 100, 400, 0, "5. Grand Maitre");
    al_draw_text(font, al_map_rgb(255, 255, 255), 100, 460, 0, "0. Retour");
    al_flip_display();
}

bool drawCombatM(Joueurs& A, Maitre& B, ALLEGRO_FONT* font, ALLEGRO_EVENT_QUEUE* queue) {
    al_init_image_addon();
    ALLEGRO_BITMAP* combatBG = al_load_bitmap("image/combat.png");
    
    bool win = false;
    int i = 0; // index de l'équipe du joueur
    int j = 0; // index de l'équipe du maitre
    int tabHpA[6];
    int tabHpB[6];
    for (int i = 0; i < 6; i++) {
        tabHpA[i] = A.getEquipe()[i].getHp();
    }
    for (int i = 0; i < 6; i++) {
        tabHpB[i] = B.getEquipe()[i].getHp();
    }
    bool inCombat = true;
    ALLEGRO_EVENT ev;
    std::stringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf();
    al_clear_to_color(al_map_rgb(0, 0, 0));
    
    while (true) {
        al_draw_bitmap(combatBG, 0, 0, 0);
        std::string JoueurPath = "image/" + A.getEquipe()[i].getNom() + ".png";
        ALLEGRO_BITMAP* Joueur = al_load_bitmap(JoueurPath.c_str());

        std::string MaitrePath = "image/" + B.getEquipe()[j].getNom() + ".png";
        ALLEGRO_BITMAP* Maitre = al_load_bitmap(MaitrePath.c_str());

        // Vérifie les chargements
        if (!Joueur || !Maitre) {
            std::cerr << "Erreur : pas d'image pour " << A.getEquipe()[i].getNom()
                << " ou " << B.getEquipe()[j].getNom() << std::endl;
        }
        else {
            al_draw_scaled_bitmap(Joueur, 0, 0,
                al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
                200, 600, 350, 350, 0);  // Joueur (à gauche)

            al_draw_scaled_bitmap(Maitre, 0, 0,
                al_get_bitmap_width(Maitre), al_get_bitmap_height(Maitre),
                950, 300, 350, 350, 0); // Maitre (à droite)
        }
        std::cout.rdbuf(buffer.rdbuf());


        //Joueur
        A.getEquipe()[i].Attaquer(B.getEquipe()[j]);

        if (B.getEquipe()[j].getHp() <= 0) {
            B.getEquipe()[j].setHp(tabHpB[j]);
            if (j < 5) {
                buffer << B.getEquipe()[j].getNom() << " est KO. "
                    << B.getEquipe()[j + 1].getNom() << " prend sa place.\n\n";
                j++;
            }
            else {
                buffer << B.getEquipe()[j].getNom() << " est KO. Combat terminé ! " << A.getNom() << " a gagné !\n";
                win = true;
                A.ajouterWin();

                std::cout.rdbuf(oldCout);
                al_draw_bitmap(combatBG, 0, 0, 0); 
                al_draw_scaled_bitmap(Joueur, 0, 0,
                    al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
                    200, 600, 350, 350, 0); 

                al_draw_scaled_bitmap(Maitre, 0, 0,
                    al_get_bitmap_width(Maitre), al_get_bitmap_height(Maitre),
                    950, 300, 350, 350, 0);
                al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 25, 500, 1000, 30, 0, buffer.str().c_str());
                al_draw_text(font, al_map_rgb(255, 255, 255), 1000, 900, ALLEGRO_ALIGN_CENTRE, "Bien joué ! Appuyez pour continuer...");
                al_flip_display();

                do al_wait_for_event(queue, &ev);
                while (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN);
                break;
            }
        }

        al_draw_bitmap(combatBG, 0, 0, 0);
        al_draw_scaled_bitmap(Joueur, 0, 0,
            al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
            200, 600, 350, 350, 0);

        al_draw_scaled_bitmap(Maitre, 0, 0,
            al_get_bitmap_width(Maitre), al_get_bitmap_height(Maitre),
            950, 300, 350, 350, 0);
        al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 25, 500, 1000, 30, 0, buffer.str().c_str());
        al_draw_filled_rectangle(1000, 890, 1400, 940, al_map_rgb(255, 0, 0));
        al_draw_text(font, al_map_rgb(255, 255, 255), 1200, 900, ALLEGRO_ALIGN_CENTRE, "Riposte du maitre !");
        al_flip_display();
        do al_wait_for_event(queue, &ev);
        while (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN);

        buffer.str("");
        buffer.clear();
        MaitrePath = "image/" + B.getEquipe()[j].getNom() + ".png";
        Maitre = al_load_bitmap(MaitrePath.c_str());

        // Maitre
        B.getEquipe()[j].Attaquer(A.getEquipe()[i]);

        if (A.getEquipe()[i].getHp() <= 0) {
            A.getEquipe()[i].setHp(tabHpA[i]);
            if (i < 5) {
                buffer << A.getEquipe()[i].getNom() << " est KO. "
                    << A.getEquipe()[i + 1].getNom() << " prend sa place.\n\n";
                i++;
            }
            else {
                buffer << A.getEquipe()[i].getNom() << " est KO. Combat terminé ! " << B.getNom() << " a gagné !\n\n";
                A.ajouterLoss();

                std::cout.rdbuf(oldCout);
                al_draw_bitmap(combatBG, 0, 0, 0);
                al_draw_scaled_bitmap(Joueur, 0, 0,
                    al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
                    200, 600, 350, 350, 0);

                al_draw_scaled_bitmap(Maitre, 0, 0,
                    al_get_bitmap_width(Maitre), al_get_bitmap_height(Maitre),
                    950, 300, 350, 350, 0);
                al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 25, 500, 1000, 30, 0, buffer.str().c_str());
                al_draw_filled_rectangle(1100, 890, 1300, 940, al_map_rgb(255, 0, 0));
                al_draw_text(font, al_map_rgb(255, 255, 255), 1200, 900, ALLEGRO_ALIGN_CENTRE, "Attaquer !");
                al_flip_display();
                do al_wait_for_event(queue, &ev);
                while (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN);
                break;
            }
        }

        std::cout.rdbuf(oldCout);
        al_draw_bitmap(combatBG, 0, 0, 0);
        al_draw_scaled_bitmap(Joueur, 0, 0,
            al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
            200, 600, 350, 350, 0);

        al_draw_scaled_bitmap(Maitre, 0, 0,
            al_get_bitmap_width(Maitre), al_get_bitmap_height(Maitre),
            950, 300, 350, 350, 0);
        al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 25, 500, 1000, 30, 0, buffer.str().c_str());
        al_draw_filled_rectangle(1100, 890, 1300, 940, al_map_rgb(255, 0, 0));
        al_draw_text(font, al_map_rgb(255, 255, 255), 1200, 900, ALLEGRO_ALIGN_CENTRE, "Attaquer !");
        al_flip_display();

        buffer.str("");
        buffer.clear();

        do al_wait_for_event(queue, &ev);
        while (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN);
        if (Joueur) al_destroy_bitmap(Joueur);
        if (Maitre) al_destroy_bitmap(Maitre);
    }

    std::string texte = buffer.str();
    std::cerr << texte;
    al_destroy_bitmap(combatBG);
    return win;
}

bool drawCombatL(Joueurs& A, Leaders& B, ALLEGRO_FONT* font, ALLEGRO_EVENT_QUEUE* queue) {
    al_init_image_addon();
    ALLEGRO_BITMAP* combatBG = al_load_bitmap("image/combat.png");

    bool win = false;
    int i = 0; // index de l'équipe du joueur
    int j = 0; // index de l'équipe du leader
    int tabHpA[6];
    int tabHpB[6];
    for (int i = 0; i < 6; i++) {
        tabHpA[i] = A.getEquipe()[i].getHp();
    }
    for (int i = 0; i < 6; i++) {
        tabHpB[i] = B.getEquipe()[i].getHp();
    }
    bool inCombat = true;
    ALLEGRO_EVENT ev;
    std::stringstream buffer;
    std::streambuf* oldCout = std::cout.rdbuf();
    al_clear_to_color(al_map_rgb(0, 0, 0));

    while (true) {
        al_draw_bitmap(combatBG, 0, 0, 0);
        std::string JoueurPath = "image/" + A.getEquipe()[i].getNom() + ".png";
        ALLEGRO_BITMAP* Joueur = al_load_bitmap(JoueurPath.c_str());

        std::string LeaderPath = "image/" + B.getEquipe()[j].getNom() + ".png";
        ALLEGRO_BITMAP* Leader = al_load_bitmap(LeaderPath.c_str());

        // Vérifie les chargements
        if (!Joueur || !Leader) {
            std::cerr << "Erreur : sprite manquant pour " << A.getEquipe()[i].getNom()
                << " ou " << B.getEquipe()[j].getNom() << std::endl;
        }
        else {
            al_draw_scaled_bitmap(Joueur, 0, 0,
                al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
                200, 600, 350, 350, 0);  // Joueur (à gauche)

            al_draw_scaled_bitmap(Leader, 0, 0,
                al_get_bitmap_width(Leader), al_get_bitmap_height(Leader),
                950, 300, 350, 350, 0); // Leader (à droite)
        }
        std::cout.rdbuf(buffer.rdbuf());


        //Joueur
        A.getEquipe()[i].Attaquer(B.getEquipe()[j]);

        if (B.getEquipe()[j].getHp() <= 0) {
            B.getEquipe()[j].setHp(tabHpB[j]);
            if (j < 5) {
                buffer << B.getEquipe()[j].getNom() << " est KO. "
                    << B.getEquipe()[j + 1].getNom() << " prend sa place.\n\n";
                j++;
            }
            else {
                buffer << B.getEquipe()[j].getNom() << " est KO. Combat terminé ! " << A.getNom() << " a gagné !\n";
                win = true;
                A.ajouterWin();
                if (A.testBadge(B.getBadge())) A.ajouterBadge();
                buffer << A.getNom() << " a obtenu le Badge " << B.getBadge()
                    << " de " << B.getGymnase() << " !\n";

                std::cout.rdbuf(oldCout);
                al_draw_bitmap(combatBG, 0, 0, 0);
                al_draw_scaled_bitmap(Joueur, 0, 0,
                    al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
                    200, 600, 350, 350, 0);

                al_draw_scaled_bitmap(Leader, 0, 0,
                    al_get_bitmap_width(Leader), al_get_bitmap_height(Leader),
                    950, 300, 350, 350, 0);
                al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 25, 500, 1000, 30, 0, buffer.str().c_str());
                al_draw_text(font, al_map_rgb(255, 255, 255), 1050, 900, ALLEGRO_ALIGN_CENTRE, "Belle victoire ! Appuyez pour d'autres défis...");
                al_flip_display();

                do al_wait_for_event(queue, &ev);
                while (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN);
                break;
            }
        }

        al_draw_bitmap(combatBG, 0, 0, 0);
        al_draw_scaled_bitmap(Joueur, 0, 0,
            al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
            200, 600, 350, 350, 0);

        al_draw_scaled_bitmap(Leader, 0, 0,
            al_get_bitmap_width(Leader), al_get_bitmap_height(Leader),
            950, 300, 350, 350, 0);
        al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 25, 500, 1000, 30, 0, buffer.str().c_str());
        al_draw_filled_rectangle(1000, 890, 1400, 940, al_map_rgb(255, 0, 0));
        al_draw_text(font, al_map_rgb(255, 255, 255), 1200, 900, ALLEGRO_ALIGN_CENTRE, "Riposte du leader !");
        al_flip_display();
        do al_wait_for_event(queue, &ev);
        while (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN);

        buffer.str("");
        buffer.clear();
        LeaderPath = "image/" + B.getEquipe()[j].getNom() + ".png";
        Leader = al_load_bitmap(LeaderPath.c_str());

        // Leader
        B.getEquipe()[j].Attaquer(A.getEquipe()[i]);

        if (A.getEquipe()[i].getHp() <= 0) {
            A.getEquipe()[i].setHp(tabHpA[i]);
            if (i < 5) {
                buffer << A.getEquipe()[i].getNom() << " est KO. "
                    << A.getEquipe()[i + 1].getNom() << " prend sa place.\n\n";
                i++;
            }
            else {
                buffer << A.getEquipe()[i].getNom() << " est KO. Combat terminé ! " << B.getNom() << " a gagné !\n\n";
                A.ajouterLoss();

                std::cout.rdbuf(oldCout);
                al_draw_bitmap(combatBG, 0, 0, 0);
                al_draw_scaled_bitmap(Joueur, 0, 0,
                    al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
                    200, 600, 350, 350, 0);

                al_draw_scaled_bitmap(Leader, 0, 0,
                    al_get_bitmap_width(Leader), al_get_bitmap_height(Leader),
                    950, 300, 350, 350, 0);
                al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 25, 500, 1000, 30, 0, buffer.str().c_str());
                al_draw_filled_rectangle(1100, 890, 1300, 940, al_map_rgb(255, 0, 0));
                al_draw_text(font, al_map_rgb(255, 255, 255), 1200, 900, ALLEGRO_ALIGN_CENTRE, "Attaquer !");
                al_flip_display();
                do al_wait_for_event(queue, &ev);
                while (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN);
                break;
            }
        }

        std::cout.rdbuf(oldCout);
        al_draw_bitmap(combatBG, 0, 0, 0);
        al_draw_scaled_bitmap(Joueur, 0, 0,
            al_get_bitmap_width(Joueur), al_get_bitmap_height(Joueur),
            200, 600, 350, 350, 0);

        al_draw_scaled_bitmap(Leader, 0, 0,
            al_get_bitmap_width(Leader), al_get_bitmap_height(Leader),
            950, 300, 350, 350, 0);
        al_draw_multiline_text(font, al_map_rgb(255, 255, 255), 25, 500, 1000, 30, 0, buffer.str().c_str());
        al_draw_filled_rectangle(1100, 890, 1300, 940, al_map_rgb(255, 0, 0));
        al_draw_text(font, al_map_rgb(255, 255, 255), 1200, 900, ALLEGRO_ALIGN_CENTRE, "Attaquer !");
        al_flip_display();

        buffer.str("");
        buffer.clear();

        do al_wait_for_event(queue, &ev);
        while (ev.type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN);
        if (Joueur) al_destroy_bitmap(Joueur);
        if (Leader) al_destroy_bitmap(Leader);
    }

    std::string texte = buffer.str();
    std::cerr << texte;
    al_destroy_bitmap(combatBG);
    return win;
}

int main() {
    if (!al_init()) { std::cerr << "Erreur init Allegro\n"; return -1; }

    al_init_font_addon();
    al_init_ttf_addon();
    al_init_primitives_addon();
    al_install_mouse();
    al_init_image_addon();
    al_install_keyboard();

    ALLEGRO_DISPLAY* display = al_create_display(WIDTH, HEIGHT);
    if (!display) { std::cerr << "Erreur creation fenetre" << std::endl; return -1; }

    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    ALLEGRO_FONT* font = al_load_ttf_font("PIXEAB__.TTF", 24, 0);
    ALLEGRO_FONT* Namefont = al_load_ttf_font("PIXEAB__.TTF", 40, 0);
    if (!font) { std::cerr << "Erreur chargement de la police !" << std::endl; return -1; }

    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_mouse_event_source());
    al_register_event_source(queue, al_get_keyboard_event_source());

    ALLEGRO_BITMAP* logo = al_load_bitmap("image/logo2.png");
    std::string playerName = "";
    bool typingName = true;

    while (typingName) {
        ALLEGRO_EVENT event;
        al_wait_for_event(queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            break;
        }
        else if (event.type == ALLEGRO_EVENT_KEY_CHAR) {
            if (event.keyboard.unichar == '\r') { // Entrée pour valider le nom
                typingName = false;
            }
            else if (event.keyboard.unichar == '\b') { // Effacer un caractère
                if (!playerName.empty())
                    playerName.pop_back();
            }
            else if (event.keyboard.unichar >= 32 && event.keyboard.unichar <= 126) {
                playerName += static_cast<char>(event.keyboard.unichar);
            }
        }

        al_clear_to_color(al_map_rgb(0, 0, 0));
        al_draw_bitmap(logo, 0, 0, 0);

        drawTextWithOutline(font, "Bienvenue dresseur, quel est votre nom ?", 400, 450, al_map_rgb(255, 255, 255), al_map_rgb(0, 0, 0));
        drawTextWithOutline(Namefont, playerName.c_str(), 650, 550, al_map_rgb(255, 255, 0), al_map_rgb(0, 0, 255));
        
        al_flip_display();

        ALLEGRO_EVENT ev;
        al_wait_for_event(queue, &ev);
        if (ev.type == ALLEGRO_EVENT_KEY_CHAR) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER && !playerName.empty()) {
                typingName = false;
            }
            else if (ev.keyboard.keycode == ALLEGRO_KEY_BACKSPACE && !playerName.empty()) {
                playerName.pop_back();
            }
            else if (ev.keyboard.unichar >= 32 && ev.keyboard.unichar <= 126) {
                playerName += (char)ev.keyboard.unichar;
            }
        }
    }

    Joueurs j1(playerName, 0, 0, 0);

    PokemonPlantePoison bulbizarre("Bulbizarre", new int(45), "Fouet Lianes", 60);
    PokemonPlantePoison herbizarre("Herbizarre", new int(60), "Tranch Herbe", 80);
    PokemonPlantePoison florizarre("Florizarre", new int(130), "Lance Soleil", 100);
    PokemonFeu salameche("Salameche", new int(40), "Flammeche", 70);
    PokemonFeu reptincel("Reptincel", new int(65), "Lance Flammes", 85);
    PokemonFeuVol dracaufeu("Dracaufeu", new int(110), "Deflagration", 110);
    PokemonEau carapuce("Carapuce", new int(45), "Pistolet a O", 65);
    PokemonEau carabaffe("Carabaffe", new int(59), "Hydrocanon", 80);
    PokemonEau tortank("Tortank", new int(79), "Hydroblast", 105);
    PokemonPoison abo("Abo", new int(35), "Morsure", 60);
    PokemonPoison arbok("Arbok", new int(60), "Acide", 85);
    PokemonElectrik pikachu("Pikachu", new int(35), "eclair", 70);
    PokemonElectrik raichu("Raichu", new int(60), "Tonnerre", 100);
    PokemonSol sabelette("Sabelette", new int(50), "Griffe", 60);
    PokemonSol sablaireau("Sablaireau", new int(75), "Jet de Sable", 85);
    PokemonPoison nidoran("Nidoran", new int(55), "Dard Venin", 60);
    PokemonPoison nidorina("Nidorina", new int(70), "Morsure", 80);
    PokemonPoisonSol nidoqueen("Nidoqueen", new int(90), "Coup de Boule", 110);
    PokemonPoison nidorano("Nidorano", new int(46), "Dard Venin", 55);
    PokemonPoison nidorino("Nidorino", new int(61), "Coup de Boule", 75);
    PokemonPoisonSol nidoking("Nidoking", new int(81), "Poing Karate", 105);
    PokemonFeu goupix("Goupix", new int(38), "Flammeche", 55);
    PokemonFeu feunard("Feunard", new int(73), "Deflagration", 100);
    PokemonPoisonVol nosferapti("Nosferapti", new int(40), "Vampirisme", 60);
    PokemonPoisonVol nosferalto("Nosferalto", new int(75), "Cru Ailes", 80);
    PokemonPlantePoison mystherbe("Mystherbe", new int(45), "Poudre Toxik", 55);
    PokemonPlantePoison ortide("Ortide", new int(60), "Acide", 75);
    PokemonPlantePoison rafflesia("Rafflesia", new int(75), "Lance Soleil", 100);
    PokemonSol taupiqueur("Taupiqueur", new int(10), "Tunnel", 80);
    PokemonSol triopikeur("Triopikeur", new int(35), "Tunnel", 100);
    PokemonEau psykokwak("Psykokwak", new int(50), "Choc Mental", 60);
    PokemonEau akwakwak("Akwakwak", new int(80), "Hydrocanon", 110);
    PokemonFeu caninos("Caninos", new int(55), "Flammeche", 75);
    PokemonFeu arcanin("Arcanin", new int(90), "Deflagration", 120);
    PokemonEau ptitard("Ptitard", new int(40), "Pistolet a O", 55);
    PokemonEau tetarte("Tetarte", new int(65), "Hydroqueue", 75);
    PokemonPlantePoison chetiflor("Chetiflor", new int(50), "Tranch Herbe", 60);
    PokemonPlantePoison boustiflor("Boustiflor", new int(65), "Acide", 80);
    PokemonPlantePoison empiflor("Empiflor", new int(80), "Lance Soleil", 100);
    PokemonEauPoison tentacool("Tentacool", new int(40), "Acide", 55);
    PokemonEauPoison tentacruel("Tentacruel", new int(80), "Hydrocanon", 95);
    PokemonRocheSol racaillou("Racaillou", new int(40), "Jet Pierres", 60);
    PokemonRocheSol gravalanch("Gravalanch", new int(55), "eboulement", 80);
    PokemonRocheSol grolem("Grolem", new int(80), "Explosion", 120);
    PokemonFeu ponyta("Ponyta", new int(50), "Flammeche", 65);
    PokemonFeu galopa("Galopa", new int(65), "Deflagration", 110);
    PokemonEau otaria("Otaria", new int(65), "Aurora Beam", 70);
    PokemonEauGlace lamantine("Lamantine", new int(90), "Blizzard", 110);
    PokemonPoison tadmorv("Tadmorv", new int(80), "Acide", 70);
    PokemonPoison grotadmorv("Grotadmorv", new int(105), "Toxik", 95);
    PokemonEau kokiyas("Kokiyas", new int(30), "ecume", 55);
    PokemonEauGlace crustabri("Crustabri", new int(50), "Laser Glace", 85);
    PokemonRocheSol onix("Onix", new int(35), "Queue de Fer", 70);
    PokemonEau krabby("Krabby", new int(30), "Pince Masse", 75);
    PokemonEau krabboss("Krabboss", new int(55), "Hydroqueue", 95);
    PokemonElectrik voltorbe("Voltorbe", new int(40), "eclair", 55);
    PokemonElectrik electrode("Electrode", new int(60), "Tonnerre", 95);
    PokemonSol osselait("Osselait", new int(50), "MassdOs", 70);
    PokemonSol ossatueur("Ossatueur", new int(60), "MassdOs", 95);
    PokemonPoison smogo("Smogo", new int(40), "Toxik", 60);
    PokemonPoison smogogo("Smogogo", new int(65), "Puredpois", 95);
    PokemonRocheSol rhinocorne("Rhinocorne", new int(80), "eboulement", 85);
    PokemonRocheSol rhinoferos("Rhinoferos", new int(105), "Seisme", 120);
    PokemonPlante saquedeneu("Saquedeneu", new int(65), "Tranch Herbe", 80);
    PokemonEau hypotrempe("Hypotrempe", new int(30), "Pistolet a O", 55);
    PokemonEau hypocean("Hypocean", new int(55), "Hydrocanon", 90);
    PokemonEau poissirene("Poissirene", new int(45), "Picpic", 65);
    PokemonEau poissoroy("Poissoroy", new int(80), "Hydroqueue", 95);
    PokemonEau stari("Stari", new int(30), "Laser Glace", 75);
    PokemonElectrik elektek("Elektek", new int(65), "Tonnerre", 110);
    PokemonFeu magmar("Magmar", new int(65), "Deflagration", 110);
    PokemonEau magicarpe("Magicarpe", new int(20), "eclaboussure", 10);
    PokemonEauVol leviator("Leviator", new int(95), "Hydroqueue", 120);
    PokemonEauGlace lokhlass("Lokhlass", new int(130), "Laser Glace", 120);
    PokemonEau aquali("Aquali", new int(130), "Hydrocanon", 110);
    PokemonElectrik voltali("Voltali", new int(65), "Tonnerre", 110);
    PokemonFeu pyroli("Pyroli", new int(65), "Deflagration", 110);
    PokemonRocheEau amonita("Amonita", new int(35), "eboulement", 80);
    PokemonRocheEau amonistar("Amonistar", new int(70), "Hydrocanon", 110);
    PokemonRocheEau kabuto("Kabuto", new int(30), "Tranche", 75);
    PokemonRocheEau kabutops("Kabutops", new int(60), "Lame de Roc", 115);
    PokemonRocheVol ptera("Ptera", new int(80), "Cru Ailes", 120);
    PokemonGlaceVol artikodin("Artikodin", new int(90), "Blizzard", 125);
    PokemonElectrikVol electhor("Electhor", new int(90), "Fatal Foudre", 125);
    PokemonFeuVol sulfura("Sulfura", new int(130), "Lance Flammes", 125);
    PokemonDragon minidraco("Minidraco", new int(41), "Draco Rage", 90);
    PokemonDragon draco("Draco", new int(61), "Vive Attaque", 110);
    PokemonDragonVol dracolosse("Dracolosse", new int(91), "Colere", 140);

    //STRUCTURE POUR LE CHOIX DE L'EQUIPE
    map<string, Pokemon*> pokemonsDisponibles = {
        {"Bulbizarre", &bulbizarre},
        {"Herbizarre", &herbizarre},
        {"Florizarre", &florizarre},
        {"Salameche", &salameche},
        {"Reptincel", &reptincel},
        {"Dracaufeu", &dracaufeu},
        {"Carapuce", &carapuce},
        {"Carabaffe", &carabaffe},
        {"Tortank", &tortank},
        {"Abo", &abo},
        {"Arbok", &arbok},
        {"Pikachu", &pikachu},
        {"Raichu", &raichu},
        {"Sabelette", &sabelette},
        {"Sablaireau", &sablaireau},
        {"Nidoran", &nidoran},
        {"Nidorina", &nidorina},
        {"Nidoqueen", &nidoqueen},
        {"Nidorano", &nidorano},
        {"Nidorino", &nidorino},
        {"Nidoking", &nidoking},
        {"Goupix", &goupix},
        {"Feunard", &feunard},
        {"Nosferapti", &nosferapti},
        {"Nosferalto", &nosferalto},
        {"Mystherbe", &mystherbe},
        {"Ortide", &ortide},
        {"Rafflesia", &rafflesia},
        {"Taupiqueur", &taupiqueur},
        {"Triopikeur", &triopikeur},
        {"Psykokwak", &psykokwak},
        {"Akwakwak", &akwakwak},
        {"Caninos", &caninos},
        {"Arcanin", &arcanin},
        {"Ptitard", &ptitard},
        {"Tetarte", &tetarte},
        {"Chetiflor", &chetiflor},
        {"Boustiflor", &boustiflor},
        {"Empiflor", &empiflor},
        {"Tentacool", &tentacool},
        {"Tentacruel", &tentacruel},
        {"Racaillou", &racaillou},
        {"Gravalanch", &gravalanch},
        {"Grolem", &grolem},
        {"Ponyta", &ponyta},
        {"Galopa", &galopa},
        {"Otaria", &otaria},
        {"Lamantine", &lamantine},
        {"Tadmorv", &tadmorv},
        {"Grotadmorv", &grotadmorv},
        {"Kokiyas", &kokiyas},
        {"Crustabri", &crustabri},
        {"Onix", &onix},
        {"Krabby", &krabby},
        {"Krabboss", &krabboss},
        {"Voltorbe", &voltorbe},
        {"Electrode", &electrode},
        {"Osselait", &osselait},
        {"Ossatueur", &ossatueur},
        {"Smogo", &smogo},
        {"Smogogo", &smogogo},
        {"Rhinocorne", &rhinocorne},
        {"Rhinoferos", &rhinoferos},
        {"Saquedeneu", &saquedeneu},
        {"Hypotrempe", &hypotrempe},
        {"Hypocean", &hypocean},
        {"Poissirene", &poissirene},
        {"Poissoroy", &poissoroy},
        {"Stari", &stari},
        {"Elektek", &elektek},
        {"Magmar", &magmar},
        {"Magicarpe", &magicarpe},
        {"Leviator", &leviator},
        {"Lokhlass", &lokhlass},
        {"Aquali", &aquali},
        {"Voltali", &voltali},
        {"Pyroli", &pyroli},
        {"Amonita", &amonita},
        {"Amonistar", &amonistar},
        {"Kabuto", &kabuto},
        {"Kabutops", &kabutops},
        {"Ptera", &ptera},
        {"Artikodin", &artikodin},
        {"Electhor", &electhor},
        {"Sulfura", &sulfura},
        {"Minidraco", &minidraco},
        {"Draco", &draco},
        {"Dracolosse", &dracolosse}
    };

    //CHOIX DE L'EQUIPE
    vector<Pokemon> equipe;
    j1.choisirEquipeAllegro(pokemonsDisponibles, font, queue, equipe);

    for (const Pokemon& p : equipe) {
        j1.AjoutPokemon(p);
    }

    Leaders flavio("Flavio", "Joliberges", "Feu");
    ALLEGRO_BITMAP* l1 = al_load_bitmap("image/LeaderFeu.png");
    flavio.chargerLeader("projet_instructions/leaders.csv", pokemonsDisponibles);

    Leaders leon("Leon", "Verchamps", "Eau");
    ALLEGRO_BITMAP* l2 = al_load_bitmap("image/LeaderEau.png");
    leon.chargerLeader("projet_instructions/leaders.csv", pokemonsDisponibles);

    Leaders claude("Claude", "Rivamar", "Electrik");
    ALLEGRO_BITMAP* l3 = al_load_bitmap("image/LeaderElectrik.png");
    claude.chargerLeader("projet_instructions/leaders.csv", pokemonsDisponibles);

    Leaders sandrina("Sandrina", "Vestigion", "Plante");
    ALLEGRO_BITMAP* l4 = al_load_bitmap("image/LeaderPlante.png");
    sandrina.chargerLeader("projet_instructions/leaders.csv", pokemonsDisponibles);

    Leaders teddy("Teddy", "Charbourg", "Roche");
    ALLEGRO_BITMAP* l5 = al_load_bitmap("image/LeaderRoche.png");
    teddy.chargerLeader("projet_instructions/leaders.csv", pokemonsDisponibles);

    Maitre cynthia("Cynthia");
    ALLEGRO_BITMAP* maitreImage = al_load_bitmap("image/maitre.png");
    cynthia.chargerMaitre("projet_instructions/maitres.csv",pokemonsDisponibles);

    bool running = true;
    bool inProfil = false;

    int image_width;
    int image_height;

    drawMenu(font);

    while (running) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }
        else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            if (inProfil) {
                inProfil = false;
                drawMenu(font);
            }
            else {
                int x = ev.mouse.x;
                int y = ev.mouse.y;
                MenuOption choix = detectClick(x, y);
                switch (choix) {
                case PROFIL:
                    drawProfil(j1, font);
                    inProfil = true;
                    break;
                case COMBATTRE: {
                    drawGyms(font);
                    bool inGymMenu = true;
                    while (inGymMenu) {
                        ALLEGRO_EVENT subEvent;
                        al_wait_for_event(queue, &subEvent);

                        if (subEvent.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
                            running = false;
                            inGymMenu = false;
                        }
                        else if (subEvent.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
                            int gx = subEvent.mouse.x;
                            int gy = subEvent.mouse.y;
                            GymChoice gym = detectClickGym(gx, gy);
                            switch (gym) {
                            case GYM1:
                                if (!j1.testBadge(flavio.getBadge())) {
                                    flavio.interraction();
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_text(font, al_map_rgb(255, 0, 0), 200, 200, 0, "Tu as déjà battu ce leader!");
                                    al_flip_display();
                                    al_rest(2.0); 
                                }
                                else {
                                    image_width = al_get_bitmap_width(l1);
                                    image_height = al_get_bitmap_height(l1);
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_bitmap(l1, 100, 50, 0);

                                    // Dessiner la bulle de dialogue
                                    al_draw_filled_rounded_rectangle(image_width + 10, 50 + 30, 100 + image_width + 500, 50 + 90, 10, 10, al_map_rgb(255, 255, 255));
                                    al_draw_text(font, al_map_rgb(0, 0, 0), image_width + 20, 50 + 40, 0, "Tu vas mordre la poussière !");
                                    al_flip_display();
                                    al_rest(3.0);
                                    al_destroy_bitmap(l1);

                                    if (drawCombatL(j1, flavio, font, queue)) {
                                        if (j1.testBadge(flavio.getBadge())) {
                                            j1.getListeBadges().push_back(flavio.getBadge());
                                        }
                                    }
                                }
                                inGymMenu = false;
                                break;
                            case GYM2:
                                if (!j1.testBadge(leon.getBadge())) {
                                    leon.interraction();
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_text(font, al_map_rgb(255, 0, 0), 200, 200, 0, "Tu as déjà battu ce leader!");
                                    al_flip_display();
                                    al_rest(2.0); 
                                }
                                else {
                                    image_width = al_get_bitmap_width(l2);
                                    image_height = al_get_bitmap_height(l2);
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_bitmap(l2, 100, 50, 0);

                                    // Dessiner la bulle de dialogue
                                    al_draw_filled_rounded_rectangle(image_width + 10, 50 + 30, 100 + image_width + 400, 50 + 90, 10, 10, al_map_rgb(255, 255, 255));
                                    al_draw_text(font, al_map_rgb(0, 0, 0), image_width + 20, 50 + 40, 0, "Je n'aurai aucune pitié !");
                                    al_flip_display();
                                    al_rest(3.0);
                                    al_destroy_bitmap(l2);

                                    if (drawCombatL(j1, leon, font, queue)) {
                                        if (j1.testBadge(leon.getBadge())) {
                                            j1.getListeBadges().push_back(leon.getBadge());
                                        }
                                    }
                                }
                                inGymMenu = false;
                                break;
                            case GYM3:
                                if (!j1.testBadge(claude.getBadge())) {
                                    claude.interraction();
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_text(font, al_map_rgb(255, 0, 0), 200, 200, 0, "Tu as déjà battu ce leader!");
                                    al_flip_display();
                                    al_rest(2.0);
                                }
                                else {
                                    image_width = al_get_bitmap_width(l3);
                                    image_height = al_get_bitmap_height(l3);
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_bitmap(l3, 100, 50, 0);

                                    // Dessiner la bulle de dialogue
                                    al_draw_filled_rounded_rectangle(image_width + 10, 50 + 30, 100 + image_width + 600, 50 + 90, 10, 10, al_map_rgb(255, 255, 255));
                                    al_draw_text(font, al_map_rgb(0, 0, 0), image_width + 20, 50 + 40, 0, "Tu n'as aucune chance face à moi !");
                                    al_flip_display();
                                    al_rest(3.0);
                                    al_destroy_bitmap(l3);

                                    if (drawCombatL(j1, claude, font, queue)) {
                                        if (j1.testBadge(claude.getBadge())) {
                                            j1.getListeBadges().push_back(claude.getBadge());
                                        }
                                    }
                                }
                                inGymMenu = false;
                                break;
                            case GYM4:
                                if (!j1.testBadge(sandrina.getBadge())) {
                                    sandrina.interraction();
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_text(font, al_map_rgb(255, 0, 0), 200, 200, 0, "Tu as déjà battu ce leader!");
                                    al_flip_display();
                                    al_rest(2.0);
                                }
                                else {
                                    image_width = al_get_bitmap_width(l4);
                                    image_height = al_get_bitmap_height(l4);
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_bitmap(l4, 100, 50, 0);

                                    // Dessiner la bulle de dialogue
                                    al_draw_filled_rounded_rectangle(800, 400, 100 + 1200, 450, 10, 10, al_map_rgb(255, 255, 255));
                                    al_draw_text(font, al_map_rgb(0, 0, 0), 810, 410, 0, "Ton chemin s'arrête ici !");
                                    al_flip_display();
                                    al_rest(3.0);
                                    al_destroy_bitmap(l4);

                                    if (drawCombatL(j1, sandrina, font, queue)) {
                                        if (j1.testBadge(sandrina.getBadge())) {
                                            j1.getListeBadges().push_back(sandrina.getBadge());
                                        }
                                    }
                                }
                                inGymMenu = false;
                                break;
                            case GYM5:
                                if (!j1.testBadge(teddy.getBadge())) {
                                    teddy.interraction();
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_text(font, al_map_rgb(255, 0, 0), 200, 200, 0, "Tu as déjà battu ce leader!");
                                    al_flip_display();
                                    al_rest(2.0);
                                }
                                else {
                                    image_width = al_get_bitmap_width(l5);
                                    image_height = al_get_bitmap_height(l5);
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    al_draw_bitmap(l5, 100, 50, 0);

                                    // Dessiner la bulle de dialogue
                                    al_draw_filled_rounded_rectangle(800, 400, 100 + 1200, 450, 10, 10, al_map_rgb(255, 255, 255));
                                    al_draw_text(font, al_map_rgb(0, 0, 0), 810, 410, 0, "Le meilleur pour la fin !");
                                    al_flip_display();
                                    al_rest(3.0);
                                    al_destroy_bitmap(l5);

                                    if (drawCombatL(j1, teddy, font, queue)) {
                                        if (j1.testBadge(teddy.getBadge())) {
                                            j1.getListeBadges().push_back(teddy.getBadge());
                                        }
                                    }
                                }
                                inGymMenu = false;
                                break;
                            case MASTER:
                                al_clear_to_color(al_map_rgb(0, 0, 0));
                                if (j1.getBadges() == 5) {
                                    ALLEGRO_BITMAP* maitreImage = al_load_bitmap("image/maitre.png");
                                    if (maitreImage) {
                                        int x = 200, y = 100;
                                        int image_width = al_get_bitmap_width(maitreImage);
                                        int image_height = al_get_bitmap_height(maitreImage);

                                        al_draw_bitmap(maitreImage, x, y, 0);

                                        // Dessiner la bulle de dialogue
                                        al_draw_filled_rounded_rectangle(x + image_width + 10, y + 30, x + image_width + 700, y + 90, 10, 10, al_map_rgb(255, 255, 255));
                                        al_draw_text(font, al_map_rgb(0, 0, 0), x + image_width + 20, y + 40, 0, "Le vrai combat débute maintenant !");
                                        al_destroy_bitmap(maitreImage);
                                    }

                                    al_flip_display();
                                    al_rest(4.0);
                                    if (drawCombatM(j1, cynthia, font, queue)) {
                                        ALLEGRO_BITMAP* finJeu = al_load_bitmap("image/fin.png");
                                        if (finJeu) {
                                            al_draw_bitmap(finJeu, 0, 0, 0);
                                            drawTextWithOutline(font, "Merci d'avoir joue ! A bientot...", 380, 450, al_map_rgb(255, 255, 255), al_map_rgb(0, 0, 0));
                                            al_flip_display();
                                            al_rest(5.0);      
                                            al_destroy_bitmap(finJeu);
                                            running = false;
                                        }
                                        else {
                                            std::cerr << "Erreur : image de fin introuvable." << std::endl;
                                        }
                                    }
                                }                           
                                else {
                                    al_clear_to_color(al_map_rgb(0, 0, 0));
                                    ALLEGRO_BITMAP* maitreImage = al_load_bitmap("image/maitre.png");
                                    if (maitreImage) {
                                        int x = 200, y = 100;
                                        int image_width = al_get_bitmap_width(maitreImage);
                                        int image_height = al_get_bitmap_height(maitreImage);

                                        al_draw_bitmap(maitreImage, x, y, 0);

                                        // Dessiner la bulle de dialogue
                                        al_draw_filled_rounded_rectangle(x + image_width + 10, y + 30, x + image_width + 700, y + 90, 10, 10, al_map_rgb(255, 255, 255));
                                        al_draw_text(font, al_map_rgb(0, 0, 0), x + image_width + 20, y + 40, 0, "Tu n'as pas obtenu tous les badges!");
                                        al_destroy_bitmap(maitreImage);
                                    }

                                    al_flip_display();
                                    al_rest(4.0);
                                }
                                
                                inGymMenu = false;
                                break;
                            case RETOUR:
                                inGymMenu = false;
                                break;
                            default:
                                break;
                            }
                        }
                    }
                    drawMenu(font);
                    break;
                }
                case CHANGER_EQUIPE:
                    drawChangerEquipe(j1, font);
                    inProfil = true;
                    break;
                case QUITTER:
                    running = false;
                    break;
                }
            }
        }
    }

    al_destroy_font(font);
    al_destroy_display(display);
    al_destroy_event_queue(queue);

    return 0;
}