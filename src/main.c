#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_MOT 32
#define NB_LETTRES 9
#define NB_MANCHES 3

typedef struct NoeudDict {
    char mot[MAX_MOT];
    struct NoeudDict *suivant;
} NoeudDict;

typedef struct NoeudMot {
    char mot[MAX_MOT];
    int points;
    struct NoeudMot *suivant;
} NoeudMot;

typedef struct {
    NoeudMot *sommet;
    unsigned nb_mots;
} PileMots;

typedef struct NoeudTirage {
    char lettres[NB_LETTRES + 1];
    struct NoeudTirage *suivant;
} NoeudTirage;

typedef struct {
    NoeudTirage *tete;
    NoeudTirage *queue;
    unsigned nb_tirages;
} FileTirages;

typedef struct {
    char lettres_courantes[NB_LETTRES + 1];
    int score;
    int manche;
    int actif;
    NoeudDict *dictionnaire;
    PileMots *mots_trouves;
    FileTirages *file_tirages;
} Partie;

NoeudDict *ajouter_dict(NoeudDict *liste, const char *mot) {
    NoeudDict *nouveau = (NoeudDict *)malloc(sizeof(NoeudDict));
    if (!nouveau) {
        return liste;
    }
    strncpy(nouveau->mot, mot, MAX_MOT - 1);
    nouveau->mot[MAX_MOT - 1] = '\0';
    nouveau->suivant = liste;
    return nouveau;
}

int chercher_dict(NoeudDict *liste, const char *mot) {
    NoeudDict *courant = liste;
    while (courant != NULL) {
        if (strcmp(courant->mot, mot) == 0) {
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

void liberer_dict(NoeudDict *liste) {
    NoeudDict *courant = liste;
    NoeudDict *suivant;
    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
}

PileMots *creer_pile(void) {
    PileMots *p = (PileMots *)malloc(sizeof(PileMots));
    if (!p) {
        return NULL;
    }
    p->sommet = NULL;
    p->nb_mots = 0;
    return p;
}

int empiler_mot(PileMots *p, const char *mot, int points) {
    NoeudMot *e = (NoeudMot *)malloc(sizeof(NoeudMot));
    if (!e) {
        return -1;
    }
    strncpy(e->mot, mot, MAX_MOT - 1);
    e->mot[MAX_MOT - 1] = '\0';
    e->points = points;
    e->suivant = p->sommet;
    p->sommet = e;
    p->nb_mots++;
    return 0;
}

int mot_deja_trouve(PileMots *p, const char *mot) {
    NoeudMot *courant = p->sommet;
    while (courant != NULL) {
        if (strcmp(courant->mot, mot) == 0) {
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

void afficher_mots_trouves(PileMots *p) {
    NoeudMot *courant = p->sommet;
    if (courant == NULL) {
        printf("Aucun mot trouve pour le moment.\n");
        return;
    }
    printf("Mots trouves (%u) :\n", p->nb_mots);
    while (courant != NULL) {
        printf("  - %s (+%d pts)\n", courant->mot, courant->points);
        courant = courant->suivant;
    }
}

void liberer_pile(PileMots *p) {
    NoeudMot *courant = p->sommet;
    NoeudMot *suivant;
    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    free(p);
}

FileTirages *creer_file(void) {
    FileTirages *f = (FileTirages *)malloc(sizeof(FileTirages));
    if (!f) {
        return NULL;
    }
    f->tete = NULL;
    f->queue = NULL;
    f->nb_tirages = 0;
    return f;
}

int enfiler_tirage(FileTirages *f, const char *lettres) {
    NoeudTirage *e = (NoeudTirage *)malloc(sizeof(NoeudTirage));
    if (!e) {
        return -1;
    }
    strncpy(e->lettres, lettres, NB_LETTRES);
    e->lettres[NB_LETTRES] = '\0';
    e->suivant = NULL;
    if (f->queue != NULL) {
        f->queue->suivant = e;
    } else {
        f->tete = e;
    }
    f->queue = e;
    f->nb_tirages++;
    return 0;
}

int defiler_tirage(FileTirages *f, char *dest) {
    NoeudTirage *e;
    if (f->tete == NULL) {
        return 0;
    }
    e = f->tete;
    strcpy(dest, e->lettres);
    f->tete = e->suivant;
    f->nb_tirages--;
    if (f->nb_tirages == 0) {
        f->queue = NULL;
    }
    free(e);
    return 1;
}

void liberer_file(FileTirages *f) {
    NoeudTirage *courant = f->tete;
    NoeudTirage *suivant;
    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
    free(f);
}

void normaliser_mot(char *mot) {
    int i = 0;
    while (mot[i] != '\0') {
        mot[i] = (char)toupper((unsigned char)mot[i]);
        i++;
    }
}

void generer_tirage(char *dest) {
    const char voyelles[] = "AAAEEEIIIOOU";
    const char consonnes[] = "BBCCDDFFGGHHJLLMMNNPPRRSSSTTTV";
    int i, j;
    char tmp;
    for (i = 0; i < 4; i++) {
        dest[i] = voyelles[rand() % (int)strlen(voyelles)];
    }
    for (i = 4; i < NB_LETTRES; i++) {
        dest[i] = consonnes[rand() % (int)strlen(consonnes)];
    }
    dest[NB_LETTRES] = '\0';
    for (i = NB_LETTRES - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = dest[i];
        dest[i] = dest[j];
        dest[j] = tmp;
    }
}

void melanger_lettres(char *lettres) {
    int n = (int)strlen(lettres);
    int i, j;
    char tmp;
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = lettres[i];
        lettres[i] = lettres[j];
        lettres[j] = tmp;
    }
}

NoeudDict *charger_dictionnaire(const char *chemin) {
    FILE *f = fopen(chemin, "r");
    NoeudDict *dict = NULL;
    char ligne[MAX_MOT];
    const char *secours[] = {
        "MAISON", "TABLE", "LIVRE", "ARBRE", "SOLEIL", "LUNE", "MER", "TERRE",
        "VENT", "FEU", "EAU", "ROUGE", "BLEU", "VERT", "NOIR", "BLANC",
        "CHAT", "CHIEN", "OISEAU", "FLEUR", "JARDIN", "ROUTE", "VILLE",
        "NUIT", "JOUR", "TEMPS", "MONDE", "COEUR", "MAIN", "PIED", "TETE",
        "AMI", "AMIE", "ECOLE", "CLASSE", "CODE", "JEU", "MOT", "MOTS",
        "DUEL", "LETTRE", "SCORE", "POINT", "GAGNER", "JOUER", "PARLER",
        "LIRE", "ECRIRE", "COURIR", "SAUTER", "AIMER", "VIVRE", "RIVE",
        "PORT", "FORT", "SORT", "MORT", "BORD", "NORD", "SUD", "EST",
        "OUEST", "PAIN", "VIN", "SEL", "MIEL", "LAIT", "CAFE", "THE"
    };
    int i, n;
    if (f != NULL) {
        while (fgets(ligne, sizeof(ligne), f) != NULL) {
            ligne[strcspn(ligne, "\r\n")] = '\0';
            if (strlen(ligne) >= 2) {
                normaliser_mot(ligne);
                dict = ajouter_dict(dict, ligne);
            }
        }
        fclose(f);
        if (dict != NULL) {
            return dict;
        }
    }
    n = (int)(sizeof(secours) / sizeof(secours[0]));
    for (i = 0; i < n; i++) {
        dict = ajouter_dict(dict, secours[i]);
    }
    return dict;
}

int verifier_composition(const char *mot, const char *lettres) {
    int compte[26] = {0};
    int i;
    for (i = 0; lettres[i] != '\0'; i++) {
        if (isalpha((unsigned char)lettres[i])) {
            compte[toupper((unsigned char)lettres[i]) - 'A']++;
        }
    }
    for (i = 0; mot[i] != '\0'; i++) {
        if (!isalpha((unsigned char)mot[i])) {
            return 0;
        }
        int idx = toupper((unsigned char)mot[i]) - 'A';
        if (compte[idx] <= 0) {
            return 0;
        }
        compte[idx]--;
    }
    return 1;
}

int calculer_points(const char *mot) {
    int len = (int)strlen(mot);
    if (len < 3) {
        return 1;
    }
    if (len <= 4) {
        return len * 2;
    }
    if (len <= 6) {
        return len * 3;
    }
    return len * 5;
}

void afficher_lettres(const char *lettres) {
    int i;
    printf("\nLettres disponibles : ");
    for (i = 0; lettres[i] != '\0'; i++) {
        printf("[%c] ", lettres[i]);
    }
    printf("\n");
}

void initialiser_partie(Partie *partie, const char *chemin_dict) {
    int i;
    char tirage[NB_LETTRES + 1];
    partie->score = 0;
    partie->manche = 1;
    partie->actif = 1;
    partie->dictionnaire = charger_dictionnaire(chemin_dict);
    partie->mots_trouves = creer_pile();
    partie->file_tirages = creer_file();
    for (i = 0; i < NB_MANCHES; i++) {
        generer_tirage(tirage);
        enfiler_tirage(partie->file_tirages, tirage);
    }
    defiler_tirage(partie->file_tirages, partie->lettres_courantes);
}

void traiter_proposition(Partie *partie, const char *entree) {
    char mot[MAX_MOT];
    int pts;
    strncpy(mot, entree, MAX_MOT - 1);
    mot[MAX_MOT - 1] = '\0';
    normaliser_mot(mot);
    if (strlen(mot) < 2) {
        printf("Mot trop court (minimum 2 lettres).\n");
        return;
    }
    if (!verifier_composition(mot, partie->lettres_courantes)) {
        printf("Invalide : '%s' utilise des lettres non disponibles.\n", mot);
        return;
    }
    if (!chercher_dict(partie->dictionnaire, mot)) {
        printf("Invalide : '%s' est absent du dictionnaire.\n", mot);
        return;
    }
    if (mot_deja_trouve(partie->mots_trouves, mot)) {
        printf("Deja trouve : '%s' a deja ete valide.\n", mot);
        return;
    }
    pts = calculer_points(mot);
    empiler_mot(partie->mots_trouves, mot, pts);
    partie->score += pts;
    printf("Bravo ! '%s' accepte (+%d points). Score : %d\n", mot, pts, partie->score);
}

void lancer_partie(Partie *partie) {
    char saisie[MAX_MOT];
    printf("=====================================\n");
    printf("          DUEL DES MOTS              \n");
    printf("=====================================\n");
    printf("Commandes : !melanger | !liste | !suivant | !quitter\n");

    while (partie->actif) {
        printf("\n--- Manche %d / %d | Score : %d ---", partie->manche, NB_MANCHES, partie->score);
        afficher_lettres(partie->lettres_courantes);
        printf("Votre mot : ");
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            break;
        }
        saisie[strcspn(saisie, "\r\n")] = '\0';
        if (strcmp(saisie, "!quitter") == 0) {
            partie->actif = 0;
        } else if (strcmp(saisie, "!melanger") == 0) {
            melanger_lettres(partie->lettres_courantes);
        } else if (strcmp(saisie, "!liste") == 0) {
            afficher_mots_trouves(partie->mots_trouves);
        } else if (strcmp(saisie, "!suivant") == 0) {
            if (defiler_tirage(partie->file_tirages, partie->lettres_courantes)) {
                partie->manche++;
                printf("\nPassage a la manche %d !\n", partie->manche);
            } else {
                partie->actif = 0;
            }
        } else if (strlen(saisie) > 0) {
            traiter_proposition(partie, saisie);
        }
    }

    printf("\n=====================================\n");
    printf("          FIN DE LA PARTIE           \n");
    printf("=====================================\n");
    printf("Score final : %d points\n", partie->score);
    afficher_mots_trouves(partie->mots_trouves);
}

void nettoyer_partie(Partie *partie) {
    liberer_dict(partie->dictionnaire);
    liberer_pile(partie->mots_trouves);
    liberer_file(partie->file_tirages);
}

int main(void) {
    Partie partie;
    srand((unsigned int)time(NULL));
    initialiser_partie(&partie, "data/dictionnaire.txt");
    lancer_partie(&partie);
    nettoyer_partie(&partie);
    return 0;
}