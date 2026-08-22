#include <stdio.h>

struct student
{
    int regno;
    char name[20];
};

int main()
{
    FILE *fp;
    struct student s;

    // Open file for writing
    fp = fopen("student.dat", "w");

    if (fp == NULL)
    {
        printf("Error: Cannot create student.dat\n");
        return 1;
    }

    printf("Enter Register Number: ");
    scanf("%d", &s.regno);

    printf("Enter Name: ");
    scanf("%19s", s.name);

    // Write record to file
    fprintf(fp, "%d %s\n", s.regno, s.name);

    fclose(fp);

    // Open file for reading
    fp = fopen("student.dat", "r");

    if (fp == NULL)
    {
        printf("Error: Cannot open student.dat\n");
        return 1;
    }

    // Read record from file
    fscanf(fp, "%d %19s", &s.regno, s.name);

    printf("\nRecord Details\n");
    printf("Register Number : %d\n", s.regno);
    printf("Name            : %s\n", s.name);

    fclose(fp);

    return 0;
}