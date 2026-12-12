#include "Niveau.h"
#include <iostream>
#include <windows.h>

using namespace std;

Niveau::Niveau()
{
    numero = 1;
    theme[0] = '\0';

    nbMots = 0;
    motsRestants = 0;

    for (int i = 0; i < MAX_MOTS; i++)
    {
        motsCibles[i][0] = '\0';
        motTrouve[i] = false;
    }
}


void Niveau::convertirMajuscules(char s[]) const
{
    int i = 0;

    while (s[i] != '\0')
    {
        if (s[i] >= 'a' && s[i] <= 'z')
        {
            s[i] = s[i] - ('a' - 'A');
        }

        i++;
    }
}


bool Niveau::memeChaine(const char a[], const char b[]) const
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
        {
            return false;
        }

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}


void Niveau::copierChaine(char dest[], const char src[]) const
{
    int i = 0;

    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}

int Niveau::longueurChaine(const char s[]) const
{
    int i = 0;

    while (s[i] != '\0')
    {
        i++;
    }

    return i;
}


void Niveau::initialiser(int num)
{
    if (num < 1 || num > 3)
    {
        cout << "Niveau invalide !" << endl;
        return;
    }

    numero = num;

    grille.reinitialiser();

    nbMots = 0;
    motsRestants = 0;

    for (int i = 0; i < MAX_MOTS; i++)
    {
        motsCibles[i][0] = '\0';
        motTrouve[i] = false;
    }

    
    if (num == 1)
    {
        copierChaine(theme, "Animaux");

        copierChaine(motsCibles[0], "CHAT");
        copierChaine(motsCibles[1], "LION");
        copierChaine(motsCibles[2], "OURS");

        nbMots = 3;

        grille.placerMotHorizontal("CHAT", 0, 0);
        grille.placerMotVertical("LION", 0, 5);
        grille.placerMotDiagonal("OURS", 3, 0);
    }

    
    else if (num == 2)
    {
        copierChaine(theme, "Fruits et legumes");

        copierChaine(motsCibles[0], "POMME");
        copierChaine(motsCibles[1], "POIRE");
        copierChaine(motsCibles[2], "MELON");
        copierChaine(motsCibles[3], "TOMATE");

        nbMots = 4;

        grille.placerMotHorizontal("POMME", 0, 0);
        grille.placerMotVertical("POIRE", 0, 6);
        grille.placerMotHorizontal("MELON", 7, 0);
        grille.placerMotDiagonal("TOMATE", 1, 0);
    }

    
    else if (num == 3)
    {
        copierChaine(theme, "Informatique");

        copierChaine(motsCibles[0], "CLAVIER");
        copierChaine(motsCibles[1], "SOURIS");
        copierChaine(motsCibles[2], "LOGICIEL");

        nbMots = 3;

        grille.placerMotHorizontal("CLAVIER", 7, 0);
        grille.placerMotVertical("SOURIS", 0, 7);
        grille.placerMotDiagonal("LOGICIEL", 0, 0);
    }

    motsRestants = nbMots;

    grille.remplirCasesVides();
}


bool Niveau::proposerMot(const char proposition[])
{
    if (motsRestants <= 0 || proposition[0] == '\0')
    {
        return false;
    }

    if (longueurChaine(proposition) >= MAX_LEN)
    {
        return false;
    }

    char cible[MAX_LEN];

    copierChaine(cible, proposition);
    convertirMajuscules(cible);

    for (int i = 0; i < nbMots; i++)
    {
        if (!motTrouve[i] &&
            memeChaine(motsCibles[i], cible))
        {
            if (grille.verifierEtMarquerMot(cible))
            {
                motTrouve[i] = true;
                motsRestants--;

                return true;
            }
        }
    }

    return false;
}

bool Niveau::estTermine() const
{
    return motsRestants == 0;
}


void Niveau::afficher() const
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "\n================================" << endl;
    cout << "         NIVEAU " << numero << endl;
    cout << "         Theme : " << theme << endl;
    cout << "================================" << endl;

    
    
    grille.afficher();

    cout << "\nMots restants : "
        << motsRestants << " / " << nbMots << endl;
}