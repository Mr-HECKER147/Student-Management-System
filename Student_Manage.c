#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float marks;
} Student;

void addStudent(FILE *fp) {
    Student s;
    printf("Enter ID, Name, Age, Marks:\n");
    scanf(" %d %49s %d %f", &s.id, &s.name, &s.age, &s.marks);
    printf("Writing to file: ID=%d, Name=%s, Age=%d, Marks=%f\n", s.id, s.name, s.age, s.marks);
    if (fwrite(&s, sizeof(Student), 1, fp) != 1) {
        printf("Error writing to file!\n");
    } else {
        printf("Record added.\n");
    }
}

void displayStudents(FILE *fp) {
    Student s;
    rewind(fp);
    printf("ID\tName\tAge\tMarks\n");
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf(" %d\t%s\t%d\t%f\n", s.id, s.name, s.age, s.marks);
    }
    if (ferror(fp)) {
        printf("Error reading from file!\n");
    }
}

void searchStudent(FILE *fp, int searchId) {
    Student s;
    rewind(fp);
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == searchId) {
            printf("Found: %d\t%s\t%d\t%.2f\n", s.id, s.name, s.age, s.marks);
            return;
        }
    }
    printf("Record with ID %d not found.\n", searchId);
}
void removeStudent(FILE *fp, int removeId) {
    Student s;
    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        return;
    }

    rewind(fp);
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id != removeId) {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    fp = fopen("students.dat", "rb+");
    if (fp == NULL) {
        printf("Error reopening file!\n");
        return;
    }

    printf("Record with ID %d removed.\n", removeId);
}
int main() {
    FILE *fp;
    int choice, searchId,removeId;
    fp = fopen("students.dat", "rb+");
    if (!fp) fp = fopen("students.dat", "wb+"); // Create if doesn't exist

    do {
        printf("\nMENU:\n1. Add Student\n2. Display All\n3. Search by ID\n4. Delete by ID\n5. Exit\nChoose: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                fseek(fp, 0, SEEK_END);
                addStudent(fp);
                break;
            case 2:
                displayStudents(fp);
                break;
            case 3:
                printf("Enter Student ID to search: ");
                scanf("%d", &searchId);
                searchStudent(fp, searchId);
                break;
            case 4:
                printf("Enter Student ID to remove: ");
                scanf("%d", &removeId);
                removeStudent(fp, removeId);
                break;
            case 5:
                fclose(fp);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}