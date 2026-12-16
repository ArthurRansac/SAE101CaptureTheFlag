#ifndef AFFICHAGE_H
#define AFFICHAGE_H

/**
 * @file affichage.h
 * @brief header de l'affichage
 * @author Ransac Arthur
 * @date 2026-12-10
 */

#include <type.h>

char getch();
void clearScreen ();
void couleurPolice (const unsigned & coul) ;
void couleurFond (const unsigned & coul);
void afficheMatrice2D (const matrice2D & mat, const parametres & params,const unsigned rayonBrouillardDeGuerre, const position & posJoueur);
void afficherDansUneBox(const string Ktext, const unsigned KbordureW,const unsigned KbordureH, const unsigned KcoulPolice, const unsigned KcoulFond);
void afficherPlusieursBoxCoteACote(const vector<string> VecKtext,  vector<unsigned> VecKbordureW, vector<unsigned> VecKbordureH,
                                    const vector<unsigned> VecKcoulPolice, const vector<unsigned> VecKcoulFond,const string decalageAdroite = "");

void afficherLigneSymbole(const unsigned nbrCar,char car,string decalageAdroite, string prefix,string suffix);

#endif // AFFICHAGE_H
