#include "irrigation.h"

Parcelle* rechercherParcelleParID(Parcelle *tete, int id)
{
    while (tete != NULL)
    {
        if (tete->id_parcelle == id)
            return tete;
        tete = tete->suivant;
    }
    return NULL;
}

Capteur* rechercherCapteurPtrParID(Capteur *tete, int id)
{
    while (tete != NULL)
    {
        if (tete->id_capt == id)
            return tete;
        tete = tete->suivant;
    }
    return NULL;
}

void ajouterParcelle(Parcelle **tete)
{
    int id;
    printf("Donner ID parcelle : ");
    scanf("%d", &id);

    if (rechercherParcelleParID(*tete, id) != NULL)
    {
        printf(ROUGE "La parcelle existe deja.\n" RESET);
        return;
    }

    Parcelle *nouv = (Parcelle*)malloc(sizeof(Parcelle));
    if (!nouv)
    {
        printf(ROUGE "Erreur d'allocation memoire.\n" RESET);
        return;
    }

    nouv->id_parcelle = id;
    printf("Donner nom parcelle (sans espaces) : ");
    scanf("%19s", nouv->nom_parcelle);
    printf("Donner seuil d'irrigation min (0 - 100) : ");
    scanf("%f", &nouv->seuil_irrigation_min);
    nouv->listeCapteurs = NULL;

    nouv->suivant = *tete;
    *tete = nouv;

    printf(VERT "Parcelle ajoutee avec succes.\n" RESET);
}

void modifierParcelle(Parcelle *tete)
{
    int id;
    printf("Donner l'identifiant de la parcelle a modifier : ");
    scanf("%d", &id);

    Parcelle *p = rechercherParcelleParID(tete, id);
    if (p == NULL)
    {
        printf(ROUGE "Identifiant introuvable.\n" RESET);
        return;
    }

    printf("Donner nouveau nom : ");
    scanf("%19s", p->nom_parcelle);
    printf("Donner nouveau seuil d'irrigation min : ");
    scanf("%f", &p->seuil_irrigation_min);

    printf(VERT "Parcelle modifiee avec succes.\n" RESET);
}

void supprimerParcelle(Parcelle **teteP, Capteur **teteC)
{
    int id;
    printf("Donner l'identifiant de la parcelle a supprimer : ");
    scanf("%d", &id);

    if (rechercherParcelleParID(*teteP, id) == NULL)
    {
        printf(ROUGE "Parcelle introuvable.\n" RESET);
        return;
    }

    Parcelle *precedent = NULL;
    Parcelle *courant = *teteP;

    while (courant != NULL)
    {
        if (courant->id_parcelle == id)
        {
            if (precedent == NULL)
                *teteP = courant->suivant;
            else
                precedent->suivant = courant->suivant;

            free(courant);
            break;
        }
        precedent = courant;
        courant = courant->suivant;
    }

    Capteur *c = *teteC, *precC = NULL;
    while (c != NULL)
    {
        if (c->id_parcelle == id)
        {
            Capteur *aSupprimer = c;
            if (precC == NULL)
                *teteC = c->suivant;
            else
                precC->suivant = c->suivant;
            c = c->suivant;
            free(aSupprimer);
        }
        else
        {
            precC = c;
            c = c->suivant;
        }
    }

    printf(VERT "Parcelle et ses capteurs associes supprimes avec succes.\n" RESET);
}

void afficherParcelles(Parcelle *teteP, Capteur *teteC)
{
    if (teteP == NULL)
    {
        printf(JAUNE "Aucune parcelle enregistree.\n" RESET);
        return;
    }

    Parcelle *p = teteP;
    int num = 1;
    while (p != NULL)
    {
        printf(BLEU "\n--- Parcelle #%d ---\n" RESET, num++);
        printf("ID : %d | Nom : %s | Seuil : %.2f %%\n", p->id_parcelle, p->nom_parcelle, p->seuil_irrigation_min);

        int nb = 0;
        Capteur *c = teteC;
        while (c != NULL)
        {
            if (c->id_parcelle == p->id_parcelle)
            {
                printf("   -> Capteur ID : %d | GPS : (%.4f, %.4f) | Etat : %s\n",
                       c->id_capt, c->latitude, c->longitude, c->etat ? "Actif" : "Inactif");
                nb++;
            }
            c = c->suivant;
        }
        if (nb == 0)
            printf("   (Aucun capteur associe)\n");

        p = p->suivant;
    }
}

void ajouterCapteur(Capteur **teteC, Parcelle *teteP)
{
    int id, idP;
    printf("Donner ID capteur : ");
    scanf("%d", &id);

    if (rechercherCapteurPtrParID(*teteC, id) != NULL)
    {
        printf(ROUGE "Ce capteur existe deja.\n" RESET);
        return;
    }

    printf("Donner ID de la parcelle associee : ");
    scanf("%d", &idP);
    if (rechercherParcelleParID(teteP, idP) == NULL)
    {
        printf(ROUGE "Parcelle introuvable. Creez la parcelle d'abord.\n" RESET);
        return;
    }

    Capteur *nouv = (Capteur*)malloc(sizeof(Capteur));
    if (!nouv)
    {
        printf(ROUGE "Erreur d'allocation memoire.\n" RESET);
        return;
    }

    nouv->id_capt = id;
    nouv->id_parcelle = idP;
    printf("Donner longitude du capteur : ");
    scanf("%f", &nouv->longitude);
    printf("Donner latitude du capteur : ");
    scanf("%f", &nouv->latitude);
    printf("Donner etat du capteur (1 = actif, 0 = inactif) : ");
    scanf("%d", &nouv->etat);

    nouv->suivant = *teteC;
    *teteC = nouv;

    printf(VERT "Capteur ajoute avec succes.\n" RESET);
}

void modifierCapteur(Capteur *teteC, Parcelle *teteP)
{
    int id;
    printf("Donner l'ID du capteur a modifier : ");
    scanf("%d", &id);

    Capteur *c = rechercherCapteurPtrParID(teteC, id);
    if (c == NULL)
    {
        printf(ROUGE "Aucun capteur trouve avec cet ID.\n" RESET);
        return;
    }

    int nouvIdP;
    printf("Donner le nouvel ID de parcelle : ");
    scanf("%d", &nouvIdP);
    if (rechercherParcelleParID(teteP, nouvIdP) == NULL)
    {
        printf(ROUGE "Parcelle cible introuvable.\n" RESET);
        return;
    }

    c->id_parcelle = nouvIdP;
    printf("Donner la nouvelle latitude : ");
    scanf("%f", &c->latitude);
    printf("Donner la nouvelle longitude : ");
    scanf("%f", &c->longitude);
    printf("Donner le nouvel etat (1 = actif, 0 = inactif) : ");
    scanf("%d", &c->etat);

    printf(VERT "Capteur modifie avec succes.\n" RESET);
}

void supprimerCapteur(Capteur **teteC)
{
    int id;
    printf("Donner ID du capteur a supprimer : ");
    scanf("%d", &id);

    if (rechercherCapteurPtrParID(*teteC, id) == NULL)
    {
        printf(ROUGE "Ce capteur n'existe pas.\n" RESET);
        return;
    }

    Capteur *precedent = NULL;
    Capteur *courant = *teteC;

    while (courant != NULL)
    {
        if (courant->id_capt == id)
        {
            if (precedent == NULL)
                *teteC = courant->suivant;
            else
                precedent->suivant = courant->suivant;

            free(courant);
            break;
        }
        precedent = courant;
        courant = courant->suivant;
    }

    printf(VERT "Capteur supprime avec succes.\n" RESET);
}

void afficherCapteurs(Capteur *teteC)
{
    if (teteC == NULL)
    {
        printf(JAUNE "Aucun capteur enregistre.\n" RESET);
        return;
    }

    int mode;
    printf("1. Afficher tous les capteurs\n");
    printf("2. Filtrer par ID de parcelle\n");
    printf("Votre choix : ");
    scanf("%d", &mode);

    int id_parc = -1;
    if (mode == 2)
    {
        printf("Donner l'ID de la parcelle : ");
        scanf("%d", &id_parc);
    }
    else if (mode != 1)
    {
        printf(ROUGE "Choix invalide.\n" RESET);
        return;
    }

    int trouve = 0;
    Capteur *c = teteC;
    while (c != NULL)
    {
        if (mode == 1 || c->id_parcelle == id_parc)
        {
            printf("ID Capteur : %d | Parcelle : %d | GPS : (%.4f, %.4f) | Etat : %s\n",
                   c->id_capt, c->id_parcelle, c->latitude, c->longitude, c->etat ? "Actif" : "Inactif");
            trouve = 1;
        }
        c = c->suivant;
    }

    if (!trouve)
        printf(JAUNE "Aucun capteur trouve.\n" RESET);
}
