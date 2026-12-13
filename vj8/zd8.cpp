#include <stdlib.h>
#include <stdio.h>

typedef struct _Node* Position;
typedef struct _Node {
    int value;
    Position left;
    Position right;
} Node;

Position createNode(int value) {
    Position newNode = (Position)malloc(sizeof(Node));

    if (newNode == NULL)
        return NULL;

    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Position insert(int value, Position root) {
    if (root == NULL)
        return createNode(value);

    if (value < root->value)
        root->left = insert(value, root->left);
    else if (value > root->value)
        root->right = insert(value, root->right);
    else
        printf("Element %d vec postoji u stablu!\n", value);

    return root;
}

Position find(int value, Position root) {
    if (root == NULL)
        return NULL;

    if (value < root->value)
        return find(value, root->left);
    else if (value > root->value)
        return find(value, root->right);
    else
        return root;
}

Position findMin(Position root) {
    if (root == NULL)
        return NULL;

    while (root->left != NULL)
        root = root->left;

    return root;
}

Position deleteNode(int value, Position root) {
    Position temp = NULL;

    if (root == NULL) {
        printf("Element %d ne postoji u stablu!\n", value);
        return NULL;
    }

    if (value < root->value) {
        root->left = deleteNode(value, root->left);
    }
    else if (value > root->value) {
        root->right = deleteNode(value, root->right);
    }
    else {
        if (root->left != NULL && root->right != NULL) {
            temp = findMin(root->right);
            root->value = temp->value;
            root->right = deleteNode(temp->value, root->right);
        }
        else {
            temp = root;
            if (root->left == NULL)
                root = root->right;
            else if (root->right == NULL)
                root = root->left;
            free(temp);
        }
    }

    return root;
}

void printInorder(Position root) {
    if (root == NULL)
        return;

    printInorder(root->left);
    printf("%d ", root->value);
    printInorder(root->right);
}

void printPreorder(Position root) {
    if (root == NULL)
        return;

    printf("%d ", root->value);
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(Position root) {
    if (root == NULL)
        return;

    printPostorder(root->left);
    printPostorder(root->right);
    printf("%d ", root->value);
}

int treeHeight(Position root) {
    int leftH, rightH;

    if (root == NULL)
        return 0;

    leftH = treeHeight(root->left);
    rightH = treeHeight(root->right);

    if (leftH > rightH)
        return leftH + 1;
    else
        return rightH + 1;
}

void printLevel(Position root, int level) {
    if (root == NULL)
        return;

    if (level == 1)
        printf("%d ", root->value);
    else if (level > 1) {
        printLevel(root->left, level - 1);
        printLevel(root->right, level - 1);
    }
}

void printLevelOrder(Position root) {
    int h = treeHeight(root);
    int i;

    for (i = 1; i <= h; i++)
        printLevel(root, i);
}

void freeTree(Position root) {
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    Position root = NULL;
    Position found = NULL;
    int izbor = 0;
    int value;

    while (izbor != 8) {
        printf("\n1 - Unos elementa\n");
        printf("2 - Ispis inorder\n");
        printf("3 - Ispis preorder\n");
        printf("4 - Ispis postorder\n");
        printf("5 - Ispis level order\n");
        printf("6 - Pronalazenje elementa\n");
        printf("7 - Brisanje elementa\n");
        printf("8 - Izlaz\n");
        printf("Izbor: ");
        scanf("%d", &izbor);

        switch (izbor) {
            case 1:
                printf("Unesite vrijednost: ");
                scanf("%d", &value);
                root = insert(value, root);
                break;
            case 2:
                printf("Inorder: ");
                printInorder(root);
                printf("\n");
                break;
            case 3:
                printf("Preorder: ");
                printPreorder(root);
                printf("\n");
                break;
            case 4:
                printf("Postorder: ");
                printPostorder(root);
                printf("\n");
                break;
            case 5:
                printf("Level order: ");
                printLevelOrder(root);
                printf("\n");
                break;
            case 6:
                printf("Unesite vrijednost za pretragu: ");
                scanf("%d", &value);
                found = find(value, root);
                if (found != NULL)
                    printf("Element %d je pronaden!\n", found->value);
                else
                    printf("Element %d nije pronaden.\n", value);
                break;
            case 7:
                printf("Unesite vrijednost za brisanje: ");
                scanf("%d", &value);
                root = deleteNode(value, root);
                break;
            case 8:
                break;
            default:
                printf("Krivi unos!\n");
                break;
        }
    }

    freeTree(root);

    return 0;
}