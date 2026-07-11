#include "avlTree.h"

int main(int argc, char *argv[]) {
    // Handling command-line arguments properly. Fallback to default if not provided
    const char *filename = "patients.txt";
    if (argc > 1) {
        filename = argv[1];
    }

    PatientAVLTree tree = loadPatients(filename);
    if (tree == NULL) {
        printf("Simulation terms aborted due to missing file or database constraints.\n");
        return 1;
    }

    // menu
    int choice;
    do {
        printf("\n--- Patient Management System ---\n");
        printf("1. Display Full Index\n");
        printf("2. Display Patient Info by BMI\n");
        printf("3. Display Youngest Patient\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input token type detected.\n");
            break;
        }

        switch (choice) {
            case 1:
                displayPatients(tree);
                break;
            case 2: {
                float bmi;
                printf("Enter BMI: ");
                scanf("%f", &bmi);
                infoPatient(tree, bmi);
                break;
            }
            case 3: {
                Patient *youngest = youngestPatient(tree);
                if (youngest) {
                    printf("Youngest Patient: %s %s, DOB: %s, Height: %.2f, Weight: %.2f, BMI: %.2f\n",
                           youngest->name, youngest->surname, youngest->dob, youngest->height,
                           youngest->weight, youngest->bmi);
                } else {
                    printf("No patients mapped into memory.\n");
                }
                break;
            }
            case 4:
                printf("Exiting system framework...\n");
                break;
            default:
                printf("Invalid menu option selection. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

// Loading patients from .txt file
PatientAVLTree loadPatients(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file context");
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    PatientAVLTree tree = NULL;

    while (fgets(line, sizeof(line), file)) {
        char name[50], surname[50], dob[11];
        float height, weight, bmi;

        // Stripping trailing whitespace or newlines safely across systems
        line[strcspn(line, "\r\n")] = 0;

        if (sscanf(line, "%[^;];%[^;];%[^;];%f;%f;%f", name, surname, dob, &height, &weight, &bmi) == 6) {
            Patient *patient = createPatient(name, surname, dob, height, weight, bmi);
            tree = insertPatient(tree, patient);
        }
    }
    fclose(file);
    return tree;
}

// Creating a New Patient
Patient *createPatient(char *name, char *surname, char *dob, float height, float weight, float bmi) {
    Patient *newPatient = (Patient *)malloc(sizeof(Patient));
    if (newPatient == NULL) {
        printf("Out of memory space allocation error for patient descriptor!\n");
        exit(1);
    }
    strcpy(newPatient->name, name);
    strcpy(newPatient->surname, surname);
    strcpy(newPatient->dob, dob);
    newPatient->height = height;
    newPatient->weight = weight;
    newPatient->bmi = bmi;
    newPatient->next = NULL;
    return newPatient;
}

// Inserting a patient node into the AVLTree
PatientAVLTree insertPatient(PatientAVLTree tree, Patient *patient) {
    // to insert as a root
    if (tree == NULL) {
        tree = (PatientAVLTree)malloc(sizeof(struct PatientNode));
        if (tree == NULL) {
            printf("Out of memory space allocation error for node structural layout!\n");
            exit(1);
        }
        tree->bmi = patient->bmi;
        tree->patients = patient;
        tree->left = tree->right = NULL;
        tree->height = 0;
        return tree;
    }
    // to insert as a left subtree
    else if (patient->bmi < tree->bmi) {
        tree->left = insertPatient(tree->left, patient);

        if (PatientAVLTreeHeight(tree->left) - PatientAVLTreeHeight(tree->right) == 2) {
            if (patient->bmi < tree->left->bmi) {
                tree = PatientSingleRotateWithLeft(tree);
            } else {
                tree = PatientDoubleRotateWithLeft(tree);
            }
        }
    }
    // to insert as a right subtree
    else if (patient->bmi > tree->bmi) {
        tree->right = insertPatient(tree->right, patient);

        if (PatientAVLTreeHeight(tree->right) - PatientAVLTreeHeight(tree->left) == 2) {
            if (patient->bmi > tree->right->bmi) {
                tree = PatientSingleRotateWithRight(tree);
            } else {
                tree = PatientDoubleRotateWithRight(tree);
            }
        }
    }
    // If bmi's are matched, store in that node's linked list tail
    else {
        Patient *current = tree->patients;
        while (current->next) {
            current = current->next;
        }
        current->next = patient;
        return tree;
    }

    // Updating height info safely using specialized macro functions
    tree->height = Max(PatientAVLTreeHeight(tree->left), PatientAVLTreeHeight(tree->right)) + 1;

    return tree;
}

// displaying according to BMI's sort (In-order Traversal)
void displayPatients(PatientAVLTree tree) {
    if (tree) {
        displayPatients(tree->left);
        printf("BMI: %.1f\n", tree->bmi);
        Patient *current = tree->patients;
        while (current) {
            printf("  %s %s, DOB: %s, Height: %.2f, Weight: %.2f\n",
                   current->name, current->surname, current->dob, current->height, current->weight);
            current = current->next;
        }
        displayPatients(tree->right);
    }
}

// Displaying patient info for a given BMI
void infoPatient(PatientAVLTree tree, float bmi) {
    if (!tree) {
        printf("No patients with BMI %.1f found.\n", bmi);
        return;
    }
    if (bmi < tree->bmi) {
        infoPatient(tree->left, bmi);
    }
    else if (bmi > tree->bmi) {
        infoPatient(tree->right, bmi);
    }
    // displaying all patients with the same BMI
    else {
        printf("Patients with BMI %.1f:\n", bmi);
        Patient *current = tree->patients;
        while (current) {
            printf("  %s %s, DOB: %s, Height: %.2f, Weight: %.2f\n",
                   current->name, current->surname, current->dob, current->height, current->weight);
            current = current->next;
        }
    }
}

// Finding the youngest patient using structural date comparison
Patient *youngestPatient(PatientAVLTree tree) {
    if (!tree) return NULL;

    // Recursive search across subtrees
    Patient *youngestLeft = youngestPatient(tree->left);
    Patient *youngestRight = youngestPatient(tree->right);

    Patient *youngest = tree->patients;
    Patient *current = tree->patients->next;

    while (current) {
        if (isYounger(current, youngest)) {
            youngest = current;
        }
        current = current->next;
    }

    // Left subtree comparison
    if (youngestLeft && isYounger(youngestLeft, youngest)) {
        youngest = youngestLeft;
    }

    // Right subtree comparison
    if (youngestRight && isYounger(youngestRight, youngest)) {
        youngest = youngestRight;
    }

    return youngest;
}

// Helper function to safely check if patient 'a' is younger than patient 'b'
int isYounger(Patient *a, Patient *b) {
    if (!a) return 0;
    if (!b) return 1; // If b doesn't exist, a is naturally younger

    int dayA, monthA, yearA;
    int dayB, monthB, yearB;

    // Supports dots (DD.MM.YYYY) or slashes (DD/MM/YYYY)
    if (sscanf(a->dob, "%d.%d.%d", &dayA, &monthA, &yearA) != 3 &&
        sscanf(a->dob, "%d/%d/%d", &dayA, &monthA, &yearA) != 3) {
        // Fallback for YYYY-MM-DD format if that's what's used
        sscanf(a->dob, "%d-%d-%d", &yearA, &monthA, &dayA);
    }

    if (sscanf(b->dob, "%d.%d.%d", &dayB, &monthB, &yearB) != 3 &&
        sscanf(b->dob, "%d/%d/%d", &dayB, &monthB, &yearB) != 3) {
        sscanf(b->dob, "%d-%d-%d", &yearB, &monthB, &dayB);
    }

    if (yearA != yearB) {
        return yearA > yearB;
    }
    if (monthA != monthB) {
        return monthA > monthB;
    }
    return dayA > dayB;
}
