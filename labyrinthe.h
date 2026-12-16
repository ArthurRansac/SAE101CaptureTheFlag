#ifndef LABYRINTHE_H
#define LABYRINTHE_H

/**
 * @file labyrinthe.h
 * @brief header des différentes fonction pour générer le labyrinthe
 * @author Alain Casali
 * @date 2026-12-10
 */

#include <type.h>


bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);

void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & posDrapeau, const parametres & params);

bool placerUnElementDansMat(matrice2D & mat, const position & posElem, const char symbol);

bool estCorrompu(string strCheck, string & ligneCourante);

bool recupUnePosition(position & pos,ifstream & ifs, string & ligneCourante);

bool recupUnsignedNbrDepuisLigne(unsigned & n,ifstream & ifs, const string prefix);

bool rempliMat(const unsigned nbrL, const unsigned nbrC,ifstream & ifs, matrice2D & mat, const parametres & params);

bool initJeuFichier (const string & nomFichier,
                    matrice2D & mat,
                    position & posJoueur,
                    position & posDrapeau,
                    const parametres & params);

bool a2VoisinOuPlus(const matrice2D & mat,const position & pos, const parametres & params);

void ajouterDesPorteEtCleDansLeLabyrinthe(matrice2D & mat,const parametres & params,const position & posJoueur);

Teleporteurs ajouterDesTeleporteursDansLeLabyrinthe(matrice2D & mat,const parametres & params);

unsigned compterLeNbrDeVideDansLabyrinthe(const matrice2D & mat, const parametres & params);

position choisirUnePositionAleatoireDansLeLabyrinthe(const matrice2D & mat);



#endif // LABYRINTHE_H
