#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

#define FALSE 0
#define TRUE 1

typedef struct Patient {
    char name[50];
    char surname[50];
    char dob[11]; // date of birth (Format: YYYY-MM-DD for correct alphabetical sorting)
    float height;
    float weight;
    float bmi;
    struct Patient *next;
} Patient;

// AVL Node for Patient Data
typedef struct PatientNode {
    float bmi;
    Patient *patients;
    struct PatientNode *left;
    struct PatientNode *right;
    int height;
} *PatientAVLTree;

typedef struct Node {
    int val;
    struct Node *left;
    struct Node *right;
    int height;
} *AVLTree;

// PatientAVLTree Functions Prototypes

PatientAVLTree loadPatients(const char *filename);
PatientAVLTree insertPatient(PatientAVLTree tree, Patient *patient);
void displayPatients(PatientAVLTree tree);
void infoPatient(PatientAVLTree tree, float bmi);
Patient *youngestPatient(PatientAVLTree tree);
Patient *createPatient(char *name, char *surname, char *dob, float height, float weight, float bmi);

int PatientAVLTreeHeight(PatientAVLTree t);
PatientAVLTree PatientSingleRotateWithLeft(PatientAVLTree k2);
PatientAVLTree PatientSingleRotateWithRight(PatientAVLTree k1);
PatientAVLTree PatientDoubleRotateWithLeft(PatientAVLTree k3);
PatientAVLTree PatientDoubleRotateWithRight(PatientAVLTree k3);

// Template AVLTree Functions Prototypes

AVLTree CreateTree(void);
AVLTree MakeEmptyTree(AVLTree);
AVLTree InsertElement(int, AVLTree);
AVLTree SingleRotateWithLeft(AVLTree);
AVLTree SingleRotateWithRight(AVLTree);
AVLTree DoubleRotateWithLeft(AVLTree);
AVLTree DoubleRotateWithRight(AVLTree);
void DisplayTree(AVLTree);
void DisplayTreeStructure(AVLTree, int);
int AVLTreeHeight(AVLTree);
int Max(int, int);
int CountNodes(AVLTree);
AVLTree FindElement(int, AVLTree);

// PatientAVLTree Functions Definitions

int PatientAVLTreeHeight(PatientAVLTree t) {
    return t == NULL ? -1 : t->height;
}

PatientAVLTree PatientSingleRotateWithLeft(PatientAVLTree k2) {
    PatientAVLTree k1 = k2->left;
    k2->left = k1->right;
    k1->right = k2;

    k2->height = Max(PatientAVLTreeHeight(k2->left), PatientAVLTreeHeight(k2->right)) + 1;
    k1->height = Max(PatientAVLTreeHeight(k1->left), k2->height) + 1;

    return k1;
}

PatientAVLTree PatientSingleRotateWithRight(PatientAVLTree k1) {
    PatientAVLTree k2 = k1->right;
    k1->right = k2->left;
    k2->left = k1;

    k1->height = Max(PatientAVLTreeHeight(k1->left), PatientAVLTreeHeight(k1->right)) + 1;
    k2->height = Max(PatientAVLTreeHeight(k2->right), k1->height) + 1;

    return k2;
}

PatientAVLTree PatientDoubleRotateWithLeft(PatientAVLTree k3) {
    k3->left = PatientSingleRotateWithRight(k3->left);
    return PatientSingleRotateWithLeft(k3);
}

PatientAVLTree PatientDoubleRotateWithRight(PatientAVLTree k3) {
    k3->right = PatientSingleRotateWithLeft(k3->right);
    return PatientSingleRotateWithRight(k3);
}

// Template AVLTree Functions Definitions

AVLTree CreateTree(void) {
    return NULL;
}

AVLTree MakeEmptyTree(AVLTree t) {
    if (t != NULL) {
        MakeEmptyTree(t->left);
        MakeEmptyTree(t->right);
        free(t);
    }
    return NULL;
}

AVLTree InsertElement(int val, AVLTree t) {
    if (t == NULL) {
        t = malloc(sizeof(struct Node));
        if (t == NULL) {
            printf("Out of memory space!!!\n");
        } else {
            t->val = val;
            t->height = 0;
            t->left = t->right = NULL;
        }
    } else if (val < t->val) {
        t->left = InsertElement(val, t->left);

        if (AVLTreeHeight(t->left) - AVLTreeHeight(t->right) == 2) {
            if (val < t->left->val) {
                t = SingleRotateWithLeft(t);
            } else {
                t = DoubleRotateWithLeft(t);
            }
        }
    } else if (val > t->val) {
        t->right = InsertElement(val, t->right);

        if (AVLTreeHeight(t->right) - AVLTreeHeight(t->left) == 2) {
            if (val > t->right->val) {
                t = SingleRotateWithRight(t);
            } else {
                t = DoubleRotateWithRight(t);
            }
        }
    }

    t->height = Max(AVLTreeHeight(t->left), AVLTreeHeight(t->right)) + 1;
    return t;
}

AVLTree SingleRotateWithLeft(AVLTree k2) {
    AVLTree k1 = k2->left;
    k2->left = k1->right;
    k1->right = k2;

    k2->height = Max(AVLTreeHeight(k2->left), AVLTreeHeight(k2->right)) + 1;
    k1->height = Max(AVLTreeHeight(k1->left), k2->height) + 1;

    return k1;
}

AVLTree SingleRotateWithRight(AVLTree k1) {
    AVLTree k2 = k1->right;
    k1->right = k2->left;
    k2->left = k1;

    k1->height = Max(AVLTreeHeight(k1->left), AVLTreeHeight(k1->right)) + 1;
    k2->height = Max(AVLTreeHeight(k2->right), k1->height) + 1;

    return k2;
}

AVLTree DoubleRotateWithLeft(AVLTree k3) {
    k3->left = SingleRotateWithRight(k3->left);
    return SingleRotateWithLeft(k3);
}

AVLTree DoubleRotateWithRight(AVLTree k3) {
    k3->right = SingleRotateWithLeft(k3->right);
    return SingleRotateWithRight(k3);
}

void DisplayTree(AVLTree t) {
    if (t != NULL) {
        DisplayTree(t->left);
        printf("%d\n", t->val);
        DisplayTree(t->right);
    }
}

void DisplayTreeStructure(AVLTree t, int depth) {
    int i;
    if (t != NULL) {
        DisplayTreeStructure(t->right, depth + 1);
        for (i = 0; i < depth; i++) {
            printf("     ");
        }
        printf("%d\n", t->val);
        DisplayTreeStructure(t->left, depth + 1);
    }
}

int AVLTreeHeight(AVLTree t) {
    return t == NULL ? -1 : t->height;
}

int Max(int x, int y) {
    return x > y ? x : y;
}

int CountNodes(AVLTree t) {
    if (t == NULL) {
        return 0;
    }
    return 1 + CountNodes(t->left) + CountNodes(t->right);
}

AVLTree FindElement(int val, AVLTree t) {
    if (t == NULL) {
        return NULL;
    } else if (val < t->val) {
        return FindElement(val, t->left);
    } else if (val > t->val) {
        return FindElement(val, t->right);
    } else {
        return t;
    }
}

#endif // AVL_TREE_H