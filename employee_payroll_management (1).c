
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define NAME_LEN 50
#define DEPT_LEN 30
#define DATA_FILE "employees.txt"

typedef struct {
    unsigned int emp_id;
    char name[NAME_LEN];
    char department[DEPT_LEN];
    double base_salary;
    float tax_rate;
} Employee;

Employee employees[MAX_EMPLOYEES];
int employee_count = 0;

/* Remove leftover characters from the input buffer. */
void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

/* Read a non-empty line safely. */
void read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

/* Find an employee by ID. */
int find_employee(unsigned int id) {
    for (int i = 0; i < employee_count; i++) {
        if (employees[i].emp_id == id) {
            return i;
        }
    }
    return -1;
}

/* Calculate tax deduction. */
double compute_tax(const Employee *e) {
    return e->base_salary * (e->tax_rate / 100.0);
}

/* Calculate net salary after tax deduction. */
double compute_net_pay(const Employee *e) {
    return e->base_salary - compute_tax(e);
}

void add_employee(void) {
    if (employee_count >= MAX_EMPLOYEES) {
        printf("\nEmployee limit reached. Cannot add more records.\n");
        return;
    }

    Employee e;

    printf("\n--- Add Employee ---\n");
    printf("Enter employee ID: ");
    if (scanf("%u", &e.emp_id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (find_employee(e.emp_id) != -1) {
        printf("Employee ID already exists.\n");
        return;
    }

    printf("Enter employee name: ");
    read_line(e.name, NAME_LEN);

    if (strlen(e.name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }

    printf("Enter department: ");
    read_line(e.department, DEPT_LEN);

    printf("Enter base salary: ");
    if (scanf("%lf", &e.base_salary) != 1 || e.base_salary < 0) {
        printf("Invalid salary. Salary cannot be negative.\n");
        clear_input_buffer();
        return;
    }

    printf("Enter tax rate (%%): ");
    if (scanf("%f", &e.tax_rate) != 1 || e.tax_rate < 0 || e.tax_rate > 100) {
        printf("Invalid tax rate. Enter a value from 0 to 100.\n");
        clear_input_buffer();
        return;
    }

    employees[employee_count++] = e;
    printf("Employee added successfully.\n");
}

void display_employee(const Employee *e) {
    printf("\nEmployee ID   : %u\n", e->emp_id);
    printf("Name          : %s\n", e->name);
    printf("Department    : %s\n", e->department);
    printf("Base Salary   : %.2f\n", e->base_salary);
    printf("Tax Rate      : %.2f%%\n", e->tax_rate);
    printf("Tax Deduction : %.2f\n", compute_tax(e));
    printf("Net Pay       : %.2f\n", compute_net_pay(e));
}

void display_all_employees(void) {
    if (employee_count == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\n%-8s %-22s %-18s %12s %10s %12s %12s\n",
           "ID", "Name", "Department", "Salary", "Tax %", "Deduction", "Net Pay");
    printf("--------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < employee_count; i++) {
        Employee *e = &employees[i];
        printf("%-8u %-22.22s %-18.18s %12.2f %10.2f %12.2f %12.2f\n",
               e->emp_id,
               e->name,
               e->department,
               e->base_salary,
               e->tax_rate,
               compute_tax(e),
               compute_net_pay(e));
    }
}

void compute_employee_net_pay(void) {
    unsigned int id;

    printf("\nEnter employee ID: ");
    if (scanf("%u", &id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    int index = find_employee(id);
    if (index == -1) {
        printf("Employee not found.\n");
        return;
    }

    printf("\n--- Payslip ---\n");
    display_employee(&employees[index]);
}

void update_salary(void) {
    unsigned int id;
    double new_salary;

    printf("\nEnter employee ID: ");
    if (scanf("%u", &id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }

    int index = find_employee(id);
    if (index == -1) {
        printf("Employee not found.\n");
        clear_input_buffer();
        return;
    }

    printf("Enter new base salary: ");
    if (scanf("%lf", &new_salary) != 1 || new_salary < 0) {
        printf("Invalid salary. Salary cannot be negative.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    employees[index].base_salary = new_salary;
    printf("Salary updated successfully.\n");
}

void department_report(void) {
    char department[DEPT_LEN];
    int found = 0;
    double total_salary = 0.0;
    double total_net = 0.0;

    printf("\nEnter department name: ");
    read_line(department, DEPT_LEN);

    printf("\n--- Department Report: %s ---\n", department);
    printf("%-8s %-22s %12s %12s\n", "ID", "Name", "Salary", "Net Pay");
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < employee_count; i++) {
        if (strcmp(employees[i].department, department) == 0) {
            printf("%-8u %-22.22s %12.2f %12.2f\n",
                   employees[i].emp_id,
                   employees[i].name,
                   employees[i].base_salary,
                   compute_net_pay(&employees[i]));
            total_salary += employees[i].base_salary;
            total_net += compute_net_pay(&employees[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No employee found in this department.\n");
        return;
    }

    printf("------------------------------------------------------------\n");
    printf("Total Base Salary : %.2f\n", total_salary);
    printf("Total Net Pay     : %.2f\n", total_net);
}

/* Basic text-mode file handling: each employee is written as one
   line of comma-separated fields using fprintf/fscanf. */
void save_to_file(void) {
    FILE *file = fopen(DATA_FILE, "w");

    if (file == NULL) {
        printf("Unable to open file for saving.\n");
        return;
    }

    fprintf(file, "%d\n", employee_count);
    for (int i = 0; i < employee_count; i++) {
        Employee *e = &employees[i];
        fprintf(file, "%u,%s,%s,%.2lf,%.2f\n",
                e->emp_id, e->name, e->department, e->base_salary, e->tax_rate);
    }

    fclose(file);
    printf("Employee records saved to %s successfully.\n", DATA_FILE);
}

void load_from_file(void) {
    FILE *file = fopen(DATA_FILE, "r");

    if (file == NULL) {
        printf("No saved data found. Starting with empty records.\n");
        return;
    }

    int count;
    if (fscanf(file, "%d\n", &count) != 1 || count < 0 || count > MAX_EMPLOYEES) {
        printf("Invalid data file.\n");
        fclose(file);
        employee_count = 0;
        return;
    }

    employee_count = 0;
    for (int i = 0; i < count; i++) {
        Employee e;
        if (fscanf(file, "%u,%49[^,],%29[^,],%lf,%f\n",
                    &e.emp_id, e.name, e.department, &e.base_salary, &e.tax_rate) != 5) {
            printf("Could not read all employee records.\n");
            break;
        }
        employees[employee_count++] = e;
    }

    fclose(file);
    printf("%d employee record(s) loaded from %s.\n", employee_count, DATA_FILE);
}

void menu(void) {
    printf("\n=============================================\n");
    printf("       EMPLOYEE PAYROLL MANAGEMENT\n");
    printf("=============================================\n");
    printf("1. Add Employee\n");
    printf("2. Display All Employees\n");
    printf("3. Compute Net Pay / View Payslip\n");
    printf("4. Update Salary\n");
    printf("5. Department Report\n");
    printf("6. Save Records to File\n");
    printf("7. Load Records from File\n");
    printf("0. Exit\n");
    printf("---------------------------------------------\n");
    printf("Enter your choice: ");
}

int main(void) {
    int choice;

    printf("Welcome to Employee Payroll Management System\n");
    load_from_file();

    do {
        menu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice. Please enter a number.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_employee();
                break;
            case 2:
                display_all_employees();
                break;
            case 3:
                compute_employee_net_pay();
                break;
            case 4:
                update_salary();
                break;
            case 5:
                department_report();
                break;
            case 6:
                save_to_file();
                break;
            case 7:
                load_from_file();
                break;
            case 0:
                printf("\nThank you for using the system.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
