#ifndef PREDICAT_H
#define PREDICAT_H

#include <string>

using namespace std;

bool estCorrompu(string strCheck, string & ligneCourante);
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);
bool isStringAlpha(const string & ligne);

#endif // PREDICAT_H
