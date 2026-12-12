#pragma once
class GrilleLettres
{
    private:
        static const int TAILLE = 8;

        char grille[TAILLE][TAILLE];
        bool trouvee[TAILLE][TAILLE];

        void convertirMajuscules(char texte[]) const;
        int longueurChaine(const char texte[]) const;

        bool verifierDirection(
            const char mot[],
            int ligne,
            int col,
            int dx,
            int dy
        ) const;

    public:
        GrilleLettres();

        void reinitialiser();

        bool placerMotHorizontal(
            const char mot[],
            int ligne,
            int colDebut
        );

        bool placerMotVertical(
            const char mot[],
            int ligneDebut,
            int col
        );

        bool placerMotDiagonal(
            const char mot[],
            int ligneDebut,
            int colDebut
        );

        void remplirCasesVides();

        bool verifierEtMarquerMot(const char proposition[]);

        void afficher() const;
    };


