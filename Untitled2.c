#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct Student {
    long long roll;      // BIG numeric roll number
    char name[50];
    float marks;
};

char currentRole[10];
char currentUser[50];

// Function Prototypes
int loginSystem();
void mainMenu();
void adminMenu();
void userMenu();
void staffMenu();
void guestMenu();

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

void clearInputBuffer();

/* ======================== MAIN ======================== */

int main() {
    if (loginSystem()) {
        mainMenu();
    } else {
        printf("\nAccess Denied. Exiting...\n");
    }
    return 0;
}

/* ==================== LOGIN SYSTEM ==================== */

int loginSystem() {
    char username[50], password[50];
    char fileUser[50], filePass[50], fileRole[10];

    printf("===== Login =====\n");
    printf("Username: ");
    scanf("%49s", username);
    printf("Password: ");
    scanf("%49s", password);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Error: %s not found!\n", CREDENTIAL_FILE);
        return 0;
    }

    while (fscanf(fp, "%49s %49s %9s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(username, fileUser) == 0 &&
            strcmp(password, filePass) == 0) {

            strcpy(currentRole, fileRole);
            strcpy(currentUser, fileUser);
            fclose(fp);
            printf("\nLogin successful. Role: %s\n", currentRole);
            return 1;
        }
    }

    fclose(fp);
    printf("\nInvalid username or password.\n");
    return 0;
}

/* ======================= MENUS ======================== */

void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else if (strcmp(currentRole, "USER") == 0)
        userMenu();
    else if (strcmp(currentRole, "STAFF") == 0)
        staffMenu();
    else
        guestMenu();
}

void adminMenu() {
    int choice;

    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }

    } while (1);
}

void staffMenu() {
    int choice;

    do {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }

    } while (1);
}

void userMenu() {
    int choice;

    do {
        printf("\n===== USER MENU =====\n");
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: searchStudent(); break;
            case 3: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }

    } while (1);
}

void guestMenu() {
    int choice;

    do {
        printf("\n===== GUEST MENU =====\n");
        printf("1. Display Students\n");
        printf("2. Logout\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1: displayStudents(); break;
            case 2: printf("Logging out...\n"); return;
            default: printf("Invalid choice!\n");
        }

    } while (1);
}

/* ================= STUDENT OPERATIONS ================= */

void addStudent() {
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error: could not open %s for writing.\n", STUDENT_FILE);
        return;
    }

    printf("\n===== ADD STUDENT =====\n");
    printf("Enter roll number: ");
    if (scanf("%lld", &s.roll) != 1) {
        clearInputBuffer();
        printf("Invalid roll number.\n");
        fclose(fp);
        return;
    }

    printf("Enter name (no spaces): ");
    scanf("%49s", s.name);

    printf("Enter marks: ");
    if (scanf("%f", &s.marks) != 1) {
        clearInputBuffer();
        printf("Invalid marks.\n");
        fclose(fp);
        return;
    }

    fprintf(fp, "%lld %s %.2f\n", s.roll, s.name, s.marks);
    fclose(fp);
    printf("Student added successfully.\n");
}

void displayStudents() {
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    printf("\n===== STUDENT LIST =====\n");
    printf("%-15s %-20s %-10s\n", "Roll", "Name", "Marks");
    printf("--------------------------------------------------\n");

    int count = 0;
    while (fscanf(fp, "%lld %49s %f", &s.roll, s.name, &s.marks) == 3) {
        printf("%-15lld %-20s %-10.2f\n", s.roll, s.name, s.marks);
        count++;
    }

    if (count == 0) {
        printf("No records to display.\n");
    }

    fclose(fp);
}

void searchStudent() {
    long long targetRoll;
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    printf("\n===== SEARCH STUDENT =====\n");
    printf("Enter roll number to search: ");
    if (scanf("%lld", &targetRoll) != 1) {
        clearInputBuffer();
        printf("Invalid roll number.\n");
        fclose(fp);
        return;
    }

    int found = 0;
    while (fscanf(fp, "%lld %49s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == targetRoll) {
            printf("\nRecord found:\n");
            printf("Roll  : %lld\n", s.roll);
            printf("Name  : %s\n", s.name);
            printf("Marks : %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No student found with roll number %lld.\n", targetRoll);
    }

    fclose(fp);
}

void updateStudent() {
    long long targetRoll;
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        printf("Error: could not create temporary file.\n");
        fclose(fp);
        return;
    }

    printf("\n===== UPDATE STUDENT =====\n");
    printf("Enter roll number to update: ");
    if (scanf("%lld", &targetRoll) != 1) {
        clearInputBuffer();
        printf("Invalid roll number.\n");
        fclose(fp);
        fclose(temp);
        return;
    }

    int found = 0;
    while (fscanf(fp, "%lld %49s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == targetRoll) {
            printf("Existing record: %lld %s %.2f\n", s.roll, s.name, s.marks);

            printf("Enter new name (no spaces): ");
            scanf("%49s", s.name);

            printf("Enter new marks: ");
            if (scanf("%f", &s.marks) != 1) {
                clearInputBuffer();
                printf("Invalid marks. Update aborted for this record.\n");
            }

            found = 1;
        }
        fprintf(temp, "%lld %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    if (!found) {
        printf("No student found with roll number %lld.\n", targetRoll);
        remove("temp.txt");
    } else {
        remove(STUDENT_FILE);
        rename("temp.txt", STUDENT_FILE);
        printf("Student record updated successfully.\n");
    }
}

void deleteStudent() {
    long long targetRoll;
    struct Student s;
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (!temp) {
        printf("Error: could not create temporary file.\n");
        fclose(fp);
        return;
    }

    printf("\n===== DELETE STUDENT =====\n");
    printf("Enter roll number to delete: ");
    if (scanf("%lld", &targetRoll) != 1) {
        clearInputBuffer();
        printf("Invalid roll number.\n");
        fclose(fp);
        fclose(temp);
        return;
    }

    int found = 0;
    while (fscanf(fp, "%lld %49s %f", &s.roll, s.name, &s.marks) == 3) {
        if (s.roll == targetRoll) {
            found = 1;
            continue;   // skip this record
        }
        fprintf(temp, "%lld %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    if (!found) {
        printf("No student found with roll number %lld.\n", targetRoll);
        remove("temp.txt");
    } else {
        remove(STUDENT_FILE);
        rename("temp.txt", STUDENT_FILE);
        printf("Student record deleted successfully.\n");
    }
}

/* ====================== UTILITIES ===================== */

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // discard
    }
}
