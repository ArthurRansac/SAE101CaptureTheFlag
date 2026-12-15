/**
 * @file jeu.cpp
 * @brief le fonctionnement du jeu (joueur et initialisation)  à l'aide du tp13/10
 * @author Ransac Arthur
 * @date 2026-12-7
 */

#include <jeu.h>
#include <type.h>
#include <constantes.h>
#include <iostream>
#include <labyrinthe.h>
#include <map>
#include <fstream>
#include <affichage.h>
#include <predicat.h>
#include <scores.h>

using namespace std;

void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup,const parametres & params, unsigned & compteurCoup)
{
    // on a 4 cas

    if (deplacement == params.toucheHaut)
    {
        if (pos.ordonnee > 0 && (mat[pos.ordonnee-1][pos.abscisse] != params.symboleMur) )
        {
            actualiseJoueur(mat, pos, 0, -1, params);
            ++nbCoup;
            ++compteurCoup;
        }

    }
    else if (deplacement == params.toucheBas)
    {
        if (pos.ordonnee < mat.size()-1 && (mat[pos.ordonnee+1][pos.abscisse] != params.symboleMur) )
        {
            actualiseJoueur(mat, pos, 0, 1, params);
            ++nbCoup;
            ++compteurCoup;

        }
    }
    else if (deplacement == params.toucheGauche)
    {
        if (pos.abscisse > 0 && (mat[pos.ordonnee][pos.abscisse-1] != params.symboleMur) )
        {
            actualiseJoueur(mat, pos, -1, 0, params);
            ++nbCoup;
            ++compteurCoup;

        }
    }
    else if (deplacement == params.toucheDroite)
    {
        if (pos.abscisse < mat[0].size()-1 && (mat[pos.ordonnee][pos.abscisse+1] != params.symboleMur) )
        {
            actualiseJoueur(mat, pos, 1, 0, params);
            ++nbCoup;
            ++compteurCoup;

        }
    }

}


void initMatVide (matrice2D & mat, unsigned nbLigne, unsigned nbColumn )
{

    // initialisation vide
    mat.resize(nbLigne);
    for ( unsigned i = 0; i < mat.size() ; i = i + 1)
    {
        mat[i].resize(nbColumn);
    }
}

void initMat (matrice2D & mat, unsigned nbLigne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau, const parametres & params)
{


    initMatVide(mat, nbLigne, nbColumn);
    genererLabyrinthe(mat, nbLigne, nbColumn, posDrapeau, params);

    positionJoueur.abscisse = nbColumn-1;
    positionJoueur.ordonnee = 0;

}

void actualiseJoueur(matrice2D & mat, position & pos, int x, int y, const parametres & params)
{
    mat[pos.ordonnee][pos.abscisse] = params.symboleVide;
    pos.ordonnee += y;
    pos.abscisse += x;
    mat[pos.ordonnee][pos.abscisse] = params.symboleJoueur;
}

bool operator==(const position & p1, const position & p2){
    return p1.abscisse==p2.abscisse && p1.ordonnee==p2.ordonnee;
}



map<string, char> chargerConfigYAML (const string & nomFichier,
                                    const map<string, char> & configDefaut)
{

    map<string, char> configResult = configDefaut; // semble bien créer une copie
    ifstream ifs;
    ifs.open(nomFichier);

    if (!ifs.is_open())
    {
        cout << "erreur le fichier existe pas" << endl;
        return configResult;
    }

    for ( ;!ifs.eof() ;)
    {

        string line;
        getline(ifs, line);
        // partie pour séparer cle valeur
        if (!ifs.eof())
        {
            string cle;
            char valeur;
            for (const char c : line)
                cle += c;
            // sachant que valeur est un char
            cle.resize(cle.size()-3);
            valeur = char(line[line.size()-1]);
            configResult[cle] = valeur;
        }
    }


    return configResult;
}
#include <iostream>

void initParams (parametres & params, const string & nomFichierConfig)
{
    map <string, char> config;
    config = chargerConfigYAML(nomFichierConfig, kConfigDefaut);
    params.toucheHaut = config["toucheHaut"];
    params.toucheBas = config["toucheBas"];
    params.toucheGauche = config["toucheGauche"];
    params.toucheDroite = config["toucheDroite"];
    params.symboleJoueur = config["symboleJoueur"];
    params.symboleDrapeau = config["symboleDrapeau"];
    params.toucheSelect = config["toucheSelect"];
}


void lancerModeAleatoire(const parametres & params, vector<score> & ListeScores)
{
    couleurPolice (kNoir);
    couleurFond(kBlanc);

    matrice2D mat;
    position joueur;
    position drapeau;
    ushort nbCoups (0);
    // choix
    string niveau;

    unsigned nbrL;
    unsigned nbrC;
    string Tmp;

    cout << "donner le nbr de ligne(impaire):";
    for (cin >> Tmp;!isStringDigit(Tmp) || unsigned(stoi(Tmp))%2!=1; cin >> Tmp)
        cout << "faut donner un nbr impaire enft" << endl;
    nbrL = unsigned(stoi(Tmp));

    cout << "donner le nbr de colonne(impaire):";
    for (cin >> Tmp;!isStringDigit(Tmp) || unsigned(stoi(Tmp))%2!=1; cin >> Tmp)
        cout << "faut donner un nbr impaire enft" << endl;
    nbrC = unsigned(stoi(Tmp));

    initMat(mat, nbrL, nbrC, joueur, drapeau, params);
    niveau = "rand" + to_string(nbrC) + 'x' + to_string(nbrL); // utilisation de to_string pour la concaténation https://en.cppreference.com/cpp/string/basic_string/to_string

    // lancement du jeu en fonction du mode later car en aléatoire ptetre on aura plusieur sous mode à voir.
    lancementJeuOriginal(mat,joueur,drapeau, nbCoups, niveau,params, ListeScores);

}


void lancerModeCampagne(const parametres & params, vector<score> & ListeScores)
{
    couleurPolice (kNoir);
    couleurFond(kBlanc);

    matrice2D mat;
    position joueur;
    position drapeau;


    clearScreen();


    for (const string & nomFichier : TextsNomFichiersCampagne)
    {
        ushort nbCoups (0); // on reset bien le nombre de coup à chaque lancement de niveau

        // lancement du jeu en fonction du mode later car en aléatoire ptetre on aura plusieur mode à voir.
        if (!initJeuFichier(nomFichier, mat, joueur, drapeau, params))
        {
            cout << "le fichier " << nomFichier << " est corrompu" << "on passe au prochaine niveau de la campagne" ;
            continue;
        }
        lancementJeuOriginal(mat,joueur,drapeau, nbCoups, nomFichier,params, ListeScores);
    }
    cout << "bien joueur vous avez réussi la campagne" << endl;


}

void lancerModeDepuisFichier(const parametres & params, vector<score> & ListeScores)
{

    couleurPolice (kNoir);
    couleurFond(kBlanc);

    matrice2D mat;
    position joueur;
    position drapeau;
    ushort nbCoups (0);
    // choix
    string niveau;

    clearScreen();
    bool loadSucces = false;
    for (;!loadSucces;)
    {

        string nomFichier;
        cout << "donner le nom du fichier pour le load:" << endl;
        cin >> nomFichier;
        loadSucces = initJeuFichier(nomFichier, mat, joueur, drapeau, params);
        niveau = nomFichier;
    }

    // lancement du jeu en fonction du mode later car en aléatoire ptetre on aura plusieur mode à voir.
    lancementJeuOriginal(mat,joueur,drapeau, nbCoups, niveau,params, ListeScores);

}


void gestionCycleJourNuit(unsigned & compteurCoup, bool & estJour, unsigned & rayonBrouillardDeGuerre)
{
    if (compteurCoup%10 == 0)
    {
        estJour = !(estJour != false);
    }
    if (estJour)
        rayonBrouillardDeGuerre = 3;
    else
        rayonBrouillardDeGuerre = 1;
}


void afficherUiEtLabyrinthe(const matrice2D & mat,const position & joueur,const ushort & nbCoups, const string niveau,
                            const parametres & params, const unsigned rayonBrouillardDeGuerre, const bool & estJour)
{
    cout << "niveau : " << niveau << endl;
    afficheMatrice2D(mat, params, rayonBrouillardDeGuerre, joueur);
    cout << "nb coup: " << nbCoups << endl;
    //cout << "compteurJourNuit :" << compteurCoup << endl;
    cout << "est Jour: " << estJour << endl;
}

void lancementJeuOriginal(matrice2D & mat,position & joueur, position & drapeau, ushort & nbCoups, const string niveau, const parametres & params, vector<score> & ListeScores)
{
    unsigned rayonBrouillardDeGuerre (3);
    bool estJour = true;
    clearScreen();
    afficherUiEtLabyrinthe(mat, joueur, nbCoups, niveau, params, rayonBrouillardDeGuerre,estJour);


    unsigned compteurCoup (0); // car le nbCoups va être réduit ou modifié en fonction de pénalités donc il faut un autre compteur
    for (;!(joueur == drapeau);)
    {

        char c =getch();
        bougeJeton(mat,c ,joueur, nbCoups, params, compteurCoup);
        gestionCycleJourNuit(compteurCoup, estJour, rayonBrouillardDeGuerre);
        clearScreen();
        afficherUiEtLabyrinthe(mat, joueur, nbCoups, niveau, params,rayonBrouillardDeGuerre,estJour);

    }
    clearScreen();
    cout << "gagné" << endl;

    // part score
    string pseudo;
    // il faut une gestion du pseudo pour éviter aussi une taille trop grande
    cout << "donner un pseudo(sans espace):" << endl;
    cin >> pseudo;

    // ajouter le nouveau score
    ajouterScore(ListeScores, score{pseudo, nbCoups, niveau});
    // trier la listeScores et la resize à 10

    triListeScore(ListeScores);

    sauvegarderScores("scores.yaml" ,ListeScores);

    afficherTop10(ListeScores);
}
