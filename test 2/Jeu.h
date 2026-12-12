#pragma once
#include "Niveau.h"
class Jeu
{

    private:
        static const int MAX_LEN_MOT = 32;

        Niveau niveauActuel;
        int numNiveau;
        int nbNiveauxMax;
        int score;

        void jouerNiveau();

    public:
        Jeu();
        void demarrer();
    };


