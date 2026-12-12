#pragma once
#include "GrilleLettres.h"
class Niveau
{

    private:
        static const int MAX_MOTS = 5;
        static const int MAX_LEN = 15;

        int numero;
        char theme[30];

        GrilleLettres grille;

        char motsCibles[MAX_MOTS][MAX_LEN];
        bool motTrouve[MAX_MOTS];

        int nbMots;
        int motsRestants;

        void convertirMajuscules(char s[]) const;
        bool memeChaine(const char a[], const char b[]) const;
        void copierChaine(char dest[], const char src[]) const;
        int longueurChaine(const char s[]) const;

    public:
        Niveau();

        void initialiser(int num);
        bool proposerMot(const char proposition[]);
        bool estTermine() const;
        void afficher() const;
    };


