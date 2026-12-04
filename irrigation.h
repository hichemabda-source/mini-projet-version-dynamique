#ifndef IRRIGATION_H_INCLUDED
#define IRRIGATION_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROUGE   "\033[1;31m"
#define VERT    "\033[1;32m"
#define JAUNE   "\033[1;33m"
#define BLEU    "\033[1;36m"
#define RESET   "\033[0m"

typedef struct Capteur
{
    int id_capt;
    float longitude;
    float latitude;
    int id_parcelle;
    int etat;
    struct Capteur *suivant;
} Capteur;

typedef struct Parcelle
{
    int id_parcelle;
    char nom_parcelle[20];
    float seuil_irrigation_min;
    Capteur *listeCapteurs;
    struct Parcelle *suivant;
} Parcelle;

Parcelle* rechercherParcelleParID(Parcelle *tete, int id);
void ajouterParcelle(Parcelle **tete);
void modifierParcelle(Parcelle *tete);
void supprimerParcelle(Parcelle **teteP, Capteur **teteC);
void afficherParcelles(Parcelle *teteP, Capteur *teteC);

Capteur* rechercherCapteurPtrParID(Capteur *tete, int id);
void ajouterCapteur(Capteur **teteC, Parcelle *teteP);
void modifierCapteur(Capteur *teteC, Parcelle *teteP);
void supprimerCapteur(Capteur **teteC);
void afficherCapteurs(Capteur *teteC);

#endif
