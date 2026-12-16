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


/**
 * @brief permet de gérer les déplacement du joueur en gérant les débordements et les collisions, Et l'incrémentation du nombre de coup et
 *  du compteur pour le cycle jour nuit et gestion de l'ouverture des portes et l'utilisation de TP / fait trop de truc à découper surment
 * @param mat la grille de notre labyrtinthe
 * @param deplacement le caractère appuyer par l'utilisateur
 * @param posJoueur position du joueur
 * @param nbCoup nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param compteurCoup pour compter vraiment le nombre de coup / déplacement contrairement à nbCoup
 * @param nbrCle le nombre de cle posséder par le joueur pour pouvoir savoir si on peut passer la porte et transférer à actualiseJoueur
 */
void bougeJeton (matrice2D & mat, char deplacement, position & posJoueur, ushort & nbCoup,const parametres & params, unsigned & compteurCoup,unsigned & nbrCle, Teleporteurs & mapTp)
{
    // on a 4 cas

    if (deplacement == params.toucheHaut)
    {
        if (posJoueur.ordonnee > 0 && (mat[posJoueur.ordonnee-1][posJoueur.abscisse] != params.symboleMur) )
        {

            if ( mat[posJoueur.ordonnee-1][posJoueur.abscisse] == params.symbolePorte && nbrCle > 0 ) // si on veut ouvrir une porte
            {
                --nbrCle;
                actualiseJoueur(mat, posJoueur, 0, -1, params,nbrCle );
                ++nbCoup;
                ++compteurCoup;
            }
            else if (mat[posJoueur.ordonnee-1][posJoueur.abscisse] == params.symboleTeleporteur)
            {
                actualiseJoueur(mat, posJoueur, 0, -1, params,nbrCle );
                posJoueur = mapTp[posJoueur];
                ++nbCoup;
                ++compteurCoup;
            }
            else if (mat[posJoueur.ordonnee-1][posJoueur.abscisse] != params.symbolePorte)
            {
                actualiseJoueur(mat, posJoueur, 0, -1, params,nbrCle );
                ++nbCoup;
                ++compteurCoup;
            }

        }

    }
    else if (deplacement == params.toucheBas)
    {
        if (posJoueur.ordonnee < mat.size()-1 && (mat[posJoueur.ordonnee+1][posJoueur.abscisse] != params.symboleMur) )
        {
            if ( mat[posJoueur.ordonnee+1][posJoueur.abscisse] == params.symbolePorte && nbrCle > 0 )
            {
                --nbrCle;
                actualiseJoueur(mat, posJoueur, 0, +1, params,nbrCle );
                ++nbCoup;
                ++compteurCoup;
            }
            else if (mat[posJoueur.ordonnee+1][posJoueur.abscisse] == params.symboleTeleporteur)
            {
                actualiseJoueur(mat, posJoueur, 0, +1, params,nbrCle );
                posJoueur = mapTp[posJoueur];
                ++nbCoup;
                ++compteurCoup;
            }
            else if (mat[posJoueur.ordonnee+1][posJoueur.abscisse] != params.symbolePorte)
            {
                actualiseJoueur(mat, posJoueur, 0, +1, params,nbrCle );
                ++nbCoup;
                ++compteurCoup;
            }


        }
    }
    else if (deplacement == params.toucheGauche)
    {
        if (posJoueur.abscisse > 0 && (mat[posJoueur.ordonnee][posJoueur.abscisse-1] != params.symboleMur) )
        {
            if ( mat[posJoueur.ordonnee][posJoueur.abscisse-1] == params.symbolePorte && nbrCle > 0 )
            {
                --nbrCle;
                actualiseJoueur(mat, posJoueur, -1, 0, params,nbrCle );
                ++nbCoup;
                ++compteurCoup;
            }
            else if (mat[posJoueur.ordonnee][posJoueur.abscisse-1] == params.symboleTeleporteur)
            {
                actualiseJoueur(mat, posJoueur, -1, 0, params,nbrCle );
                posJoueur = mapTp[posJoueur];
                ++nbCoup;
                ++compteurCoup;
            }
            else if ( mat[posJoueur.ordonnee][posJoueur.abscisse-1] != params.symbolePorte)
            {
                actualiseJoueur(mat, posJoueur, -1, 0, params,nbrCle );
                ++nbCoup;
                ++compteurCoup;
            }

        }
    }
    else if (deplacement == params.toucheDroite)
    {
        if (posJoueur.abscisse < mat[0].size()-1 && (mat[posJoueur.ordonnee][posJoueur.abscisse+1] != params.symboleMur) )
        {
            if ( mat[posJoueur.ordonnee][posJoueur.abscisse+1] == params.symbolePorte && nbrCle > 0 )
            {
                --nbrCle;
                actualiseJoueur(mat, posJoueur, +1, 0, params,nbrCle );
                ++nbCoup;
                ++compteurCoup;
            }
            else if (mat[posJoueur.ordonnee][posJoueur.abscisse+1] == params.symboleTeleporteur)
            {
                actualiseJoueur(mat, posJoueur, 1, 0, params,nbrCle );
                posJoueur = mapTp[posJoueur];
                ++nbCoup;
                ++compteurCoup;
            }
            else if ( mat[posJoueur.ordonnee][posJoueur.abscisse+1] != params.symbolePorte)
            {
                actualiseJoueur(mat, posJoueur, +1, 0, params,nbrCle );
                ++nbCoup;
                ++compteurCoup;
            }


        }
    }

}


/**
 * @brief permet de générer une matrice / grille du labyrinthe selon une taille donnée
 * @param mat la grille de notre labyrtinthe
 * @param nbLigne nombre de ligne de notre grille du labyrinthe
 * @param nbColumn nombre de colonne de notre grille du labyrinthe
 */
void initMatVide (matrice2D & mat, unsigned nbLigne, unsigned nbColumn )
{

    // initialisation vide
    mat.resize(nbLigne);
    for ( unsigned i = 0; i < mat.size() ; i = i + 1)
    {
        mat[i].resize(nbColumn);
    }
}

/**
 * @brief permet de générer un labyrinthe aléatoire à partir de différent parametres
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param nbLigne nombre de ligne de notre grille du labyrinthe
 * @param nbColumn nombre de colonne de notre grille du labyrinthe
 * @param positionJoueur position du joueur sur la grille
 * @param posDrapeau position du drapeau sur la grille
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 */
void initMat (matrice2D & mat, unsigned nbLigne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau, const parametres & params)
{
    initMatVide(mat, nbLigne, nbColumn);
    genererLabyrinthe(mat, nbLigne, nbColumn, posDrapeau, params);



    positionJoueur.abscisse = nbColumn-1;
    positionJoueur.ordonnee = 0;

}

/**
 * @brief permet de modifier la matrice après le déplacement du joueur en rempalcant par le bon élément l'ancienne position
 *  et faire bouger le joueur selon un décalage en abscisse et oronnée
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param posJoueur position du joueur sur la grille
 * @param x le décalage du joueur en abscisse pour se prochaine position
 * @param y le décalage du joueur en ordonnée pour se prochaine position
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param nbrCle incrémenter de 1 si jamais on marche sur une cle et avance et fait disparaitre la cle
 */
void actualiseJoueur(matrice2D & mat, position & posJoueur, int x, int y, const parametres & params, unsigned & nbrCle)
{
    // verif si on est sur une cle
    if (mat[posJoueur.ordonnee+y][posJoueur.abscisse+x] == params.symboleCle)
    {
        // rajoute 1 cle
        ++nbrCle;
    }
    cout << "debug " << mat[posJoueur.ordonnee][posJoueur.abscisse] << endl;
    if (mat[posJoueur.ordonnee][posJoueur.abscisse] == params.symboleJoueur)
        mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleVide;
    posJoueur.ordonnee += y;
    posJoueur.abscisse += x;
    if (mat[posJoueur.ordonnee][posJoueur.abscisse] != params.symboleTeleporteur)
        mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
}

/**
 * @brief permet crée une map / dictionnaire cle: valeur depuis un fichier config.yaml
 * @param nomFichier le nom du fichier config en .yaml avec le format 'cle: valeur' par ligne dedans
 * @param configDefaut est une config par défaut sur laquelle on va se baser et modifier dedans si la cle existe déjà ou ajouté sinon
 * @return on renvoie notre nouveau dictionnaire avec tout notre config pour être utilisé notamment dans le initParams
 */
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
            if (cle.size()>=3)
            {
                cle.resize(cle.size()-3);
                valeur = char(line[line.size()-1]);
                configResult[cle] = valeur;
            }
        }
    }


    return configResult;
}

/**
 * @brief va récupérer notre config par défaut dans un fichier .yaml et va modifier params avec les changements spécifiés
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param nomFichierConfig  le nom du fichier config en .yaml transféré à la fonction chargerConfigYAML
 */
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
    params.symboleCle = config["symboleCle"];
    params.symbolePorte = config["symbolePorte"];
}

/**
 * @brief Permet de lancer le jeu avec le mode aléatoire qui à besoin d'une taille pour générer aléatoirement un labyrinthe
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans la fonction lancementJeuOriginal
 */
void lancerModeAleatoire(const parametres & params, vector<score> & ListeScores)
{
    couleurPolice (kNoir);
    couleurFond(kBlanc);

    Teleporteurs mapTp;
    matrice2D mat;
    position joueur;
    position drapeau;
    ushort nbCoups (0);
    // choix
    string niveau;

    initMat(mat, params.nbrL, params.nbrC, joueur, drapeau, params);
    niveau = "rand" + to_string(params.nbrC) + 'x' + to_string(params.nbrL); // utilisation de to_string pour la concaténation https://en.cppreference.com/cpp/string/basic_string/to_string
    ajouterDesPorteEtCleDansLeLabyrinthe(mat,params, joueur);
    mapTp = ajouterDesTeleporteursDansLeLabyrinthe(mat,params);

    // lancement du jeu en fonction du mode later car en aléatoire ptetre on aura plusieur sous mode à voir.
    lancementJeuOriginal(mat,joueur,drapeau, nbCoups, niveau,params, ListeScores, mapTp);
}


/**
 * @brief Permet de lancer le jeu avec le mode campagne qui va lancer plusieur niveau à la suite qui sont prédéfinis dans un dossier campagne/
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans la fonction lancementJeuOriginal
 */
void lancerModeCampagne(const parametres & params, vector<score> & ListeScores)
{
    couleurPolice (kNoir);
    couleurFond(kBlanc);

    matrice2D mat;
    position joueur;
    position drapeau;
    Teleporteurs mapTp;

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
        lancementJeuOriginal(mat,joueur,drapeau, nbCoups, nomFichier,params, ListeScores,mapTp);
    }
    cout << "bien joueur vous avez réussi la campagne" << endl;


}

/**
 * @brief Permet de lancer le jeu avec le mode campagne qui va lancer plusieur niveau à la suite qui sont prédéfinis dans un dossier campagne/
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param ListeScores pour être transféré dans la fonction lancementJeuOriginal
 */
void lancerModeDepuisFichier(const parametres & params, vector<score> & ListeScores)
{

    couleurPolice (kNoir);
    couleurFond(kBlanc);

    matrice2D mat;
    position joueur;
    position drapeau;
    ushort nbCoups (0);
    Teleporteurs mapTp;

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
    lancementJeuOriginal(mat,joueur,drapeau, nbCoups, niveau,params, ListeScores,mapTp);

}

/**
 * @brief permet de gérer le cycle jour nuit qui change tout les 10 coup et modifier la bouillard de guerre en conséquence
 * @param compteurCoup pour compter vraiment le nombre de coup / déplacement contrairement à nbCoup
 * @param estJour permet de savoir si il fait jour ou pas vrai si oui faux sinon
 * @param rayonBrouillardDeGuerre la taille de vision autours du joueur qui change ici en fonction de jour nuit
 */
void gestionCycleJourNuit(unsigned & compteurCoup, bool & estJour, unsigned & rayonBrouillardDeGuerre)
{
    if (compteurCoup%10 == 0)
    {
        estJour = !(estJour != false);
    }
    if (estJour)
        rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreJourDefaut;
    else
        rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreNuitDefaut;
}

/**
 * @brief affiche UI dont le nom du niveau actuel et les informations nécessaire en jeu (ou debug)
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param joueur position du joueur sur la grille
 * @param niveau une string étant le nom du fichier d'ou viens le niveau ou un nom si généré par aléatoire <randXxY>
 * @param nbCoups nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 * @param estJour permet de savoir si il fait jour ou pas vrai si oui faux sinon
 * @param rayonBrouillardDeGuerre la taille de vision autours du joueur qui change ici en fonction de jour nuit
 * @param nbrCle le nombbre de cle détenu par le joueur pour pouvoir lui afficher
 */
void afficherUiEtLabyrinthe(const matrice2D & mat,const position & joueur,const ushort & nbCoups, const string niveau,
                            const parametres & params, const unsigned rayonBrouillardDeGuerre, const bool & estJour, const unsigned & nbrCle)
{
    cout << "niveau : " << niveau << endl;
    afficheMatrice2D(mat, params, rayonBrouillardDeGuerre, joueur);
    cout << "nb coup: " << nbCoups << endl;
    //cout << "compteurJourNuit :" << compteurCoup << endl;
    cout << "est Jour: " << estJour << endl;
    cout << "nbr cle: " << nbrCle << endl;

}

/**
 * @brief lance le jeu de base en fonction de plusieurs paramêtre, est une fonction générique permettant
 * @param mat la grille de notre labyrtinthe pour qui va être reset et initilisée
 * @param joueur position du joueur sur la grille
 * @param drapeau position du drapeau sur la grille
 * @param nbCoups nombre de coup joueur peut être actualiser selon les pénalité donc son nom est plutot le score final en vrai
 * @param niveau une string étant le nom du fichier d'ou viens le niveau ou un nom si généré par aléatoire <randXxY>
 * @param params la config par défaut et chargée depuis config.yaml pour accéder au différentes touches et symboles configurés
 */
void lancementJeuOriginal(matrice2D & mat,position & joueur, position & drapeau, ushort & nbCoups, const string niveau, const parametres & params, vector<score> & ListeScores,Teleporteurs & mapTp)
{
    unsigned rayonBrouillardDeGuerre = kRayonBrouillardDeGuerreJourDefaut;
    unsigned nbrCle = 0;
    bool estJour = true;
    //clearScreen();
    afficherUiEtLabyrinthe(mat, joueur, nbCoups, niveau, params, rayonBrouillardDeGuerre,estJour,nbrCle);


    unsigned compteurCoup (0); // car le nbCoups va être réduit ou modifié en fonction de pénalités donc il faut un autre compteur
    for (;!(joueur == drapeau);)
    {

        char c =getch();
        bougeJeton(mat,c ,joueur, nbCoups, params, compteurCoup, nbrCle,mapTp);
        gestionCycleJourNuit(compteurCoup, estJour, rayonBrouillardDeGuerre);
        clearScreen();
        afficherUiEtLabyrinthe(mat, joueur, nbCoups, niveau, params,rayonBrouillardDeGuerre,estJour,nbrCle);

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

