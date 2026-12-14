/**
 * @file menu_principale.cpp
 * @brief gestion du menu principal avec des boutons
 * @author Ransac Arthur
 * @date 2026-12-13
 */

#include <menu_principal.h>
#include <constantes.h>
#include <affichage.h>
#include <iostream>
#include <ctime>
#include <random>
#include <scores.h>
#include <jeu.h>

using namespace std;



void pause(double duree) // en seconde peut être utile à voir
{
    while (time(NULL) < duree){}
}

string menuPrincipal(const parametres & params)
{

    unsigned posCurseur (0);
    couleurPolice(kNoir);
    couleurFond(kBlanc);

    vector<unsigned> BorduresW {13,8,1,4};
    vector<unsigned> BorduresH {1,2,8,1};
    vector<unsigned> CouleursPolice {kMagenta,kNoir,kRouge,kCyan};
    vector<unsigned> CouleursFond {kVert,kMagenta,kCyan,kRouge};

    clearScreen();
    for (;;)
    {

        afficherInfoDeplacementMenu(params);

        unsigned garderAncienCouleur = CouleursFond[posCurseur];
        CouleursFond[posCurseur] = kCouleurSelection;
        afficherPlusieursBoxCoteACote(TextsBoutonMenuPrincipale,BorduresW,BorduresH,CouleursPolice,CouleursFond);
        CouleursFond[posCurseur] = garderAncienCouleur;

        char c;
        c = getch(); // regarde si on donne une instruction
        GestionCuseur(posCurseur,c,params);
        if (c == params.toucheSelect)
            return TextsBoutonMenuPrincipale[posCurseur];
        clearScreen();
    }
}

void afficherInfoDeplacementMenu(const parametres & params)
{
    // afficher les instructions du menu (touches) la concaténation est un peu débile car il faut pas de constante et tt entre string et char
    string infoMenuTmp = " (<-) : ";
    string infoMenu = infoMenuTmp + params.toucheGauche;
    infoMenuTmp = " | (->) : ";
    infoMenu += infoMenuTmp + params.toucheDroite;
    infoMenuTmp = " | (Selection) : ";
    infoMenu += infoMenuTmp + params.toucheSelect;

    afficherDansUneBox(infoMenu,2,2, kCyan,kMagenta);
}


void GestionCuseur(unsigned & posCurseur,const char c, const parametres & params)
{
    if (c == params.toucheDroite)
        posCurseur+=1;
    if (c == params.toucheGauche)
        posCurseur-=1;
    posCurseur=posCurseur%TextsBoutonMenuPrincipale.size();
}


void GestionMenuPrincipal(const string choix,const parametres & params, vector<score> & ListeScores)
{
    if (choix == TextsBoutonMenuPrincipale[0])
    {
        // lancement de sélection des différents mode de jeu
        afficheSelectionModeDeJeu(params,ListeScores);
    }
    if (choix == TextsBoutonMenuPrincipale[2])
    {
        afficheTop10Menu(ListeScores);
    }
}

void afficherRevenirAuMenuPrincipal()
{
    afficherDansUneBox("(revenir au menu principal) : ?", 1, 2, kCyan,kMagenta);
}


void afficheTop10Menu(const vector<score> & ListeScores)
{
    afficherTop10(ListeScores);
    afficherRevenirAuMenuPrincipal();
    getch();
}

void afficheSelectionModeDeJeu(const parametres & params,vector<score> & ListeScores)
{
    vector<unsigned> BorduresW {13,8,1,1};
    vector<unsigned> BorduresH {1,2,3,4};
    vector<unsigned> CouleursPolice {kMagenta,kRouge,kCyan,kBlanc};
    vector<unsigned> CouleursFond {kVert,kCyan,kRouge,kNoir};

    unsigned posCurseur (0);

    clearScreen();
    for (;;)
    {

        afficherInfoDeplacementMenu(params);


        unsigned garderAncienCouleur = CouleursFond[posCurseur];
        CouleursFond[posCurseur] = kCouleurSelection;
        afficherPlusieursBoxCoteACote(TextsBoutonModeJeu, BorduresW,BorduresH,CouleursPolice,CouleursFond);
        CouleursFond[posCurseur] = garderAncienCouleur;

        cout << posCurseur << endl;
        char c;
        c = getch();
        GestionCuseur(posCurseur,c,params);

        if (c == params.toucheSelect)
        {
            if (!GestionMenuChoixMode(TextsBoutonModeJeu[posCurseur],params,ListeScores))
                return;
        }
        clearScreen();
    }

}

bool GestionMenuChoixMode(const string choix,const parametres & params, vector<score> & ListeScores)
{
    if (choix == TextsBoutonModeJeu[0])
    {
        // lancement du jeu
        LancerModeAleatoire(params,ListeScores);
        return false;
    }
    if (choix == TextsBoutonModeJeu[1])
    {
        // lancement du jeu
        LancerModeDepuisFichier(params,ListeScores);
        return false;
    }
    if (choix == TextsBoutonModeJeu[3])
    {
        // faut revenir au menu principale
        return false;
    }
    return true;
}

