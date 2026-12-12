#include "GrilleLettres.h"
#include <iostream>
#include <windows.h>

using namespace std;

GrilleLettres::GrilleLettres()
{
    reinitialiser();
}


int GrilleLettres::longueurChaine(const char texte[]) const
{
    int i = 0;

    while (texte[i] != '\0')
    {
        i++;
    }

    return i;
}


void GrilleLettres::convertirMajuscules(char texte[]) const
{
    int i = 0;

    while (texte[i] != '\0')
    {
        if (texte[i] >= 'a' && texte[i] <= 'z')
        {
            texte[i] = texte[i] - ('a' - 'A');
        }

        i++;
    }
}


void GrilleLettres::reinitialiser()
{
    for (int i = 0; i < TAILLE; i++)
    {
        for (int j = 0; j < TAILLE; j++)
        {
            grille[i][j] = '.';
            trouvee[i][j] = false;
        }
    }
}


bool GrilleLettres::placerMotHorizontal(
    const char mot[], int ligne, int colDebut)
{
    int longueur = longueurChaine(mot);

    if (ligne < 0 || ligne >= TAILLE ||
        colDebut < 0 ||
        colDebut + longueur > TAILLE ||
        longueur == 0)
    {
        return false;
    }

    char copie[TAILLE + 1];

    int i = 0;

    while (mot[i] != '\0')
    {
        copie[i] = mot[i];
        i++;
    }

    copie[i] = '\0';
    convertirMajuscules(copie);

   
    for (int j = 0; j < longueur; j++)
    {
        if (grille[ligne][colDebut + j] != '.' &&
            grille[ligne][colDebut + j] != copie[j])
        {
            return false;
        }
    }

    
    for (int j = 0; j < longueur; j++)
    {
        grille[ligne][colDebut + j] = copie[j];
    }

    return true;
}

bool GrilleLettres::placerMotVertical(
    const char mot[], int ligneDebut, int col)
{
    int longueur = longueurChaine(mot);

    if (col < 0 || col >= TAILLE ||
        ligneDebut < 0 ||
        ligneDebut + longueur > TAILLE ||
        longueur == 0)
    {
        return false;
    }

    char copie[TAILLE + 1];

    int i = 0;

    while (mot[i] != '\0')
    {
        copie[i] = mot[i];
        i++;
    }

    copie[i] = '\0';
    convertirMajuscules(copie);

   
    for (int j = 0; j < longueur; j++)
    {
        if (grille[ligneDebut + j][col] != '.' &&
            grille[ligneDebut + j][col] != copie[j])
        {
            return false;
        }
    }

   
    for (int j = 0; j < longueur; j++)
    {
        grille[ligneDebut + j][col] = copie[j];
    }

    return true;
}


bool GrilleLettres::placerMotDiagonal(
    const char mot[], int ligneDebut, int colDebut)
{
    int longueur = longueurChaine(mot);

    if (ligneDebut < 0 ||
        colDebut < 0 ||
        ligneDebut + longueur > TAILLE ||
        colDebut + longueur > TAILLE ||
        longueur == 0)
    {
        return false;
    }

    char copie[TAILLE + 1];

    int i = 0;

    while (mot[i] != '\0')
    {
        copie[i] = mot[i];
        i++;
    }

    copie[i] = '\0';
    convertirMajuscules(copie);

    
    for (int j = 0; j < longueur; j++)
    {
        if (grille[ligneDebut + j][colDebut + j] != '.' &&
            grille[ligneDebut + j][colDebut + j] != copie[j])
        {
            return false;
        }
    }

    
    for (int j = 0; j < longueur; j++)
    {
        grille[ligneDebut + j][colDebut + j] = copie[j];
    }

    return true;
}


void GrilleLettres::remplirCasesVides()
{
    for (int i = 0; i < TAILLE; i++)
    {
        for (int j = 0; j < TAILLE; j++)
        {
            if (grille[i][j] == '.')
            {
                grille[i][j] = 'A' + ((i * 3 + j * 5) % 26);
            }
        }
    }
}


bool GrilleLettres::verifierDirection(
    const char mot[],
    int ligne,
    int col,
    int dx,
    int dy) const
{
    int longueur = longueurChaine(mot);

    for (int i = 0; i < longueur; i++)
    {
        int nouvelleLigne = ligne + i * dx;
        int nouvelleCol = col + i * dy;

        if (nouvelleLigne < 0 ||
            nouvelleLigne >= TAILLE ||
            nouvelleCol < 0 ||
            nouvelleCol >= TAILLE)
        {
            return false;
        }

        if (grille[nouvelleLigne][nouvelleCol] != mot[i])
        {
            return false;
        }
    }

    return true;
}


bool GrilleLettres::verifierEtMarquerMot(
    const char proposition[])
{
    int longueur = longueurChaine(proposition);

    if (longueur == 0 || longueur > TAILLE)
    {
        return false;
    }

    char mot[TAILLE + 1];

    int i = 0;

    while (proposition[i] != '\0')
    {
        mot[i] = proposition[i];
        i++;
    }

    mot[i] = '\0';

    convertirMajuscules(mot);

    
    int dx[8] = { -1, -1, -1, 0, 0, 1, 1, 1 };
    int dy[8] = { -1, 0, 1, -1, 1, -1, 0, 1 };

    for (int ligne = 0; ligne < TAILLE; ligne++)
    {
        for (int col = 0; col < TAILLE; col++)
        {
            for (int d = 0; d < 8; d++)
            {
                if (verifierDirection(
                    mot, ligne, col, dx[d], dy[d]))
                {
                    bool dejaTrouve = true;

                    
                    for (int k = 0; k < longueur; k++)
                    {
                        if (!trouvee[ligne + k * dx[d]]
                            [col + k * dy[d]])
                        {
                            dejaTrouve = false;
                            break;
                        }
                    }

                    if (!dejaTrouve)
                    {
                       
                        for (int k = 0; k < longueur; k++)
                        {
                            trouvee[ligne + k * dx[d]]
                                [col + k * dy[d]] = true;
                        }

                        return true;
                    }
                }
            }
        }
    }

    return false;
}
void GrilleLettres::afficher() const
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 7);

    cout << "\n";
    cout << "   ";

    for (int j = 0; j < TAILLE; j++)
    {
        cout<<" " << j << " ";
    }

    cout << "\n";

    for (int i = 0; i < TAILLE; i++)
    {
        cout << i << "  ";

        for (int j = 0; j < TAILLE; j++)
        {
            if (trouvee[i][j])
            {
               
                SetConsoleTextAttribute(
                    hConsole,
                    FOREGROUND_GREEN | FOREGROUND_INTENSITY
                );

                cout << "[" << grille[i][j] << "]";

                
                SetConsoleTextAttribute(hConsole, 7);
            }
            else
            {
                
                SetConsoleTextAttribute(hConsole, 7);

                cout << " " << grille[i][j] << " ";
            }
        }

        cout << "\n";
    }

    SetConsoleTextAttribute(hConsole, 7);
}

