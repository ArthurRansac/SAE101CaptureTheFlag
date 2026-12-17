#ifndef CHARGEMENT_FICHIER_H
#define CHARGEMENT_FICHIER_H

#include <type.h>

std::map<std::string, char> chargerConfigYAML (const std::string & nomFichier,
                                    const std::map<std::string, char> & configDefaut);
void initParams (parametres & params, const std::string & nomFichierConfig);

bool recupUnePosition(position & pos,std::ifstream & ifs, std::string & ligneCourante);

bool recupUnsignedNbrDepuisLigne(unsigned & n,std::ifstream & ifs, const std::string prefix);

bool rempliMat(const unsigned nbrL, const unsigned nbrC,std::ifstream & ifs, matrice2D & mat, const parametres & params);

bool initJeuFichier (const std::string & nomFichier,
                    matrice2D & mat,
                    position & posJoueur,
                    position & posDrapeau,
                    const parametres & params,
                    Teleporteurs & mapTp);

std::vector<score> chargerScores (const std::string & nomFichier);

void lireEtAfficherUnFichier(const std::string & nomFichier);

#endif // CHARGEMENT_FICHIER_H
