#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Employee {
    int id;
    char name[50];
    char department[30];
    float salary;
    char joinDate[15];
};

FILE *fp;
struct Employee emp;

void addEmployee() {
    fp = fopen("employees.txt", "ab");
    printf("\n--- Add New Employee ---\n");
    printf("Enter ID: ");
    scanf("%d", &emp.id);
    printf("Enter Name: ");
    scanf(" %[^\n]", emp.name);
    printf("Enter Department: ");
    scanf(" %[^\n]", emp.department);
    printf("Enter Salary: ");
    scanf("%f", &emp.salary);
    printf("Enter Join Date (DD/MM/YYYY): ");
    scanf(" %s", emp.joinDate);
    
    fwrite(&emp, sizeof(emp), 1, fp);
    fclose(fp);
    printf("Employee Added Successfully!\n");
}

void viewAll() {
    fp = fopen("employees.txt", "rb");
    if(fp == NULL) {
        printf("No Records Found!\n");
        return;
    }
    printf("\n--- All Employees ---\n");
    printf("ID\tName\tDept\tSalary\tJoin Date\n");
    printf("-------------------------------------------------------\n");
    while(fread(&emp, sizeof(emp), 1, fp)) {
        printf("%d\t%s\t%s\t%.2f\t%s\n", emp.id, emp.name, emp.department, emp.salary, emp.joinDate);
    }
    fclose(fp);
}

void searchEmployee() {
    int id, found = 0;
    printf("Enter Employee ID to Search: ");
    scanf("%d", &id);
    fp = fopen("employees.txt", "rb");
    while(fread(&emp, sizeof(emp), 1, fp)) {
        if(emp.id == id) {
            printf("\nEmployee Found!\n");
            printf("ID: %d\nName: %s\nDept: %s\nSalary: %.2f\nJoin: %s\n", 
                   emp.id, emp.name, emp.department, emp.salary, emp.joinDate);
            found = 1;
            break;
        }
    }
    if(!found) printf("Employee Not Found!\n");
    fclose(fp);
}

void updateSalary() {
    int id;
    float newSalary;
    printf("Enter Employee ID: ");
    scanf("%d", &id);
    fp = fopen("employees.txt", "rb+");
    while(fread(&emp, sizeof(emp), 1, fp)) {
        if(emp.id == id) {
            printf("Current Salary: %.2f\n", emp.salary);
            printf("Enter New Salary: ");
            scanf("%f", &newSalary);
            emp.salary = newSalary;
            fseek(fp, -sizeof(emp), SEEK_CUR);
            fwrite(&emp, sizeof(emp), 1, fp);
            printf("Salary Updated!\n");
            fclose(fp);
            return;
        }
    }
    printf("Employee Not Found!\n");
    fclose(fp);
}

int main() {
    int choice;
    printf("========================================\n");
    printf(" EMPLOYEE MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    
    while(1) {
        printf("\n1. Add Employee\n2. View All\n3. Search Employee\n4. Update Salary\n5. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: addEmployee(); break;
            case 2: viewAll(); break;
            case 3: searchEmployee(); break;
            case 4: updateSalary(); break;
            case 5: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }
    return 0;
}
