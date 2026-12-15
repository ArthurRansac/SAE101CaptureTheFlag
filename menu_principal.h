#ifndef MENU_PRINCIPAL_H
#define MENU_PRINCIPAL_H

/**
 * @file menu_principal.h
 * @brief header des différents fonction du menu principal
 * @author Ransac Arthur
 * @date 2026-12-14
 */


#include <type.h>


void pause(double duree);
string menuPrincipal(const parametres & params);
void GestionMenuPrincipal(const string choix,const parametres & params, vector<score> & ListeScores);
void LancerModeDepuisFichier(const parametres & params, vector<score> & ListeScores);
void afficherInfoDeplacementMenu(const parametres & params);
void afficheTop10Menu(const vector<score> & ListeScores);
void afficheSelectionModeDeJeu(const parametres & params, vector<score> & ListeScores);
void afficherRevenirAuMenuPrincipal();
void GestionCuseur(unsigned & posCurseur,const char c, const parametres & params);
bool GestionMenuChoixMode(const string choix,const parametres & params, vector<score> & ListeScores);

#endif // MENU_PRINCIPAL_H
