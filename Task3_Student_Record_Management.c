/* CodeOrbit Tech - Task 3: Structures & File Handling Mini Project
   Add, view, update and delete student records stored in a binary file. */

#include <stdio.h>
#include <stdlib.h>

#define DATA_FILE "students.dat"
#define TEMP_FILE "students_temp.dat"

struct Student {
    int id;
    char name[50];
    float marks;
};

void addStudent(void)
{
    FILE *fp = fopen(DATA_FILE, "ab");
    struct Student s;

    if (fp == NULL) {
        printf("Could not open the data file.\n");
        return;
    }

    printf("Enter student ID: ");
    if (scanf("%d", &s.id) != 1) { printf("Invalid ID.\n"); fclose(fp); return; }

    printf("Enter student name (one word): ");
    if (scanf("%49s", s.name) != 1) { printf("Invalid name.\n"); fclose(fp); return; }

    printf("Enter marks: ");
    if (scanf("%f", &s.marks) != 1) { printf("Invalid marks.\n"); fclose(fp); return; }

    if (fwrite(&s, sizeof(s), 1, fp) == 1)
        printf("Student record added successfully.\n");
    else
        printf("Could not save the record.\n");

    fclose(fp);
}

void viewStudents(void)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    struct Student s;
    int count = 0;

    if (fp == NULL) {
        printf("No student records found yet.\n");
        return;
    }

    printf("\n--- STUDENT RECORDS ---\n");
    while (fread(&s, sizeof(s), 1, fp) == 1) {
        printf("ID: %d | Name: %s | Marks: %.2f\n", s.id, s.name, s.marks);
        count++;
    }

    if (count == 0)
        printf("No records in the file.\n");

    fclose(fp);
}

void updateStudent(void)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *temp = fopen(TEMP_FILE, "wb");
    struct Student s;
    int id, found = 0;

    if (fp == NULL || temp == NULL) {
        printf("Could not open required file(s).\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("Enter student ID to update: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        fclose(fp); fclose(temp); remove(TEMP_FILE);
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (s.id == id) {
            found = 1;
            printf("Enter new name (one word): ");
            if (scanf("%49s", s.name) != 1) {
                printf("Invalid name.\n");
                fclose(fp); fclose(temp); remove(TEMP_FILE);
                return;
            }
            printf("Enter new marks: ");
            if (scanf("%f", &s.marks) != 1) {
                printf("Invalid marks.\n");
                fclose(fp); fclose(temp); remove(TEMP_FILE);
                return;
            }
        }
        fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (remove(DATA_FILE) != 0 || rename(TEMP_FILE, DATA_FILE) != 0) {
        printf("Could not replace the data file.\n");
        return;
    }

    if (found) printf("Student record updated.\n");
    else printf("Student ID not found. No record was changed.\n");
}

void deleteStudent(void)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *temp = fopen(TEMP_FILE, "wb");
    struct Student s;
    int id, found = 0;

    if (fp == NULL || temp == NULL) {
        printf("Could not open required file(s).\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("Enter student ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        fclose(fp); fclose(temp); remove(TEMP_FILE);
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (s.id == id)
            found = 1;
        else
            fwrite(&s, sizeof(s), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (remove(DATA_FILE) != 0 || rename(TEMP_FILE, DATA_FILE) != 0) {
        printf("Could not replace the data file.\n");
        return;
    }

    if (found) printf("Student record deleted.\n");
    else printf("Student ID not found. No record was deleted.\n");
}

int main(void)
{
    int choice;

    do {
        printf("\n--- STUDENT RECORD MANAGEMENT ---\n");
        printf("1. Add student\n2. View students\n");
        printf("3. Update student\n4. Delete student\n5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: printf("Program ended.\n"); break;
            default: printf("Choose a number from 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}
