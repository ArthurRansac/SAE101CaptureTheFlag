#ifndef SCORES_H
#define SCORES_H


/**
 * @file scores.h
 * @brief header pour les différentes fonctions qui gère le score persistant avec fichier yaml
 * @author Ransac Arthur
 * @date 2026-12-13
 */

#include <type.h>
#include <vector>
#include <string>
vector<score> chargerScores (const string & nomFichier);
void ajouterScore (vector<score> & listeScores, const score & nouveauScore);
bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores);
bool comparePourTrieNbCoup(score s1, score s2);
void triListeScore(vector<score> & listeScores);
void afficherTop10 (const vector<score> & listeScores);
string recupStringDepuisScore(const string & choixParam, const unsigned index, const vector<score> & listeScores);
void afficherLigneDepuisScore(const string & choixParam, const vector<score> & listeScores);

#endif // SCORES_H
