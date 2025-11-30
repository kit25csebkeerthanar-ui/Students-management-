#include <stdio.h>
#include <string.h>
#include <ctype.h>

// ------------------ VALIDATION FUNCTIONS ---------------------

int isValidChoice(char ch[]) {
    return (strlen(ch) == 1 && isdigit(ch[0]) && ch[0] >= '1' && ch[0] <= '5');
}

// NAME: ONLY ALPHABETS AND SPACE
int isValidName(char name[]) {
    if (strlen(name) == 0) return 0;

    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && name[i] != ' ')
            return 0;
    }
    return 1;
}

// ROLL: EXACTLY 12 DIGITS ONLY
int isValidRoll(char roll[]) {
    if (strlen(roll) != 12)
        return 0;

    for (int i = 0; roll[i] != '\0'; i++) {
        if (!isdigit(roll[i]))
            return 0;
    }
    return 1;
}

// GRADE: ONLY ONE ALPHABET
int isValidGrade(char grade[]) {
    if (strlen(grade) != 1)
        return 0;

    if (!isalpha(grade[0]))
        return 0;

    return 1;
}

// ------------------ STRUCTURE ---------------------

struct Student {
    char roll[20];
    char name[50];
    char grade[5];
};

// ------------------ DUPLICATE CHECK ---------------------

int isDuplicateRoll(char roll[]) {
    FILE *fp;
    struct Student s;
    char line[150];

    fp = fopen("students.txt", "r");
    if (!fp)
        return 0;   // No file = no duplicate

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%[^|]|%[^|]|%s", s.roll, s.name, s.grade);

        if (strcmp(roll, s.roll) == 0) {
            fclose(fp);
            return 1;   // Duplicate found
        }
    }

    fclose(fp);
    return 0;   // No duplicate
}

// ------------------ MAIN PROGRAM ---------------------

int main() {
    FILE *fp, *temp;
    struct Student s;
    char choiceStr[10], line[150];
    int choice;

    while (1) {
        printf("\n==============================");
        printf("\n    STUDENT MANAGEMENT SYSTEM");
        printf("\n==============================");
        printf("\n1. Add Student");
        printf("\n2. View Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Exit");
        printf("\nEnter your choice (1–5): ");

        scanf("%s", choiceStr);

        if (!isValidChoice(choiceStr)) {
            printf("? Invalid choice! Enter only 1–5.\n");
            continue;
        }

        choice = choiceStr[0] - '0';

        // ---------------- ADD STUDENT ----------------
        if (choice == 1) {
            fp = fopen("students.txt", "a");

            // ROLL WITH DUPLICATE CHECK
            do {
                printf("Enter Roll (ONLY 12 DIGITS): ");
                scanf("%s", s.roll);

                if (!isValidRoll(s.roll)) {
                    printf("? Invalid Roll! Only 12 numeric digits allowed.\n");
                }
                else if (isDuplicateRoll(s.roll)) {
                    printf("? Roll already exists! Enter a unique roll.\n");
                }

            } while (!isValidRoll(s.roll) || isDuplicateRoll(s.roll));

            // NAME
            do {
                printf("Enter Name (ONLY Alphabets & space): ");
                scanf(" %[^\n]", s.name);

                if (!isValidName(s.name))
                    printf("? Invalid Name! Numbers & symbols not allowed.\n");

            } while (!isValidName(s.name));

            // GRADE
            do {
                printf("Enter Grade (ONLY ONE Alphabet): ");
                scanf("%s", s.grade);

                if (!isValidGrade(s.grade))
                    printf("? Invalid Grade! Only ONE alphabet allowed.\n");

            } while (!isValidGrade(s.grade));

            fprintf(fp, "%s|%s|%s\n", s.roll, s.name, s.grade);
            fclose(fp);

            printf("? Student added successfully!\n");
        }

        // ---------------- VIEW STUDENTS ----------------
        else if (choice == 2) {
            fp = fopen("students.txt", "r");
            if (!fp) {
                printf("No records found.\n");
                continue;
            }

            printf("\n--- Student Records ---\n");
            while (fgets(line, sizeof(line), fp)) {
                sscanf(line, "%[^|]|%[^|]|%s", s.roll, s.name, s.grade);

                if (isValidRoll(s.roll) && isValidName(s.name) && isValidGrade(s.grade)) {
                    printf("Roll: %s | Name: %s | Grade: %s\n",
                           s.roll, s.name, s.grade);
                }
            }
            fclose(fp);
        }

        // ---------------- SEARCH STUDENT ----------------
        else if (choice == 3) {
            char searchRoll[20];
            int found = 0;

            printf("Enter Roll to search: ");
            scanf("%s", searchRoll);

            if (!isValidRoll(searchRoll)) {
                printf("? Invalid Roll format!\n");
                continue;
            }

            fp = fopen("students.txt", "r");
            if (!fp) {
                printf("No records found.\n");
                continue;
            }

            while (fgets(line, sizeof(line), fp)) {
                sscanf(line, "%[^|]|%[^|]|%s", s.roll, s.name, s.grade);

                if (strcmp(searchRoll, s.roll) == 0) {
                    printf("\n? Record Found!");
                    printf("\nRoll: %s\nName: %s\nGrade: %s\n",
                           s.roll, s.name, s.grade);
                    found = 1;
                    break;
                }
            }
            fclose(fp);

            if (!found)
                printf("? Student not found.\n");
        }

        // ---------------- UPDATE STUDENT ----------------
        else if (choice == 4) {
            char searchRoll[20];
            int found = 0;

            printf("Enter Roll to update: ");
            scanf("%s", searchRoll);

            if (!isValidRoll(searchRoll)) {
                printf("? Invalid Roll format!\n");
                continue;
            }

            fp = fopen("students.txt", "r");
            temp = fopen("temp.txt", "w");

            while (fgets(line, sizeof(line), fp)) {
                sscanf(line, "%[^|]|%[^|]|%s", s.roll, s.name, s.grade);

                if (strcmp(searchRoll, s.roll) == 0) {
                    found = 1;

                    do {
                        printf("New Name (ONLY alphabets): ");
                        scanf(" %[^\n]", s.name);

                        if (!isValidName(s.name))
                            printf("? Invalid Name!\n");

                    } while (!isValidName(s.name));

                    do {
                        printf("New Grade (ONLY ONE alphabet): ");
                        scanf("%s", s.grade);

                        if (!isValidGrade(s.grade))
                            printf("? Invalid Grade!\n");

                    } while (!isValidGrade(s.grade));
                }

                fprintf(temp, "%s|%s|%s\n", s.roll, s.name, s.grade);
            }

            fclose(fp);
            fclose(temp);

            remove("students.txt");
            rename("temp.txt", "students.txt");

            if (found)
                printf("? Record updated successfully!\n");
            else
                printf("? Roll number not found.\n");
        }

        // ---------------- EXIT ----------------
        else if (choice == 5) {
            printf("? Exiting program...\n");
            break;
        }
    }

    return 0;
}
