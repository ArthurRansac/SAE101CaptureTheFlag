/**
 * @file labyrinthe.cpp
 * @brief création du labyrinthe à partir d'un fichier yaml, aide du tp13
 * @author Arthur Ransac
 * @date 10/12/2026
 */

#include <labyrinthe.h>
#include <constantes.h>
#include <random>
#include <stack>
#include <algorithm>
#include <type.h>
#include <fstream>
#include <iostream>
#include <string>
#include <jeu.h>
#include <affichage.h>
#include <chemin.h>
#include <cmath>
#include <predicat.h>


/**
 * @author Alain Casali
 */
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & posDrapeau, const parametres & params) {
    // 1. Initialiser toute la grille avec des murs
    labyrinthe.assign(nbLignes, ligne(nbColonnes, params.symboleMur));

    // Moteur aléatoire standard
    std::random_device generateurMateriel;
    std::mt19937 moteurAleatoire(generateurMateriel());

    // Déplacements cardinaux (haut, bas, gauche, droite) de 2 cases
    const int deltaOrdonnee[4] = {-2, 2, 0, 0};
    const int deltaAbscisse[4] = {0, 0, -2, 2};

    // 2. Point de départ pour creuser (abscisse = 1, ordonnee = 1)
    position depart = {nbColonnes-1, 1};
    labyrinthe[depart.ordonnee][depart.abscisse] = params.symboleVide;

    std::stack<position> pile;
    pile.push(depart);

    // 3. Boucle principale de retour sur trace (Backtracking)
    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        std::shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleOrdonnee = static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir];
            int nouvelleAbscisse = static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir];

            // Si la case à distance 2 est valide et n'a pas encore été visitée (est un mur)
            if (estValide(nouvelleOrdonnee, nouvelleAbscisse, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleOrdonnee][nouvelleAbscisse] == params.symboleMur) {

                unsigned murOrdonnee = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir] / 2);
                unsigned murAbscisse = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir] / 2);

                // Abattre le mur intermédiaire
                labyrinthe[murOrdonnee][murAbscisse] = params.symboleVide;

                // Ouvrir la nouvelle case
                position suivante = {
                    static_cast<unsigned>(nouvelleAbscisse),
                    static_cast<unsigned>(nouvelleOrdonnee)
                };
                labyrinthe[suivante.ordonnee][suivante.abscisse] = params.symboleVide;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        // Si aucune direction n'est possible, on dépile
        if (!aAvance) {
            pile.pop();
        }
    }

    // 4. Placer l'entrée (E) en haut et la sortie (S) en bas
    labyrinthe[0][nbColonnes-1] = params.symboleJoueur;

    // Cherche un passage ouvert sur l'avant-dernière ligne pour percer la sortie
    for (int col = static_cast<int>(nbColonnes) - 2; col >= 1; --col) {
        if (labyrinthe[nbLignes - 2][col] == params.symboleVide) {
            labyrinthe[nbLignes - 1][col] = params.symboleDrapeau;
            posDrapeau.abscisse = col;
            posDrapeau.ordonnee = nbLignes-1 ;
            break;
        }
    }
}





/**
 * @brief permet tout en évitant les erreurs de position qui dépasse la matrice de placer un symbole dans une case
 * @param mat la grille de notre labyrtinthe
 * @param posElem la position de l'élément à placer
 * @param symbol le symbol qui va être donner à cet élement
 * @return vrai si on arrive à placer l'élement et faux sinon donc la position récupérer dans le fichier yaml est fausse
 */
bool placerUnElementDansMat(matrice2D & mat, const position & posElem, const char symbol)
{
    if ( (posElem.ordonnee > mat.size()) || (posElem.abscisse > mat[0].size()) ) // utilisation de mat[0] car il devrait y avoir au moins 1x1
    {
        cout << "le fichier est corrompu" << endl;
        return false;
    }

    mat[posElem.ordonnee][posElem.abscisse] = symbol;
    return true;
}

/**
 * @brief permet de récupérer une position dans un fichier yaml avec la notation abscisse: 123  tout en gérant les erreurs potentiels
 *                                                                               ordonnee: 123
 * @param pos une position qui va recevoir les élements
 * @param ifs le lecteur du fichier pour pouvoir récuprer les lignes nécessaire avec getline(ifs, ligne)
 * @return vrai si l'extraction de la position fonctionne faut sinon
 * @bug ne prend pas en compte si la valeurs associé est pas un chiffre
 */
bool recupUnePosition(position & pos,ifstream & ifs)
{
    string ligne;
    // on peut pas utiliser recupUnsignedNbrDepuisLigne car il prend un ifs pour récup la prochaine ligne donc pas compatible
    getline(ifs, ligne);
    // vérification
    if (estCorrompu("  ordonnee", ligne))
        return false;
    pos.ordonnee = stoi(ligne.substr(ligne.find(':')+2));

    getline(ifs, ligne);
    // vérification
    if (estCorrompu("  abscisse", ligne))
        return false;
    pos.abscisse = stoi(ligne.substr(ligne.find(':')+2));

    return true;
}

/**
 * @brief permet de récupérer un nombre entier naturel sur la prochaine ligne avec vérification du prefix mais pas du type prefix: 123
 * @param n une référence de la variable qui va recevoir l'entier naturel récupéré
 * @param ifs le lecteur du fichier pour pouvoir récuprer les lignes nécessaire avec getline(ifs, ligne)
 * @param prefix une string pour comparer la première partie de la ligne du fichier yaml pour éviter des erreurs
 * @return vrai si l'extraction du nombre entier fonctionne faut sinon
 * @bug ne prend pas en compte si la valeurs associé est pas un chiffre
 */
bool recupUnsignedNbrDepuisLigne(unsigned & n,ifstream & ifs, const string prefix)
{
    string ligne;
    getline(ifs, ligne);
    // vérification
    if (estCorrompu(prefix, ligne))
        return false;
    n = unsigned(stoi(ligne.substr(ligne.find(':')+2))); // > 0

    return true;
}

/**
 * @brief on remplit la matrice en évitant tout débordement mais sans return false si jamais on a des lignes pas de la bonne taille
    dans ce cas la on remplit la ligne de vide pour garder la labyrinthe jouable et de bonne taille
    on s'arrete si jamais c'est la fin du fichier
 * @param nbrL le nombre de ligne de la grille donné dans plus tôt dans le fichier
 * @param nbrL le nombre de colonne de la grille donné dans plus tôt dans le fichier
 * @param ifs le lecteur du fichier pour pouvoir récuprer les lignes nécessaire avec getline(ifs, ligne)
 * @param mat la matrice qui a déjà les bone dimension
 * @param params la config récupérer depuis config.yaml pour pouvoir récupérer les symboles associés au mur et au vide (plus tard ennemi et autre)
 * @return vrai si on a réussi à écrire chaque le bon nombre de ligne sinon faux
 */
bool rempliMat(const unsigned nbrL, const unsigned nbrC,ifstream & ifs, matrice2D & mat, const parametres & params)
{
    string ligne;
    getline(ifs, ligne);
    unsigned i (0);
    for (; (i < nbrL && !ifs.eof() && ligne.size() == nbrC+2) ; ++i ) // +2 car on substr après pour éviter faire plusieurs fois
    {
        //cout << i << ligne << endl;
        ligne = ligne.substr(2);
        for (unsigned j (0) ; j < nbrC ; ++j)
        {
            if (ligne[j] == '#')
                mat[i][j] = params.symboleMur;
            else  // on prend en compte tt le reste comme vide on va pas faire une erreur pour ça
                mat[i][j] = params.symboleVide;
        }
        getline(ifs, ligne);
    }
    if (i != nbrL)  // si on arrive à la fin de la boucle c'est que tt va bien
    {
        cout << "le fichier est corrompu" << endl;
        return false;
    }
    return true;
}

/**
 * @brief     va initialiser si on a les bon nom (ex: si <JOueur> au lieu de <joueur:> on accepte pas).
 *            les bon espacement avant et après le ':' qui est le caratere de séparation, et bon type (évite pas trop les négatif)
 *            il faut garder l'ordre sans sauter de ligne :
 *       nbLignes: 7
 *       nbColonnes: 11
 *       joueur:
 *         ordonnee: 1
 *         abscisse: 1
 *       drapeau:
 *         ordonnee: 5
 *         abscisse: 9
*        nbClePorte: 0
 *       grille:
 *         ...
 *
 * @param nomFichier le nombre de ligne de la grille donné dans plus tôt dans le fichier
 * @param mat la grille du jeu qui va être initialisé et rempli depuis le fichier niveauX.yaml
 * @param posJoueur la position du joueur qui va être modifié avec le fichier niveauX.yaml
 * @param posDrapeau la position du drapeau qui va être modifié avec le fichier niveauX.yaml
 * @param params la config récupérer depuis config.yaml pour pouvoir la transférer à différentes fonctions qui en on besoin
 * @return vrai si on a réussi chargé depuis le fichier on peut donc lancer le jeu sinon faux et on redemande un nom de fichier
 */
bool initJeuFichier (const string & nomFichier,
                    matrice2D & mat,
                    position & posJoueur,
                    position & posDrapeau,
                    const parametres & params)
{

    ifstream ifs;
    ifs.open(nomFichier);
    if (!ifs.is_open())
    {
        cout << "le fichier existe pas " << endl;
        return false;
    }

    string ligneCourante;
    // nbr ligne
    unsigned nbrL;
    if (!recupUnsignedNbrDepuisLigne(nbrL, ifs , "nbLignes"))
        return false;

    // nbr colonnes
    unsigned nbrC;
    if (!recupUnsignedNbrDepuisLigne(nbrC, ifs , "nbColonnes"))
        return false;

    // joueur
    getline(ifs, ligneCourante);
    if (estCorrompu("joueur", ligneCourante) || !recupUnePosition(posJoueur, ifs))
        return false;

    // drapeau
    getline(ifs, ligneCourante);
    if (estCorrompu("drapeau", ligneCourante) || !recupUnePosition(posDrapeau, ifs))
        return false;

    // nbrClePorte
    unsigned nbrClePorte;
    if (!recupUnsignedNbrDepuisLigne(nbrClePorte, ifs , "nbClePorte"))
        return false;
    vector<position> VecCle (nbrClePorte);
    vector<position> VecPorte (nbrClePorte);

    // cle
    for (unsigned i (0); i < nbrClePorte; ++i)
    {
        getline(ifs, ligneCourante);
        if (estCorrompu("cle", ligneCourante) || !recupUnePosition(VecCle[i], ifs))
            return false;
    }

    cout << "DEBUG1" << endl;
    // porte
    for (unsigned i (0); i < nbrClePorte; ++i)
    {
        getline(ifs, ligneCourante);
        if (estCorrompu("porte", ligneCourante) || !recupUnePosition(VecPorte[i], ifs))
            return false;
    }

    cout << "DEBUG2" << endl;
    // grille chargement
    getline(ifs, ligneCourante);
    if (estCorrompu("grille", ligneCourante))
        return false;
    initMatVide(mat,nbrL,nbrC);
    if (!rempliMat(nbrL, nbrC, ifs, mat,  params))
        return false;


    cout << "DEBUG" << endl;

    // placement du joueur
    //vérification de la position
    placerUnElementDansMat(mat, posJoueur, params.symboleJoueur);
    placerUnElementDansMat(mat, posDrapeau, params.symboleDrapeau);

    // placement cle et porte
    //vérification de la position
    for (unsigned i (0); i < nbrClePorte; ++i)
    {
        placerUnElementDansMat(mat, VecCle[i], params.symboleCle);
        placerUnElementDansMat(mat, VecPorte[i], params.symbolePorte);
    }

    ifs.close();

    return true;
}

/**
 * @brief permet de regarder tout les voisins d'une position dans la grille du labyrinthe en évitant tout débordement et de voir si il y a au moins 1 qui est vide
 * @param mat la grille du jeu pour trouver les voisins
 * @param pos la position d'ou l'on part pour regarder les voisins
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 * @return vrai si on trouve au moins 1 Voisin sinon faux
 */
bool a2VoisinOuPlus(const matrice2D & mat,const position & pos, const parametres & params)
{
    unsigned nbrVoisin (0);
    if (pos.abscisse+1 < mat[0].size() && mat[pos.ordonnee][pos.abscisse+1] == params.symboleVide) // case à droite
        ++nbrVoisin;
    if (int(pos.abscisse)-1 > 0 && mat[pos.ordonnee][pos.abscisse-1] == params.symboleVide) // case à gauche
        ++nbrVoisin;
    if (pos.ordonnee+1 < mat.size() && mat[pos.ordonnee+1][pos.abscisse] == params.symboleVide ) // case en bas
        ++nbrVoisin;
    if (int(pos.ordonnee)-1 > 0 && mat[pos.ordonnee-1][pos.abscisse] == params.symboleVide) // case en haut
        ++nbrVoisin;
    if (nbrVoisin >= 2)
        return true;
    return false;
}


unsigned compterLeNbrDeVideDansLabyrinthe(const matrice2D & mat, const parametres & params)
{
    unsigned compteurVide = 0;
    for (const vector<char> & cel: mat)
        for (const char & car : cel)
        {
            if (car == params.symboleVide)
            {
                compteurVide += 1; // on est censé avoir accés à toute les zones de vide d'après la génération aléatoire et pour les niveau
                //il faut éviter que du vide soit inacessible au pire on aura des portes inacessible
            }
        }
    return compteurVide;
}

position choisirUnePositionAleatoireDansLeLabyrinthe(const matrice2D & mat)
{
    return position {unsigned(size_t(rand())%(mat[0].size()-1)),unsigned(size_t(rand())%(mat.size()-1))};
}

unsigned calculerDistanceEntre2Position(const position & p1, const position & p2)
{
    return sqrt(pow(p1.ordonnee-p2.ordonnee,2)+pow(p1.abscisse-p2.abscisse,2) );
}


/**
 * @brief permet d'ajouter un nombre de couple cle porte avec chaque cle qui peut ourvir une fois n'importe qu'elle porte on gère la vérification du bon fonctionement du labyrinthe,
 *  en vérifiant à chaque fois que aucune porte ne bloque le chemin sans avoir une clé pour l'ouvrir avant
 * @param mat la grille du jeu / labyrinthe
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 * @param posJoueur la position du joueur sur la grille
 */
void ajouterDesPorteEtCleDansLeLabyrinthe(matrice2D & mat,const parametres & params,const position & posJoueur)
{
    // vérifier qu'il y a du vide dans le labyrinthe
    unsigned compteurVide = compterLeNbrDeVideDansLabyrinthe(mat,params);

    if (compteurVide == 0)
        return; // on a pas la place pour mettre des portes potentiels

    // choisir le nombre de porte max en fonction de la taille de la matrice
    unsigned nbrPorte = (int(sqrt(compteurVide)/5+1)); // permet d'avoir un chiffre en fonction de la taille de la matrice
    if (nbrPorte > kNbrPorteMax) nbrPorte = kNbrPorteMax;// recadré pour avoir max 4 porte à générer car sinon c abuseee

    //cout << "debug: " << nbrPorteMax << endl;
    //afficheMatrice2D(mat,params,1000,posJoueur);
    cout << "peut prendre qlq temps à générer les " << nbrPorte << " porte" << endl;
    if (nbrPorte == 0)
        return;
    unsigned nbrPorteDejaAjoute (0);
    // ajouter les portes


    matrice2D matFinal = mat;

    for (; nbrPorteDejaAjoute < nbrPorte;) // nbrPorte
    {
        matrice2D matModif = mat;
        position posCle = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        position posPor = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        if ( matFinal[posCle.ordonnee][posCle.abscisse] == params.symboleVide && matFinal[posPor.ordonnee][posPor.abscisse] == params.symboleVide
                && a2VoisinOuPlus(matFinal, posPor, params)
             ) // &&  chercheSiIlExisteUnCheminEntrePointAetB(params,matModif,posCle, posPor)
        {
            matFinal[posPor.ordonnee][posPor.abscisse] = params.symbolePorte;
            matModif[posPor.ordonnee][posPor.abscisse] = params.symbolePorte;
            if ( chercheSiIlExisteUnCheminEntrePointAetB(params,matModif,posJoueur, posCle))
            {
                matFinal[posCle.ordonnee][posCle.abscisse] = params.symboleCle;
                nbrPorteDejaAjoute += 1;
            }
            else
            {
                matFinal[posPor.ordonnee][posPor.abscisse] = params.symboleVide;
            }
        }
    }
    mat = matFinal;
}


/**
 * @brief permet d'ajouter un nombre de téléporteur liée en fonction de la taille de la matrice et du nbr de vide et d'une distance entre les 2 minimum elle meme en fonction de la tailel de la matrice
 *  en vérifiant à chaque fois que aucune porte ne bloque le chemin sans avoir une clé pour l'ouvrir avant
 * @param mat la grille du jeu / labyrinthe
 * @param params pour récuprérer la config yaml et le symboleVide choisit par l'utilisateur ou celui par defaut
 */
Teleporteurs ajouterDesTeleporteursDansLeLabyrinthe(matrice2D & mat,const parametres & params)
{
    Teleporteurs mapTp;

    unsigned compteurVide = compterLeNbrDeVideDansLabyrinthe(mat,params);
    if (compteurVide == 0)
        return mapTp;

    unsigned nbrTp = (int(sqrt(compteurVide)/5+1)); // permet d'avoir un chiffre en fonction de la taille de la matrice
    unsigned distanceMinEntreTp = sqrt(mat.size()+mat[0].size())/4;


    unsigned nbrTpAjoute = 0;
    for (;nbrTpAjoute < nbrTp;)
    {
        position posTp1 = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        position posTp2 = choisirUnePositionAleatoireDansLeLabyrinthe(mat);
        if (calculerDistanceEntre2Position(posTp1, posTp2) >= distanceMinEntreTp && mat[posTp1.ordonnee][posTp1.abscisse] == params.symboleVide && mat[posTp2.ordonnee][posTp2.abscisse] == params.symboleVide)
        {
            placerUnElementDansMat(mat,posTp1,params.symboleTeleporteur);
            placerUnElementDansMat(mat,posTp2,params.symboleTeleporteur);
            mapTp[posTp1] = posTp2;
            mapTp[posTp2] = posTp1;
            ++nbrTpAjoute;
        }
    }
    return mapTp;

}