#ifndef JEU_H
#define JEU_H

/**
 * @file jeu.h
 * @brief header des fonctions qui gère le jeu
 * @author Ransac Arthur
 * @date 2026-12-10
 */

#include <type.h>
#include <constantes.h>
#include <iostream>

using namespace std;


void bougeJeton (matrice2D & mat, char deplacement, position & posJoueur, ushort & nbCoup,const parametres & params, unsigned & compteurCoup,unsigned & nbrCle, Teleporteurs & mapTp);
void initMatVide (matrice2D & mat, unsigned nbLigne, unsigned nbColumn );
void initMat (matrice2D & mat, unsigned nbLigne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau, const parametres & params);
void actualiseJoueur(matrice2D & mat, position & pos, int x, int y, const parametres & params, unsigned & nbrCle);
map<string, char> chargerConfigYAML (const string & nomFichier,
                    const map<string, char> & configDefaut);
void initParams (parametres & params, const string & nomFichierConfig);
void gestionCycleJourNuit(unsigned & compteurCoup, bool & estJour);
void lancerModeCampagne(const parametres & params, vector<score> & ListeScores);
void lancementJeuOriginal(matrice2D & mat,position & joueur, position & drapeau, ushort & nbCoups, const string niveau, const parametres & params, vector<score> & ListeScores, Teleporteurs & mapTp);
void lancerModeAleatoire(const parametres & params, vector<score> & ListeScores);
void lancerModeDepuisFichier(const parametres & params, vector<score> & ListeScores);
void afficherUiEtLabyrinthe(const matrice2D & mat,const position & joueur,const ushort & nbCoups, const string niveau,
                            const parametres & params, const unsigned rayonBrouillardDeGuerre, const bool & estJour, const unsigned & nbrCle);


#endif // JEU_H
