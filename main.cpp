/**
 * @file main.cpp
 * @brief Point d'entrée principal de l'application.  aide du tp13/10
 * @author Ransac Arthur
 * @date 2026-12-7
 */

#include <iostream>
#include <vector>
#include <cctype>
#include <algorithm>
#include <constantes.h>
#include <type.h>
#include <affichage.h>
#include <jeu.h>
#include <labyrinthe.h>
#include <string>
#include <scores.h>
#include <predicat.h>
#include <menu_principal.h>


using namespace std;




/**
 * @brief La boucle principale du jeu qui lance le menu principal et charge depuis les fichier config le reste est donc géré par le menu principal
 * @return 0 si pas d'erreur
 */
int main () {




    // charger les parametres depuis yaml
    parametres params;
    initParams(params, "config.yaml");
    // chager les scores
    vector<score> ListeScores;
    ListeScores = chargerScores("scores.yaml");

    for (;;)
    {
        string choixMenu = menuPrincipal(params);
        GestionMenuPrincipal(choixMenu, params,ListeScores);
    }

    return 0;
}



