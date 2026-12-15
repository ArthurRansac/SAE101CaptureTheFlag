/**
 * @file affichage.cpp
 * @brief tout ce qui est liée à l'affichage, aide du tp10
 * @author Ransac Arthur
 * @date 2026-12-7
 */

#include <affichage.h>
#include <iostream>
#include <constantes.h>
#include <type.h>
#include <termios.h>
#include <unistd.h>
#include <algorithm>
#include <cmath> // abs

using namespace std;

/**
 * @brief Fonction POSIX pour lire un caractère sans Entrée et sans l'afficher
 * @author Alain Casali
 */
char getch() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}




void clearScreen () {
    cout << "\033[H\033[2J";
}

void couleurPolice (const unsigned & coul)
{
    cout << "\033[" << coul <<"m";
}

void couleurFond (const unsigned & coul) // changement des couleurs du fond sur les meme const que les changement des couleurs de la police avec le cas 0 qui doit être pris en compte
{
    if (coul == 0)
        cout << "\033[" << coul <<"m";
    else
        cout << "\033[" << coul+10 <<"m";
}

void afficheMatrice2D (const matrice2D & mat, const parametres & params,const unsigned rayonBrouillardDeGuerre, const position & posJoueur)
{
    cout << '|';
    for (unsigned k (0); k < mat[0].size(); k = k + 1)  // on peut se premettre de mettre k[0] car tout les la grille est rectangulaire
        cout << "-";
    cout << '|' << endl;

    for (unsigned i (0); i < mat.size(); i = i + 1)
    {
        cout << '|';
        for (unsigned j (0); j < mat[i].size(); j = j + 1)
        {
            if (mat[i][j] == params.symboleMur)
                couleurPolice(params.couleurMur);
            else if (mat[i][j] == params.symboleJoueur)
                couleurPolice(params.couleurJoueur);
            else if (mat[i][j] == params.symboleDrapeau)
                couleurPolice(params.couleurDrapeau);
            couleurFond(kBlanc);
            if (unsigned(abs(int(posJoueur.ordonnee)-int(i))+abs(int(posJoueur.abscisse)-int(j))) <= rayonBrouillardDeGuerre)
                cout << mat[i][j];
            else
            {
                couleurPolice(kReset);
                cout << '@';
            }
            couleurPolice(kReset);
            couleurFond(kBlanc);
        }
        cout << '|' << endl;
    }

    cout << '|';
    for (unsigned k2 (0); k2 < mat[0].size(); k2 = k2 + 1)  // on peut se premettre de mettre k[0] car tout les la grille est rectangulaire
        cout << "-";
    cout << '|' << endl;
}



// permet d'afficher de manière modulaire et stylé du texte pour faire des zones de texte ou des boutons
void afficherDansUneBox(const string Ktext, const unsigned KbordureW,const unsigned KbordureH, const unsigned KcoulPolice, const unsigned KcoulFond)
{

    for (unsigned i (0); i < 1+2+KbordureH*2; ++i)
    {

        cout << '|';
        couleurPolice(KcoulPolice);
        couleurFond(KcoulFond);
        if (i == (1+2+KbordureH*2)/2)
        {
            for (unsigned j (0); j < KbordureW*2; ++j)
                if (j==KbordureW)
                    cout << Ktext << ' ';
                else
                    cout << ' ';
        }
        else
        {
            for (unsigned j (0); j < Ktext.size()+KbordureW*2; ++j)
                if (i == 0 || i == 2+KbordureH*2)
                {
                    couleurFond(kBlanc);
                    couleurPolice(kNoir);
                    cout << '-';
                    couleurPolice(KcoulPolice);
                    couleurFond(KcoulFond);
                }
                else
                    cout << ' ';
        }
        couleurFond(kBlanc);
        couleurPolice(kNoir);
        cout << '|' << endl;

    }


}

bool compare2unsigned(const unsigned u1, const unsigned u2)
{
    return u1 > u2;
}


void afficherPlusieursBoxCoteACote(const vector<string> VecKtext,  vector<unsigned> VecKbordureW, vector<unsigned> VecKbordureH,
                                          const vector<unsigned> VecKcoulPolice, const vector<unsigned> VecKcoulFond,const string decalageAdroit)
{
    // trouver la plus grande borderH (0 accent dans VecKtext)
    vector<unsigned> VecTmp = VecKbordureH;
    sort(VecTmp.begin(),VecTmp.end(), compare2unsigned);
    unsigned KbordureHMax = VecTmp[0];

    for (unsigned i (0); i < 1+2+KbordureHMax*2; ++i)
    {
        cout << decalageAdroit;
        for (unsigned k (0); k < VecKtext.size(); ++k)
        {
            couleurPolice(kNoir);
            couleurFond(kBlanc);

            unsigned BordureMaxCoteACote;
            if ((k>0) && (VecKbordureH[k] < VecKbordureH[k-1]))
                BordureMaxCoteACote = VecKbordureH[k-1];
            else
                BordureMaxCoteACote = VecKbordureH[k];
            if (i >= (1+KbordureHMax)-(BordureMaxCoteACote)-1 && i <= (1+KbordureHMax)+(BordureMaxCoteACote)+1)
                cout << '|';
            else
                cout << ' ';

            if (i == (1+KbordureHMax))
            {
                couleurPolice(VecKcoulPolice[k]);
                for (unsigned j (0); j < VecKbordureW[k]*2+1; ++j)
                    if (j==VecKbordureW[k])
                    {
                        couleurFond(VecKcoulFond[k]);
                        cout << VecKtext[k];
                        /* // truc bizarre avec les accent qui compte pour plus de 1 caratere dans size je crois je laisse au cas ou on veut des accents
                        if (k == 0 || k == VecKtext.size()-1)
                        {
                            couleurFond(VecKcoulFond[k]);
                            cout << ' ';
                        }
                        */
                    }
                    else
                    {
                        couleurFond(VecKcoulFond[k]);
                        cout << ' ';
                        couleurFond(kBlanc);
                    }
            }
            else if (i >= (1+KbordureHMax)-(VecKbordureH[k])-1 && i <= (1+KbordureHMax)+(VecKbordureH[k])+1)
            {
                for (unsigned j (0); j < VecKtext[k].size()+VecKbordureW[k]*2; ++j)
                    if (i == (1+KbordureHMax)-(VecKbordureH[k])-1 || i == (1+KbordureHMax)+(VecKbordureH[k])+1)
                    {
                        couleurFond(kBlanc);
                        cout << '-';
                    }
                    else
                    {
                        couleurFond(VecKcoulFond[k]);
                        cout << ' ';
                    }
            }
            else
                for (unsigned j (0); j < VecKtext[k].size()+VecKbordureW[k]*2; ++j)
                    cout << ' ';
        }
        couleurPolice(kNoir);
        couleurFond(kBlanc);

        if (i >= (1+KbordureHMax)-(VecKbordureH[VecKtext.size()-1])-1 && i <= (1+KbordureHMax)+(VecKbordureH[VecKtext.size()-1])+1)
            cout << "|" << endl;
        else
            cout << ' ' << endl;
    }



}

