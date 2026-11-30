
#include <stdio.h>
#include "etudiant.h"

#define MAX_ETUDIANTS 100

int main()
{
    Etudiant etudiants[MAX_ETUDIANTS];
    int nombre = 0;

    FILE *fichier = fopen("etudiants.csv", "r");

    if (fichier == NULL)
    {
        printf("Erreur : impossible d'ouvrir etudiants.csv\n");
        return 1;
    }

    char ligne[256];

    // Ignorer la premiere ligne (en-tete CSV)
    fgets(ligne, sizeof(ligne), fichier);

    // Lire les informations des etudiants
    while (nombre < MAX_ETUDIANTS &&
           fgets(ligne, sizeof(ligne), fichier) != NULL)
    {
        int resultat = sscanf(
            ligne,
            "%d,%31[^,],%lf,%lf,%lf,%lf",
            &etudiants[nombre].id,
            etudiants[nombre].nom,
            &etudiants[nombre].notes[0],
            &etudiants[nombre].notes[1],
            &etudiants[nombre].notes[2],
            &etudiants[nombre].notes[3]
        );

        if (resultat == 6)
        {
            nombre++;
        }
        else
        {
            printf("Ligne CSV invalide : %s", ligne);
        }
    }

    fclose(fichier);

    if (nombre == 0)
    {
        printf("Aucun etudiant trouve.\n");
        return 1;
    }

    printf("\n*** SYSTEME DE GESTION ACADEMIQUE ***\n");
    printf("Nombre d'etudiants : %d\n", nombre);

    for (int i = 0; i < nombre; i++)
    {
        afficher_etudiant(&etudiants[i]);
    }

    return 0;
}
