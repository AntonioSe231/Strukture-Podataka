#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct _Artikl* ArtiklPos;
typedef struct _Artikl {
    char naziv[50];
    int kolicina;
    double cijena;
    ArtiklPos next;
} Artikl;

typedef struct _Racun* RacunPos;
typedef struct _Racun {
    char datum[20];
    Artikl headArtikl;
    RacunPos next;
} Racun;

int insertAfterArtikl(ArtiklPos P, ArtiklPos newP) {
    newP->next = P->next;
    P->next = newP;

    return 0;
}

int insertSortedArtikl(char* naziv, int kolicina, double cijena, ArtiklPos P) {
    ArtiklPos newArtikl = NULL;

    newArtikl = (ArtiklPos)malloc(sizeof(Artikl));
    if (newArtikl == NULL)
        return -1;

    strcpy(newArtikl->naziv, naziv);
    newArtikl->kolicina = kolicina;
    newArtikl->cijena = cijena;
    newArtikl->next = NULL;

    while (P->next != NULL && strcmp(P->next->naziv, naziv) < 0)
        P = P->next;

    insertAfterArtikl(P, newArtikl);

    return 0;
}

int insertAfterRacun(RacunPos P, RacunPos newP) {
    newP->next = P->next;
    P->next = newP;

    return 0;
}

int insertSortedRacun(RacunPos newRacun, RacunPos P) {
    while (P->next != NULL && strcmp(P->next->datum, newRacun->datum) < 0)
        P = P->next;

    insertAfterRacun(P, newRacun);

    return 0;
}

int readRacun(char* fn, RacunPos head) {
    FILE* fp = fopen(fn, "r");
    RacunPos newRacun = NULL;
    char naziv[50];
    int kolicina;
    double cijena;
    int len;

    if (fp == NULL)
        return -1;

    newRacun = (RacunPos)malloc(sizeof(Racun));
    if (newRacun == NULL) {
        fclose(fp);
        return -1;
    }

    newRacun->headArtikl.next = NULL;
    newRacun->next = NULL;

    if (fscanf(fp, "%s", newRacun->datum) != 1) {
        free(newRacun);
        fclose(fp);
        return -1;
    }

    while (fscanf(fp, "%s %d, %lf", naziv, &kolicina, &cijena) == 3) {
        len = strlen(naziv);
        if (naziv[len - 1] == ',')
            naziv[len - 1] = '\0';

        if (insertSortedArtikl(naziv, kolicina, cijena, &newRacun->headArtikl) == -1) {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    insertSortedRacun(newRacun, head);

    return 0;
}

int readFile(char* fn, RacunPos head) {
    FILE* fp = fopen(fn, "r");
    char buffer[50];

    if (fp == NULL)
        return -1;

    while (fscanf(fp, "%s", buffer) == 1) {
        if (readRacun(buffer, head) == -1) {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);

    return 0;
}

int findArtikl(char* naziv, char* datumOd, char* datumDo, RacunPos head) {
    RacunPos R = head->next;
    ArtiklPos A = NULL;
    int ukupnaKolicina = 0;
    double ukupnaCijena = 0.0;

    for (R; R != NULL; R = R->next) {
        if (strcmp(R->datum, datumOd) >= 0 && strcmp(R->datum, datumDo) <= 0) {
            for (A = R->headArtikl.next; A != NULL; A = A->next) {
                if (strcmp(A->naziv, naziv) == 0) {
                    ukupnaKolicina += A->kolicina;
                    ukupnaCijena += A->kolicina * A->cijena;
                }
            }
        }
    }

    printf("\nArtikl: %s\n", naziv);
    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f\n", ukupnaCijena);

    return 0;
}

int main() {
    Racun head = {.datum = "", .headArtikl = {.naziv = "", .kolicina = 0, .cijena = 0.0, .next = NULL}, .next = NULL};
    RacunPos P = &head;
    RacunPos Q = NULL;
    ArtiklPos A = NULL;

    char naziv[50];
    char datumOd[20];
    char datumDo[20];

    if (readFile("racuni.txt", P) == -1) {
        printf("Greska pri citanju datoteka!\n");
        return -1;
    }

    printf("Unesite naziv artikla: ");
    scanf("%s", naziv);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf("%s", datumOd);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf("%s", datumDo);

    findArtikl(naziv, datumOd, datumDo, P);

    while (P->next != NULL) {
        Q = P->next;
        P->next = Q->next;

        while (Q->headArtikl.next != NULL) {
            A = Q->headArtikl.next;
            Q->headArtikl.next = A->next;
            free(A);
        }

        free(Q);
    }

    return 0;
}