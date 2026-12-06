#include <stdio.h>
#include "mem.h"
#include "saisie.h"

#define TAILLE_PAGE 4 /*taille d'une page (et d'un cadre) en octets, comme dans l'exemple du cours (diapo 36)*/
#define NB_PAGES 8 /*nombre de pages dans l'espace logique (adresses logiques 0 a 31)*/
#define MAX_CADRES 8 /*nombre maximum de cadres pour la simulation*/
#define TAILLE_TLB 3 /*nombre d'entrees dans la TLB*/
#define T_MEM 10 /*temps d'un acces memoire en ns (comme dans le cours, diapo 56)*/
#define NB_REFS_COURS 20 /*nombre de references dans la suite du cours*/
#define NB_REFS_BELADY 12 /*nombre de references dans la suite de Belady*/
#define NB_ACCES_TLB 20 /*nombre d'acces dans la demo de la TLB*/

typedef enum { FIFO, LRU, OPTIMAL } AlgoMem; /*les algorithmes de remplacement de page*/

static const int refs_cours[NB_REFS_COURS] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1}; /*suite de references du cours (20 references)*/
static const int refs_belady[NB_REFS_BELADY] = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5}; /*suite qui montre l'anomalie de Belady (12 references)*/
static const int table_pages[NB_PAGES] = {5, 6, 1, 2, -1, -1, -1, -1}; /*table des pages : pages 0 a 3 comme la diapo 36, les autres absentes (-1 = bit de validite a 0, diapo 60)*/

static void traduire_adresse(void) { /*fonction pour traduire une adresse logique en adresse physique comme la MMU (diapos 31-32)*/
    int adresse;
    printf("\nTable des pages :\n");
    for (int i = 0; i < NB_PAGES; i++) {
        if (table_pages[i] == -1) { /*on verifie si la page est absente de la memoire*/
            printf("  page %d -> absente\n", i);
        } else {
            printf("  page %d -> cadre %d\n", i, table_pages[i]); /*sinon on affiche le cadre qui contient la page*/
        }
    }
    if (!lire_entier("Adresse logique : ", 0, NB_PAGES * TAILLE_PAGE - 1, &adresse)) { /*on lit l'adresse, on arrete si Ctrl+D*/
        return;
    }
    int p = adresse / TAILLE_PAGE; /*on calcule le numero de page p*/
    int d = adresse % TAILLE_PAGE; /*on calcule le deplacement d dans la page*/
    printf("1. Decoupage : p = %d / %d = %d, d = %d %% %d = %d\n", adresse, TAILLE_PAGE, p, adresse, TAILLE_PAGE, d);
    if (table_pages[p] == -1) { /*si le bit de validite est a 0 c'est un defaut de page*/
        printf("2. Table des pages : page %d absente (bit de validite = 0) -> DEFAUT DE PAGE\n", p);
        return;
    }
    int f = table_pages[p]; /*on recupere le cadre f de la page dans la table*/
    printf("2. Table des pages : page %d -> cadre %d\n", p, f);
    printf("3. Adresse physique = f x taille + d = %d x %d + %d = %d\n", f, TAILLE_PAGE, d, f * TAILLE_PAGE + d); /*on calcule et on affiche l'adresse physique*/
}

static int chercher(const int cadres[], int nb, int page) { /*fonction pour trouver le cadre qui contient une page dans la table des cadres (diapo 48), page = -1 pour un cadre libre*/
    for (int i = 0; i < nb; i++) {
        if (cadres[i] == page) { /*on compare la page du cadre avec la page cherchee*/
            return i; /*si on trouve la page on retourne l'indice du cadre*/
        }
    }
    return -1; /*si on ne trouve pas la page on retourne -1*/
}

static int victime_fifo(const int arrivee[], int nb) { /*fonction pour choisir la victime FIFO (la page arrivee en premier)*/
    int victime = 0;
    for (int i = 1; i < nb; i++) {
        if (arrivee[i] < arrivee[victime]) { /*on garde le cadre charge le plus tot*/
            victime = i;
        }
    }
    return victime; /*on retourne l'indice du cadre a remplacer*/
}

static int victime_lru(const int dernier_usage[], int nb) { /*fonction pour choisir la victime LRU (la page utilisee il y a le plus longtemps)*/
    int victime = 0;
    for (int i = 1; i < nb; i++) {
        if (dernier_usage[i] < dernier_usage[victime]) { /*on garde le cadre utilise le moins recemment*/
            victime = i;
        }
    }
    return victime; /*on retourne l'indice du cadre a remplacer*/
}

static int victime_optimal(const int cadres[], int nb, const int refs[], int n, int i) { /*fonction pour choisir la victime optimale (la page reutilisee le plus tard)*/
    int victime = 0;
    int plus_loin = -1;
    for (int c = 0; c < nb; c++) {
        int prochaine = n; /*si la page n'est jamais reutilisee on met n*/
        for (int j = i + 1; j < n; j++) {
            if (refs[j] == cadres[c]) { /*on cherche la prochaine utilisation de la page apres l'etape i*/
                prochaine = j;
                break;
            }
        }
        if (prochaine > plus_loin) { /*on garde la page reutilisee le plus tard (le premier cadre en cas d'egalite)*/
            plus_loin = prochaine;
            victime = c;
        }
    }
    return victime; /*on retourne l'indice du cadre a remplacer*/
}

static void afficher_cadres(const int cadres[], int nb) { /*fonction pour afficher le contenu des cadres*/
    printf("[");
    for (int i = 0; i < nb; i++) {
        if (cadres[i] == -1) { /*on affiche un tiret si le cadre est libre*/
            printf("  -");
        } else {
            printf("%3d", cadres[i]); /*sinon on affiche la page du cadre*/
        }
    }
    printf(" ]");
}

static void simuler(AlgoMem algo, const int refs[], int n, int nb) { /*fonction pour simuler le remplacement de pages (choix du cadre lors d'un defaut de page, diapo 61)*/
    int cadres[MAX_CADRES];
    int arrivee[MAX_CADRES];
    int dernier_usage[MAX_CADRES];
    int defauts = 0;
    for (int c = 0; c < MAX_CADRES; c++) { /*on initialise tous les cadres a vide*/
        cadres[c] = -1;
        arrivee[c] = -1;
        dernier_usage[c] = -1;
    }
    printf("\n");
    for (int i = 0; i < n; i++) {
        int page = refs[i];
        int defaut = 0; /*1 si cette etape provoque un defaut de page*/
        int remplacee = -1; /*page evincee a cette etape, -1 si aucune*/
        int cadre = chercher(cadres, nb, page); /*on regarde si la page est deja en memoire*/
        if (cadre != -1) { /*si la page est presente c'est un succes*/
            dernier_usage[cadre] = i; /*on met a jour la date de derniere utilisation*/
        } else {
            defaut = 1; /*sinon c'est un defaut de page*/
            defauts++; /*on le compte*/
            cadre = chercher(cadres, nb, -1); /*on cherche d'abord un cadre libre*/
            if (cadre == -1) { /*s'il n'y a pas de cadre libre on choisit une victime selon l'algo*/
                if (algo == FIFO) {
                    cadre = victime_fifo(arrivee, nb);
                } else if (algo == LRU) {
                    cadre = victime_lru(dernier_usage, nb);
                } else {
                    cadre = victime_optimal(cadres, nb, refs, n, i);
                }
                remplacee = cadres[cadre]; /*on retient la page qui va etre remplacee*/
            }
            cadres[cadre] = page; /*on charge la page dans le cadre*/
            arrivee[cadre] = i; /*on note la date d'arrivee de la page*/
            dernier_usage[cadre] = i; /*on note la date de derniere utilisation*/
        }
        printf("Etape %2d | page %d | ", i + 1, page); /*on affiche l'etape une seule fois a la fin du tour*/
        afficher_cadres(cadres, nb);
        if (defaut == 0) {
            printf(" | succes\n");
        } else if (remplacee == -1) {
            printf(" | DEFAUT\n");
        } else {
            printf(" | DEFAUT (remplace %d)\n", remplacee); /*on affiche la page qui a ete remplacee*/
        }
    }
    printf("Total : %d defauts de page sur %d references\n", defauts, n);
}

static void lancer_remplacement(AlgoMem algo) { /*fonction pour choisir la suite et le nombre de cadres puis lancer la simulation*/
    int suite;
    int nb;
    printf("\n1. Suite du cours : 7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1\n");
    printf("2. Suite de Belady : 1 2 3 4 1 2 5 1 2 3 4 5\n");
    if (!lire_entier("Suite : ", 1, 2, &suite)) { /*on lit le choix de la suite, on arrete si Ctrl+D*/
        return;
    }
    if (!lire_entier("Nombre de cadres : ", 1, MAX_CADRES, &nb)) { /*on lit le nombre de cadres, on arrete si Ctrl+D*/
        return;
    }
    if (suite == 1) {
        simuler(algo, refs_cours, NB_REFS_COURS, nb); /*on simule avec la suite du cours*/
    } else {
        simuler(algo, refs_belady, NB_REFS_BELADY, nb); /*on simule avec la suite de Belady*/
    }
}

static void demo_tlb(void) { /*fonction pour simuler une TLB et calculer l'EAT comme dans le cours (diapos 53-56)*/
    int acces[NB_ACCES_TLB] = {0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1}; /*suite fixe de pages accedees*/
    int n = NB_ACCES_TLB;
    int tlb[TAILLE_TLB];
    int prochaine = 0; /*indice de la prochaine entree a remplacer (tourniquet)*/
    int succes = 0;
    for (int i = 0; i < TAILLE_TLB; i++) { /*on initialise la TLB a vide*/
        tlb[i] = -1;
    }
    printf("\n");
    for (int i = 0; i < n; i++) {
        if (chercher(tlb, TAILLE_TLB, acces[i]) != -1) { /*on regarde si la page est dans la TLB*/
            succes++; /*si oui c'est un succes, on le compte*/
            printf("Acces %2d | page %d | succes | TLB ", i + 1, acces[i]);
        } else {
            tlb[prochaine] = acces[i]; /*sinon on met la page dans la TLB a la place de la prochaine entree*/
            prochaine = (prochaine + 1) % TAILLE_TLB; /*on passe a l'entree suivante en tourniquet*/
            printf("Acces %2d | page %d | echec  | TLB ", i + 1, acces[i]);
        }
        afficher_cadres(tlb, TAILLE_TLB); /*on affiche le contenu de la TLB*/
        printf("\n");
    }
    double h = (double)succes / n; /*on calcule le taux de succes*/
    printf("Taux de succes h = %d / %d = %.2f\n", succes, n, h);
    printf("Temps en cas de succes = 1 acces memoire = %d ns\n", T_MEM); /*la recherche dans la TLB est gratuite (diapo 56)*/
    printf("Temps en cas d'echec = 2 acces memoire = %d ns\n", 2 * T_MEM); /*un acces a la table des pages puis un acces a la donnee*/
    double eat = h * T_MEM + (1 - h) * (2 * T_MEM); /*on calcule le temps d'acces effectif*/
    printf("EAT = %.2f x %d + %.2f x %d = %.2f ns\n", h, T_MEM, 1 - h, 2 * T_MEM, eat);
}

void menu_memoire(void) { /*fonction qui affiche le menu de la partie memoire*/
    int choix = -1;
    while (choix != 0) { /*on boucle tant que l'utilisateur ne choisit pas 0*/
        printf("\n=== Gestionnaire memoire ===\n");
        printf("1. Traduction d'adresse (pagination)\n");
        printf("2. Remplacement FIFO\n");
        printf("3. Remplacement LRU\n");
        printf("4. Remplacement Optimal\n");
        printf("5. TLB et temps d'acces effectif (EAT)\n");
        printf("0. Retour au menu principal\n");
        if (!lire_entier("Choix : ", 0, 5, &choix)) { /*on lit le choix, on revient au menu principal si Ctrl+D*/
            return;
        }
        switch (choix) {
            case 1:
                traduire_adresse();
                break;
            case 2:
                lancer_remplacement(FIFO);
                break;
            case 3:
                lancer_remplacement(LRU);
                break;
            case 4:
                lancer_remplacement(OPTIMAL);
                break;
            case 5:
                demo_tlb();
                break;
        }
    }
}
