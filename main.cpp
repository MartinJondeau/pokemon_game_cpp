#include "main.h"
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
#include "Entraineur.h"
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



using namespace std;

bool CombatMaitre(Joueurs& A, Maitre& B) {
    bool win = false;
    int i = 0; // index de l'équipe du joueur
    int j = 0; // index de l'équipe du leader
    int tabHpA[6];
    int tabHpB[6];
    for(int i = 0;i<6;i++){
        tabHpA[i]=A.getEquipe()[i].getHp();
    }
    for(int i = 0;i<6;i++){
        tabHpB[i]=B.getEquipe()[i].getHp();
    }
    
    while (true) {
        
        // Le joueur attaque en premier
        A.getEquipe()[i].Attaquer(B.getEquipe()[j]);

        // Si le Pokémon du leader est KO
        if (B.getEquipe()[j].getHp() <= 0) {
            B.getEquipe()[j].setHp(tabHpB[j]); // Toujours régénérer les PV du Pokémon KO

            if (j < 5) {
                cout << B.getEquipe()[j].getNom() << " est KO. "
                          << B.getEquipe()[j + 1].getNom() << " prend sa place." << endl;
                j++;
            } else {
                A.getEquipe()[i].setHp(tabHpA[i]);
                cout << B.getEquipe()[j].getNom() << " est KO. Combat termine! "<< A.getNom() << " a gagne!" << endl;
                win = true;
                A.ajouterWin();
                break;
            }
        }
        cout << "Appuyez sur Entree pour continuer..." << endl;
        cin.get();

        // Le leader attaque
        B.getEquipe()[j].Attaquer(A.getEquipe()[i]);

        // Si le Pokémon du joueur est KO
        if (A.getEquipe()[i].getHp() <= 0) {
            A.getEquipe()[i].setHp(tabHpA[i]); // Toujours régénérer les PV du Pokémon KO

            if (i < 5) {
                cout << A.getEquipe()[i].getNom() << " est KO. "
                
                          << A.getEquipe()[i + 1].getNom() << " prend sa place." << endl;
                i++;
            } else {
                cout << A.getEquipe()[i].getNom() << " est KO. Combat termine! "
                          << B.getNom() << " a gagne!" << endl;

                A.ajouterLoss();
                break;
            }
        }

        cout << "Appuyez sur Entree pour continuer..." << endl;
        cin.get();
    }
    return win;
}

bool CombatLeader(Joueurs& A, Leaders& B) {
    bool win = false;
    int i = 0; // index de l'équipe du joueur
    int j = 0; // index de l'équipe du leader
    int tabHpA[6];
    int tabHpB[6];
    for(int i = 0;i<6;i++){
        tabHpA[i]=A.getEquipe()[i].getHp();
    }
    for(int i = 0;i<6;i++){
        tabHpB[i]=B.getEquipe()[i].getHp();
    }
    
    while (true) {
        
        // Le joueur attaque en premier
        A.getEquipe()[i].Attaquer(B.getEquipe()[j]);

        // Si le Pokémon du leader est KO
        if (B.getEquipe()[j].getHp() <= 0) {
            B.getEquipe()[j].setHp(tabHpB[j]); // Toujours régénérer les PV du Pokémon KO

            if (j < 5) {
                cout << B.getEquipe()[j].getNom() << " est KO. "
                          << B.getEquipe()[j + 1].getNom() << " prend sa place." << endl;
                j++;
            } else {
                A.getEquipe()[i].setHp(tabHpA[i]);
                cout << B.getEquipe()[j].getNom() << " est KO. Combat termine! "<< A.getNom() << " a gagne!" << endl;
                win = true;
                A.ajouterWin();
                if(A.testBadge(B.getBadge())){
                    A.ajouterBadge();
                }
                cout << A.getNom() << " a obtenu le Badge " << B.getBadge()
                          << " de " << B.getGymnase() << " !\n" << endl;
                break;
            }
        }
        cout << "Appuyez sur Entree pour continuer..." << endl;
        cin.get();

        // Le leader attaque
        B.getEquipe()[j].Attaquer(A.getEquipe()[i]);

        // Si le Pokémon du joueur est KO
        if (A.getEquipe()[i].getHp() <= 0) {
            A.getEquipe()[i].setHp(tabHpA[i]); // Toujours régénérer les PV du Pokémon KO

            if (i < 5) {
                cout << A.getEquipe()[i].getNom() << " est KO. "
                
                          << A.getEquipe()[i + 1].getNom() << " prend sa place." << endl;
                i++;
            } else {
                cout << A.getEquipe()[i].getNom() << " est KO. Combat termine! "
                          << B.getNom() << " a gagne!" << endl;

                A.ajouterLoss();
                break;
            }
        }

        cout << "Appuyez sur Entree pour continuer..." << endl;
        cin.get();
    }
    return win;
}



int main(){

    cout<<R"(
                                                                                                                                                     
                                                                              @@@                                                                
                                                                            @@@@@@@                                                              
                                                                           @@@@%%@@@                                                             
                                                                         @@@@###%%@@@                                                            
                                                        @  @@          %%@@%####%@@@@                                                            
                   @@@@@@@                        @@@@@@@@@@@@@       %@@@##%@@@@               %%@@@@@@@@@                                      
            @@@@@@@@@@@@@@@@@@@             @@@@@@@@@%%@@@@@%@@@@   @@@@@@@@@@@@@     @@@@@@@@@@@@@@%%%%%@@         @@%%@                        
       @@@@@@@%%%%######%%%%%@@@@@        @@@@%%%####%%@@@@##%%@@@@  @@@@@@@@@@@@@@@@ @@@@@#####%%@@####%@@@       @@@%%%%%%%%%%%%               
    @@@@@%%##################%%%@@@       @@@@@%@#####%@@@#####%%%@@@@@%%#######%%%%@@@@@@%#####%%@%####%%@%       @@@%%#%%%%%%%%%%@@%%%%%@      
  @@@@@########################%%@@@      @@@@@@@#####%@#########%@@@######%@%#####%%@@@@@#######%@#####%%@%       @@@%%%%######%%%@%%%%%%%%%%%% 
 @@@@@@@########################%%@@@     %@@@@@@#####%#########@@@@####%@@%%@@####@@@@@@@#######%%######%@%@   @@%%%%@@%%######%%%%%%####%%%%%  
   @@@@@@############%@@@@@@@####%@@@  @@@@@@@@@@%############@@@@@%###%@@ @@%###@@@@@@@@%#######%#######%%%%%%%%%%%%%%%%%######%%%%%%#####%%%%  
    @@@@@@#%@%########%@@ %@@####%@@@@@@%%%%%%@@@%##########@@@@ @@####%@@@@###@@@%%@@@@@################%%%%%##%@%###%%%%%######%%%%######%%%   
     @@@@@@@@@########%%@@%@@###%@@@@###%@%###%%%@@#######%@@@@@@@@@####%@###%@%%##%%%@@@@###############@@@##%@@#####%#%%%%#####%%%%#####%%%    
      %%%@@@@@@########%@@@@###%@@@###%@@####%%#%%@@########%%%%@@@@%################%%@@@####%%########@@%##%@@@@%#%@@##%%%######%%#####%%%%    
       @  @@@@@@########%%####@@@@###%@@@@%##%%##%@@#############%%@@@##############@@@@#####%@@%###%##%@@###%%@@@@@@@###%%%##%###%%#####%%%     
           @@@@@@###########@@@@@####%%@@@@@%%###%@@###%@@@#######%%%@@@@@%###%@@@@@@@@@#####%@@@##%@%#%@@#####%%%%%#####%%%#%@#########%%%@     
            @@@@@@#######%@@@@@@@######%%%%%#####%@@###%@@@@@@@#####%%%%@@@@@@@@@@@@@@@%#####%@@@@%@@@#%@@%#############@%%##%%########%%%%      
             @@@@@%######%%@@@@@@%##############%@@####%@@@@@@@@@@%#######%@@@@   @@@@@@@@@%%%@@@@@@@@#%%@@@##########%%%%###%%########%%%       
             @@@@@@%######%@@@@@@@%############@@@@####%@@  @@@@@@@@@@%###%@@@    @@@@@@@@@@@@@@@@@@@@%#%%%%%%@%##%%%%%%####%@%#######%%%@       
              @@@@@@%#####%%@@@@@@@@%#######%@@@@@@####%@@      @@@@@@@@@@%@@@            @@@  @@@@@@@@###%%%%%%%%%@@@%%####%%%######%%%%        
               @@@@@@######%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@          @@@@@@@@@@                    @@@@@@@@@%%%%%   @@@%%%%%%%%%######%%%         
                @@@@@@#####%%@@   @@@@@@@@@@  @@@@@@@@@@                @@@@@@                     @@@@@@@@@@@@%   @@@@@@@%%%%%#####%%%%         
                 @@@@@@#####%@@@                                                                                          @@@%%#####%%%          
                  @@@@@@%@@@@@@@                                                                                           @@@%%%%%%%% @@@       
                   @@@@@@@@@@                                                                                                @@@@@@@%@           
                   @@@@                                                                                                                          
                                                                                                                                                 


    )";

    string player;
    cout<<"Bienvenue dresseur, quel est votre nom ? "<<endl;
    cin>>player;
    cout<<player<<" part a l aventure ! "<<endl;
    cout<<"Vous pouvez maintenant choisir votre equipe : "<<endl;

    //DECLARATION DES POKEMONS UTILISABLES
    PokemonPlantePoison bulbizarre("Bulbizarre", new int(45), "Fouet Lianes", 60);
    PokemonPlantePoison herbizarre("Herbizarre", new int(60), "Tranch Herbe", 80);
    PokemonPlantePoison florizarre("Florizarre", new int(130), "Lance Soleil", 100);
    PokemonFeu salameche("Salameche", new int(40), "Flammeche", 70);
    PokemonFeu reptincel("Reptincel", new int(65), "Lance Flammes", 85);
    PokemonFeuVol dracaufeu ("Dracaufeu", new int(110), "Deflagration", 110);
    PokemonEau carapuce ("Carapuce", new int(45), "Pistolet a O", 65);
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
    PokemonFeuVol sulfura ("Sulfura", new int(130), "Lance Flammes", 125);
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

    
    unordered_map<string, vector<string>> pokemonsParType;
    // On classe chaque Pokémon dans ses types
    for (auto const& pair : pokemonsDisponibles) {
        Pokemon* p = pair.second;
        if (!p->getType1().empty())
            pokemonsParType[p->getType1()].push_back(pair.first);
        if (!p->getType2().empty() && p->getType2() != p->getType1())
            pokemonsParType[p->getType2()].push_back(pair.first);
    }

    // Affichage des Pokémon 
    for (auto const& pair : pokemonsParType) {
        cout << "Type: " << pair.first << endl;
        int count = 0;
        for (const string& nom : pair.second) {
            cout << setw(15) << left << nom;
            count++;
            if (count % 10 == 0) cout << endl;
        }
        if (count % 10 != 0) cout << endl;
        cout << endl;
    }

    //CHOIX DE L'EQUIPE
    Joueurs j1(player,0,0,0);
    j1.choisirEquipe(pokemonsDisponibles);

    //DECLARATION DES LEADERS ET LEURS EQUIPES
    Leaders flavio("Flavio","Joliberges","Feu");
    Leaders leon("Leon","Verchamps","Eau");
    Leaders claude("Claude","Rivamar","Electrik");
    Leaders sandrina("Sandrina","Vestigion","Plante");
    Leaders teddy("Teddy","Charbourg","Roche");

    Maitre cynthia("Cynthia");
    cynthia.AjoutPokemon(dracaufeu);
    cynthia.AjoutPokemon(aquali);
    cynthia.AjoutPokemon(grolem);
    cynthia.AjoutPokemon(elektek);
    cynthia.AjoutPokemon(rafflesia);
    cynthia.AjoutPokemon(dracolosse);

    flavio.AjoutPokemon(salameche);
    flavio.AjoutPokemon(caninos);
    flavio.AjoutPokemon(galopa);
    flavio.AjoutPokemon(pyroli);
    flavio.AjoutPokemon(dracaufeu);
    flavio.AjoutPokemon(sulfura);

    leon.AjoutPokemon(carapuce);
    leon.AjoutPokemon(tetarte);
    leon.AjoutPokemon(tentacruel);
    leon.AjoutPokemon(tortank);
    leon.AjoutPokemon(leviator);
    leon.AjoutPokemon(lokhlass);

    claude.AjoutPokemon(pikachu);
    claude.AjoutPokemon(electrode);
    claude.AjoutPokemon(voltorbe);
    claude.AjoutPokemon(elektek);
    claude.AjoutPokemon(voltali);
    claude.AjoutPokemon(electhor);

    sandrina.AjoutPokemon(bulbizarre);
    sandrina.AjoutPokemon(boustiflor);
    sandrina.AjoutPokemon(herbizarre);
    sandrina.AjoutPokemon(saquedeneu);
    sandrina.AjoutPokemon(empiflor);
    sandrina.AjoutPokemon(florizarre);
    
    teddy.AjoutPokemon(racaillou);
    teddy.AjoutPokemon(kabuto);
    teddy.AjoutPokemon(amonita);
    teddy.AjoutPokemon(kabutops);
    teddy.AjoutPokemon(grolem);
    teddy.AjoutPokemon(ptera);
    
    //LANCEMENT DU JEU
    int choix1;
    do {
        cout << "\n===== ACCUEIL  =====" << endl;
        cout << "1. Mon profil" << endl;
        cout << "2. Combattre" << endl;
        cout << "0. Quitter" << endl;
        cout << "Votre choix : ";
        cin >> choix1;
        cout<<endl;
        switch (choix1) {
            case 1:
                j1.AfficherJoueur();
                cout<<endl;
                j1.Statistiques();
                break;
            case 2:
                int choix2;
                do{
                    cout <<"\n  === PRET A ATTAQUER ==="<<endl;
                    cout << "   1. Affronter un gymnase" << endl;
                    cout << "   2. Affronter un Maitre" << endl;
                    cout << "   3. Changer l ordre de mes pokemons" << endl;
                    cout << "   0. Retour" << endl;
                    cout << "   Votre choix : ";
                    cin>>choix2;
                    cout<<endl;
                    switch(choix2){
                        case 1:
                        int choix3;
                        do{
                            cout<<"     == CHOIX DU GYMNASE =="<<endl;
                            cout << "       1. Gymnase Joliberges" << endl;
                            cout << "       2. Gymnase Verchamps" << endl;
                            cout << "       3. Gymnase Rivamar" << endl;
                            cout << "       4. Gymnase Vestigion" << endl;
                            cout << "       5. Gymnase Charbourg" << endl;
                            cout << "       0. Retour" << endl;
                            cout << "       Votre choix : ";
                            cin>>choix3;
                            
                            switch(choix3){
                                case 1:
                                    if(CombatLeader(j1,flavio)){
                                        if(j1.testBadge(flavio.getBadge()))
                                        {
                                            j1.getListeBadges().push_back(flavio.getBadge());
                                        }
                                    }
                                    break;
                                case 2:
                                    if(CombatLeader(j1,leon)){
                                        if(j1.testBadge(leon.getBadge())){
                                            j1.getListeBadges().push_back(leon.getBadge());
                                        }
                                        
                                    };
                                    break;
                                case 3:
                                    if(CombatLeader(j1,claude)){
                                        if(j1.testBadge(claude.getBadge())){
                                            j1.getListeBadges().push_back(claude.getBadge());
                                        }
                                    };
                                    break;
                                case 4:
                                    if(CombatLeader(j1,sandrina)){
                                        if(j1.testBadge(sandrina.getBadge())){
                                            j1.getListeBadges().push_back(sandrina.getBadge());
                                        }
                                    };
                                    break;
                                case 5:
                                    if(CombatLeader(j1,teddy)){
                                        if(j1.testBadge(teddy.getBadge())){
                                        j1.getListeBadges().push_back(teddy.getBadge());
                                        }
                                    }
                                    break;
                                case 0:
                                    break;
                                default:
                                    cout << "Choix invalide. Veuillez reessayer." << endl;
                            }
                        } while(choix3!=0);
                            break;
                        case 2:
                            if(j1.getListeBadges().size()==5)
                            {
                                cout << "Tu peux combattre le Grand Maitre" << endl;
                                CombatMaitre(j1,cynthia);
                            }
                            else{
                                cout << "Tu dois d'abord obtenir tous les badges :)"<<endl;
                            }
                            break;
                        case 3:
                            j1.changerEquipe();
                            break;
                        case 0:
                            break;
                        default:
                            cout << "Choix invalide. Veuillez reessayer." << endl;
                    }
                } while(choix2!=0);
                break;    
            case 0:
                break;
            default:
                cout << "Choix invalide. Veuillez reessayer." << endl;
        }

    } while (choix1 != 0);

    return 0;
}

