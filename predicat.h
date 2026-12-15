#ifndef PREDICAT_H
#define PREDICAT_H

/**
 * @file predicat.h
 * @brief header des différents fonction prédicat qui peuvent être utile dans plusieurs fichiés
 * @author Ransac Arthur
 * @date 2026-12-14
 */

#include <string>

using namespace std;

bool estCorrompu(const string strCheck,string & ligneCourante);
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);
bool isStringDigit(const string & ligne);

#endif // PREDICAT_H
