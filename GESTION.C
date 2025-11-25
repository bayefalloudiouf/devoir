#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Livre {
    int id;
    char titre[50];
    int annee;
    struct Livre *suivant;
} Livre;

typedef struct Liste {
    Livre *premier;
    int nb_livres;
} Liste;

Liste* creerListe() {
    Liste *L = malloc(sizeof(Liste));
    L->premier = NULL;
    L->nb_livres = 0;
    return L;
}

Livre* nouveauLivre(int id, char titre[], int annee) {
    Livre *L = malloc(sizeof(Livre));
    L->id = id;
    strcpy(L->titre, titre);
    L->annee = annee;
    L->suivant = NULL;
    return L;
}

void insererTete(Liste *liste, int id, char titre[], int annee) {
    Livre *L = nouveauLivre(id, titre, annee);
    L->suivant = liste->premier;
    liste->premier = L;
    liste->nb_livres++;
}

void insererFin(Liste *liste, int id, char titre[], int annee) {
    Livre *L = nouveauLivre(id, titre, annee);

    if (liste->premier == NULL) {
        liste->premier = L;
    } else {
        Livre *p = liste->premier;
        while (p->suivant != NULL)
            p = p->suivant;
        p->suivant = L;
    }
    liste->nb_livres++;
}

Livre* rechercher(Liste *liste, int id) {
    Livre *p = liste->premier;
    while (p != NULL) {
        if (p->id == id) return p;
        p = p->suivant;
    }
    return NULL;
}

void supprimer(Liste *liste, int id) {
    Livre *p = liste->premier;
    Livre *prec = NULL;

    while (p != NULL && p->id != id) {
        prec = p;
        p = p->suivant;
    }

    if (p == NULL) return;

    if (prec == NULL)
        liste->premier = p->suivant;
    else
        prec->suivant = p->suivant;

    free(p);
    liste->nb_livres--;
}

void afficher(Liste *liste) {
    Livre *p = liste->premier;
    printf("\n--- Liste des livres ---\n");
    while (p != NULL) {
        printf("ID: %d | %s | %d\n", p->id, p->titre, p->annee);
        p = p->suivant;
    }
}

int main() {
    Liste *B = creerListe();

    insererTete(B, 1, "A", 2020);
    insererFin(B, 2, "B", 2019);

    afficher(B);

    supprimer(B, 1);

    afficher(B);

    return 0;
}
