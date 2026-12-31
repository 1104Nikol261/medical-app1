#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct
{
    int id;
    char name[100];
    int age;
    char phone[20];
    char diagnosis[100];
} patient;

patient patients[MAX];
int count = 0;

int find_patient(int id)
{
    for (int i = 0; i < count; i++)
    {
        if (patients[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

void print_patient(patient p)
{
    printf("\nID: %d\n", p.id);
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Phone: %s\n", p.phone);
    printf("Diagnosis: %s\n", p.diagnosis);
}

void add_patient(void)
{
    if (count == MAX)
    {
        printf("Patient list is full!\n");
        return;
    }

    patient p;

    printf("Enter ID: ");
    if (scanf("%d", &p.id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    if (find_patient(p.id) != -1)
    {
        printf("ID already exists!\n");
        return;
    }

    printf("Enter name: ");
    scanf(" %99[^\n]", p.name);

    printf("Enter age: ");
    if (scanf("%d", &p.age) != 1 || p.age < 0 || p.age > 130)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter phone: ");
    scanf(" %19s", p.phone);

    printf("Enter diagnosis: ");
    scanf(" %99[^\n]", p.diagnosis);

    patients[count] = p;
    count++;

    printf("Patient added!\n");
}

void view_patients(void)
{
    if (count == 0)
    {
        printf("No patients found!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        print_patient(patients[i]);
    }
}

void search_patient(void)
{
    int id;

    printf("Enter ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    int index = find_patient(id);

    if (index == -1)
    {
        printf("Patient not found!\n");
    }
    else
    {
        print_patient(patients[index]);
    }
}

void update_patient(void)
{
    int id;

    printf("Enter ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    int index = find_patient(id);

    if (index == -1)
    {
        printf("Patient not found!\n");
        return;
    }

    patient p = patients[index];

    printf("Enter new name: ");
    scanf(" %99[^\n]", p.name);

    printf("Enter new age: ");
    if (scanf("%d", &p.age) != 1 || p.age < 0 || p.age > 130)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter new phone: ");
    scanf(" %19s", p.phone);

    printf("Enter new diagnosis: ");
    scanf(" %99[^\n]", p.diagnosis);

    patients[index] = p;

    printf("Patient updated!\n");
}

void delete_patient(void)
{
    int id;

    printf("Enter ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    int index = find_patient(id);

    if (index == -1)
    {
        printf("Patient not found!\n");
        return;
    }

    for (int i = index; i < count - 1; i++)
    {
        patients[i] = patients[i + 1];
    }

    count--;

    printf("Patient deleted!\n");
}

void sort_patients(void)
{
    patient temp;

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (strcmp(patients[j].name, patients[j + 1].name) > 0)
            {
                temp = patients[j];
                patients[j] = patients[j + 1];
                patients[j + 1] = temp;
            }
        }
    }

    printf("Patients sorted!\n");
    view_patients();
}

void save_patients(void)
{
    FILE *file = fopen("patients.txt", "w");

    if (file == NULL)
    {
        printf("Error saving patients!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        fprintf(file, "%d\n", patients[i].id);
        fprintf(file, "%s\n", patients[i].name);
        fprintf(file, "%d\n", patients[i].age);
        fprintf(file, "%s\n", patients[i].phone);
        fprintf(file, "%s\n", patients[i].diagnosis);
    }

    fclose(file);
    printf("Patients saved!\n");
}

void load_patients(void)
{
    FILE *file = fopen("patients.txt", "r");

    if (file == NULL)
    {
        return;
    }

    while (count < MAX)
    {
        patient p;

        if (fscanf(file, "%d\n", &p.id) != 1)
        {
            break;
        }

        if (fscanf(file, "%99[^\n]\n", p.name) != 1)
        {
            break;
        }

        if (fscanf(file, "%d\n", &p.age) != 1)
        {
            break;
        }

        if (fscanf(file, "%19[^\n]\n", p.phone) != 1)
        {
            break;
        }

        if (fscanf(file, "%99[^\n]\n", p.diagnosis) != 1)
        {
            break;
        }

        if (find_patient(p.id) == -1 && p.age >= 0 && p.age <= 130)
        {
            patients[count] = p;
            count++;
        }
    }

    fclose(file);
}

int main(void)
{
    int choice;

    load_patients();

    do
    {
        printf("\n=== PATIENT INFORMATION SYSTEM ===\n");
        printf("1. Add Patient\n");
        printf("2. View Patients\n");
        printf("3. Search Patient\n");
        printf("4. Update Patient\n");
        printf("5. Delete Patient\n");
        printf("6. Sort Patients\n");
        printf("7. Save Patients\n");
        printf("0. Exit\n");

        printf("Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice!\n");

            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }

            choice = -1;
            continue;
        }

        switch (choice)
        {
            case 1:
                add_patient();
                break;

            case 2:
                view_patients();
                break;

            case 3:
                search_patient();
                break;

            case 4:
                update_patient();
                break;

            case 5:
                delete_patient();
                break;

            case 6:
                sort_patients();
                break;

            case 7:
                save_patients();
                break;

            case 0:
                save_patients();
                printf("Goodbye!\n");
                break;

            default:
                printf("Invalid choice!\n");
                break;
        }

    } while (choice != 0);

    return 0;
}