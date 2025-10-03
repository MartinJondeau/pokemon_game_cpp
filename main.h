#ifndef main_h
#define main_h
#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <sstream>
#include "Joueurs.h"
#include "Leaders.h"
#include "Maitre.h"

using namespace std;

void drawTextWithOutline(ALLEGRO_FONT* font, const char* text, int x, int y, ALLEGRO_COLOR color, ALLEGRO_COLOR outlineColor);
void drawMenu(ALLEGRO_FONT* font);
void drawProfil(Joueurs& j1, ALLEGRO_FONT* font);
void drawChangerEquipe(Joueurs& j1, ALLEGRO_FONT* font);
void drawGyms(ALLEGRO_FONT* font);
bool drawCombatM(Joueurs& A, Maitre& B, ALLEGRO_FONT* font, ALLEGRO_EVENT_QUEUE* queue);
bool drawCombatL(Joueurs& A, Leaders& B, ALLEGRO_FONT* font, ALLEGRO_EVENT_QUEUE* queue);


#endif