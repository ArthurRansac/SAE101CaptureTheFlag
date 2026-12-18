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




void lancementJeuOriginal(matrice2D & mat,position & joueur, position & drapeau, ushort & nbCoups, const std::string niveau, const parametres & params, std::vector<score> & ListeScores,Teleporteurs & mapTp);

void actualiseJoueur(matrice2D & mat, position & pos, int x, int y, const parametres & params, unsigned & nbrCle);

void gestionCollisionEtInteractionObjet(matrice2D & mat, position & posJoueur, int x, int y, const parametres & params, unsigned & nbrCle, const unsigned & seuilFin,
                                        const int & seuilDeb, ushort & nbCoup, unsigned & compteurCoup, Teleporteurs & mapTp,const unsigned & posElemAVerif);

void gestionCycleJourNuit(unsigned & compteurCoup, bool & estJour);

void lancerModeCampagne(const parametres & params, std::vector<score> & ListeScores);

void lancementJeuOriginal(matrice2D & mat,position & joueur, position & drapeau, ushort & nbCoups,
                          const std::string niveau, const parametres & params, std::vector<score> & ListeScores, Teleporteurs & mapTp);

void lancerModeAleatoire(const parametres & params, std::vector<score> & ListeScores,const std::string & choix);

void lancerModeDepuisFichier(const parametres & params, std::vector<score> & ListeScores);

void gestionScoreFinPartie(std::vector<score> & ListeScores,const ushort & nbCoups,const std::string & niveau);

void lancementJeu2joueur(matrice2D & mat,position & joueur, position & drapeau, ushort & nbCoups, const std::string niveau, const parametres & params, std::vector<score> & ListeScores,Teleporteurs & mapTp);

#endif // JEU_H
