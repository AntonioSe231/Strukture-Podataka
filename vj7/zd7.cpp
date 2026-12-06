#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct _Dir* DirPos;
typedef struct _Dir {
    char name[50];
    DirPos sibling;
    DirPos child;
} Dir;

typedef struct _Stog* StogPos;
typedef struct _Stog {
    DirPos dir;
    StogPos next;
} Stog;

int push(StogPos head, DirPos dir) {
    StogPos newS = (StogPos)malloc(sizeof(Stog));

    if (newS == NULL)
        return -1;

    newS->dir = dir;
    newS->next = head->next;
    head->next = newS;

    return 0;
}

DirPos pop(StogPos head) {
    StogPos temp = head->next;
    DirPos dir = NULL;

    if (temp == NULL)
        return NULL;

    dir = temp->dir;
    head->next = temp->next;
    free(temp);

    return dir;
}

DirPos findDir(char* name, DirPos current) {
    DirPos P = current->child;

    while (P != NULL) {
        if (strcmp(P->name, name) == 0)
            return P;
        P = P->sibling;
    }

    return NULL;
}

int makeDir(char* name, DirPos current) {
    DirPos newDir = NULL;
    DirPos P = current->child;

    if (findDir(name, current) != NULL) {
        printf("Direktorij vec postoji!\n");
        return -1;
    }

    newDir = (DirPos)malloc(sizeof(Dir));
    if (newDir == NULL)
        return -1;

    strcpy(newDir->name, name);
    newDir->sibling = NULL;
    newDir->child = NULL;

    if (current->child == NULL || strcmp(name, current->child->name) < 0) {
        newDir->sibling = current->child;
        current->child = newDir;
        return 0;
    }

    while (P->sibling != NULL && strcmp(P->sibling->name, name) < 0)
        P = P->sibling;

    newDir->sibling = P->sibling;
    P->sibling = newDir;

    return 0;
}

DirPos changeDir(char* name, DirPos current, StogPos stack) {
    DirPos target = findDir(name, current);

    if (target == NULL) {
        printf("Direktorij ne postoji!\n");
        return current;
    }

    if (push(stack, current) == -1)
        return current;

    return target;
}

DirPos goBack(DirPos current, StogPos stack) {
    DirPos parent = pop(stack);

    if (parent == NULL) {
        printf("Vec ste u korijenskom direktoriju!\n");
        return current;
    }

    return parent;
}

void printDir(DirPos current) {
    DirPos P = current->child;

    printf("\nSadrzaj direktorija %s:\n", current->name);

    if (P == NULL) {
        printf("Direktorij je prazan.\n");
        return;
    }

    while (P != NULL) {
        printf("  %s\n", P->name);
        P = P->sibling;
    }
}

void freeTree(DirPos current) {
    if (current == NULL)
        return;

    freeTree(current->child);
    freeTree(current->sibling);
    free(current);
}

int main() {
    Dir root = {.name = "C:", .sibling = NULL, .child = NULL};
    Stog stackHead = {.dir = NULL, .next = NULL};
    DirPos current = &root;
    StogPos S = &stackHead;
    StogPos Q = NULL;

    int izbor = 0;
    char name[50];

    while (izbor != 5) {
        printf("\nTrenutni direktorij: %s\n", current->name);
        printf("1 - md\n");
        printf("2 - cd dir\n");
        printf("3 - cd..\n");
        printf("4 - dir\n");
        printf("5 - izlaz\n");
        printf("Izbor: ");
        scanf("%d", &izbor);

        switch (izbor) {
            case 1:
                printf("Unesite naziv direktorija: ");
                scanf("%s", name);
                makeDir(name, current);
                break;
            case 2:
                printf("Unesite naziv direktorija: ");
                scanf("%s", name);
                current = changeDir(name, current, S);
                break;
            case 3:
                current = goBack(current, S);
                break;
            case 4:
                printDir(current);
                break;
            case 5:
                break;
            default:
                printf("Krivi unos!\n");
                break;
        }
    }

    freeTree(root.child);

    while (S->next != NULL) {
        Q = S->next;
        S->next = Q->next;
        free(Q);
    }

    return 0;
}