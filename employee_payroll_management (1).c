#include <stdio.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define NAME_LEN 50
#define DEPT_LEN 30
#define DATA_FILE "employees.txt"

/* No struct here. Instead we keep several plain arrays, all lined up
   by the SAME index. For example, employee number 3's data is:
   emp_id[3], name[3], department[3], base_salary[3], tax_rate[3]. */
unsigned int emp_id[MAX_EMPLOYEES];
char name[MAX_EMPLOYEES][NAME_LEN];
char department[MAX_EMPLOYEES][DEPT_LEN];
double base_salary[MAX_EMPLOYEES];
float tax_rate[MAX_EMPLOYEES];

int employee_count = 0;

/* Throw away leftover characters (usually the Enter key) after scanf(). */
void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

/* Read one full line of text safely (removes the trailing newline). */
void read_line(char buffer[], int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

/* Search for an employee by ID. Returns the array index, or -1 if not found. */
int find_employee(unsigned int id) {
    int i;
    for (i = 0; i < employee_count; i++) {
        if (emp_id[i] == id) {
            return i;
        }
    }
    return -1;
}

/* Tax amount = salary * (tax rate / 100). */
double compute_tax(double salary, float rate) {
    return salary * (rate / 100.0);
}

/* Net pay = salary - tax. */
double compute_net_pay(double salary, float rate) {
    return salary - compute_tax(salary, rate);
}

/* ---------- Menu option 1 ---------- */
void add_employee(void) {
    unsigned int new_id;
    char new_name[NAME_LEN];
    char new_department[DEPT_LEN];
    double new_salary;
    float new_tax_rate;

    if (employee_count >= MAX_EMPLOYEES) {
        printf("\nEmployee limit reached. Cannot add more records.\n");
        return;
    }

    printf("\n--- Add Employee ---\n");

    printf("Enter employee ID: ");
    if (scanf("%u", &new_id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (find_employee(new_id) != -1) {
        printf("Employee ID already exists.\n");
        return;
    }

    printf("Enter employee name: ");
    read_line(new_name, NAME_LEN);
    if (strlen(new_name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }

    printf("Enter department: ");
    read_line(new_department, DEPT_LEN);

    printf("Enter base salary: ");
    if (scanf("%lf", &new_salary) != 1 || new_salary < 0) {
        printf("Invalid salary. Salary cannot be negative.\n");
        clear_input_buffer();
        return;
    }

    printf("Enter tax rate (%%): ");
    if (scanf("%f", &new_tax_rate) != 1 || new_tax_rate < 0 || new_tax_rate > 100) {
        printf("Invalid tax rate. Enter a value from 0 to 100.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    /* All checks passed, so now we actually store the new employee.
       Every array is written at the same index: employee_count. */
    emp_id[employee_count] = new_id;
    strcpy(name[employee_count], new_name);
    strcpy(department[employee_count], new_department);
    base_salary[employee_count] = new_salary;
    tax_rate[employee_count] = new_tax_rate;

    employee_count = employee_count + 1;

    printf("Employee added successfully.\n");
}

/* Prints one employee's full payslip. We just pass in the INDEX,
   and use that same index into every array. */
void display_employee(int index) {
    double tax = compute_tax(base_salary[index], tax_rate[index]);
    double net = compute_net_pay(base_salary[index], tax_rate[index]);

    printf("\nEmployee ID   : %u\n", emp_id[index]);
    printf("Name          : %s\n", name[index]);
    printf("Department    : %s\n", department[index]);
    printf("Base Salary   : %.2f\n", base_salary[index]);
    printf("Tax Rate      : %.2f%%\n", tax_rate[index]);
    printf("Tax Deduction : %.2f\n", tax);
    printf("Net Pay       : %.2f\n", net);
}

/* ---------- Menu option 2 ---------- */
void display_all_employees(void) {
    int i;

    if (employee_count == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\n%-8s %-15s %-12s %10s %8s %10s %10s\n",
           "ID", "Name", "Department", "Salary", "Tax%", "Deduct", "NetPay");
    printf("--------------------------------------------------------------------\n");

    for (i = 0; i < employee_count; i++) {
        double tax = compute_tax(base_salary[i], tax_rate[i]);
        double net = compute_net_pay(base_salary[i], tax_rate[i]);

        printf("%-8u %-15.15s %-12.12s %10.2f %8.2f %10.2f %10.2f\n",
               emp_id[i], name[i], department[i], base_salary[i], tax_rate[i], tax, net);
    }
}

/* ---------- Menu option 3 ---------- */
void compute_employee_net_pay(void) {
    unsigned int id;
    int index;

    printf("\nEnter employee ID: ");
    if (scanf("%u", &id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    index = find_employee(id);
    if (index == -1) {
        printf("Employee not found.\n");
        return;
    }

    printf("\n--- Payslip ---\n");
    display_employee(index);
}

/* ---------- Menu option 4 ---------- */
void update_salary(void) {
    unsigned int id;
    double new_salary;
    int index;

    printf("\nEnter employee ID: ");
    if (scanf("%u", &id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    index = find_employee(id);
    if (index == -1) {
        printf("Employee not found.\n");
        return;
    }

    printf("Enter new base salary: ");
    if (scanf("%lf", &new_salary) != 1 || new_salary < 0) {
        printf("Invalid salary. Salary cannot be negative.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    base_salary[index] = new_salary;
    printf("Salary updated successfully.\n");
}

/* ---------- Menu option 5 ---------- */
void department_report(void) {
    char target_department[DEPT_LEN];
    int i, found = 0;
    double total_salary = 0.0;
    double total_net = 0.0;

    printf("\nEnter department name: ");
    read_line(target_department, DEPT_LEN);

    printf("\n--- Department Report: %s ---\n", target_department);
    printf("%-8s %-15s %10s %10s\n", "ID", "Name", "Salary", "NetPay");
    printf("------------------------------------------------\n");

    for (i = 0; i < employee_count; i++) {
        if (strcmp(department[i], target_department) == 0) {
            double net = compute_net_pay(base_salary[i], tax_rate[i]);

            printf("%-8u %-15.15s %10.2f %10.2f\n",
                   emp_id[i], name[i], base_salary[i], net);

            total_salary = total_salary + base_salary[i];
            total_net = total_net + net;
            found = 1;
        }
    }

    if (found == 0) {
        printf("No employee found in this department.\n");
        return;
    }

    printf("------------------------------------------------\n");
    printf("Total Base Salary : %.2f\n", total_salary);
    printf("Total Net Pay     : %.2f\n", total_net);
}

/* ---------- Menu option 6 ----------
   Simple file format: one value per line, employee after employee. */
void save_to_file(void) {
    FILE *file = fopen(DATA_FILE, "w");
    int i;

    if (file == NULL) {
        printf("Unable to open file for saving.\n");
        return;
    }

    fprintf(file, "%d\n", employee_count);

    for (i = 0; i < employee_count; i++) {
        fprintf(file, "%u\n", emp_id[i]);
        fprintf(file, "%s\n", name[i]);
        fprintf(file, "%s\n", department[i]);
        fprintf(file, "%.2lf\n", base_salary[i]);
        fprintf(file, "%.2f\n", tax_rate[i]);
    }

    fclose(file);
    printf("Employee records saved to %s successfully.\n", DATA_FILE);
}

/* ---------- Menu option 7 ---------- */
void load_from_file(void) {
    FILE *file = fopen(DATA_FILE, "r");
    int count, i;

    if (file == NULL) {
        printf("No saved data found. Starting with empty records.\n");
        return;
    }

    if (fscanf(file, "%d", &count) != 1 || count < 0 || count > MAX_EMPLOYEES) {
        printf("Invalid data file.\n");
        fclose(file);
        employee_count = 0;
        return;
    }
    getchar(); /* skip the newline left after reading the count */

    employee_count = 0;

    for (i = 0; i < count; i++) {
        if (fscanf(file, "%u", &emp_id[employee_count]) != 1) {
            printf("Could not read all employee records.\n");
            break;
        }
        getchar(); /* skip newline after the ID */

        fgets(name[employee_count], NAME_LEN, file);
        name[employee_count][strcspn(name[employee_count], "\n")] = '\0';

        fgets(department[employee_count], DEPT_LEN, file);
        department[employee_count][strcspn(department[employee_count], "\n")] = '\0';

        if (fscanf(file, "%lf", &base_salary[employee_count]) != 1) {
            printf("Could not read all employee records.\n");
            break;
        }
        if (fscanf(file, "%f", &tax_rate[employee_count]) != 1) {
            printf("Could not read all employee records.\n");
            break;
        }
        getchar(); /* skip newline after the tax rate */

        employee_count = employee_count + 1;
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
