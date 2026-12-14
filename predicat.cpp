/**
 * @file predicat.cpp
 * @brief tout les prédicats estQlqchose qui peuvent être utile dans plusieur fichié
 * @author Ransac Arthur
 * @date 2026-12-13
 */

#include <predicat.h>
#include <iostream>
#include <string>

using namespace std;

bool estCorrompu(string strCheck, string & ligneCourante) // on part du principe qu'il y a un :
{
    string ligne = ligneCourante;
    size_t pos2point = ligne.find(':');
    if (pos2point > strCheck.size()+2)
        return true; // si on a pas de ':' dans la ligne au bon spot (indulgent) voir aucun ':'
    ligne.resize(pos2point);
    if (ligne != strCheck)
    {
        return true;
    }
    return false;
}


bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes) {
    return (ordonnee > 0 && ordonnee < static_cast<int>(nbLignes) - 1 &&
            abscisse > 0 && abscisse < static_cast<int>(nbColonnes) - 1);
}


bool isStringAlpha(const string & ligne)
{
    for (char car : ligne)
    {
        if (!isdigit(car))
            return false;
    }
    return true;
}