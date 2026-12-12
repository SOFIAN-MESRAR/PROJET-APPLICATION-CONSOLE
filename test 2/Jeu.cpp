#include "Jeu.h"
#include <iostream>
#include <windows.h>
using namespace std;


Jeu::Jeu()
{
    numNiveau = 1;
    nbNiveauxMax = 3;
    score = 0;
}

void Jeu::jouerNiveau()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    niveauActuel.initialiser(numNiveau);

    char proposition[MAX_LEN_MOT];

    while (!niveauActuel.estTermine())
    {
        niveauActuel.afficher();

       
        SetConsoleTextAttribute(hConsole,
            FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        cout << "\nScore : " << score << " points" << endl;

        SetConsoleTextAttribute(hConsole, 7);

        cout << "Proposez un mot : ";

        cin.width(MAX_LEN_MOT);
        cin >> proposition;

        if (niveauActuel.proposerMot(proposition))
        {
            
            SetConsoleTextAttribute(hConsole,
                FOREGROUND_GREEN | FOREGROUND_INTENSITY);

            score += 10;
            cout << "Bravo ! +10 points." << endl;
        }
        else
        {
            
            SetConsoleTextAttribute(hConsole,
                FOREGROUND_RED | FOREGROUND_INTENSITY);

            cout << "Mot incorrect ou deja trouve !" << endl;
        }

        SetConsoleTextAttribute(hConsole, 7);
    }

    niveauActuel.afficher();

    SetConsoleTextAttribute(hConsole,
        FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    cout << "\nFelicitations ! Niveau "
        << numNiveau << " termine." << endl;

    SetConsoleTextAttribute(hConsole, 7);
}

void Jeu::demarrer()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    
    SetConsoleTextAttribute(hConsole,
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    cout << "================================" << endl;
    cout << "          KALIMA CRASH" << endl;
    cout << "        WORD SEARCH GAME" << endl;
    cout << "================================" << endl;

    
    SetConsoleTextAttribute(hConsole, 7);

    while (numNiveau <= nbNiveauxMax)
    {
        jouerNiveau();
        numNiveau++;
    }

 
    SetConsoleTextAttribute(hConsole,
        FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    cout << "\n================================" << endl;
    cout << "          JEU TERMINE" << endl;
    cout << "================================" << endl;
    cout << "Score final : " << score << " points" << endl;

    SetConsoleTextAttribute(hConsole, 7);
}