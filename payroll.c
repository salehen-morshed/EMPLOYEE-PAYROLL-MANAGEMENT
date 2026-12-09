/* Employee Payroll Management System (terminal based)
   Data structure 1: AVL Tree    -> all employees, keyed by employee ID
   Data structure 2: Linked List -> payroll history of each employee (one node per month)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "payroll_data.txt"

/* ================= LINKED LIST: one node = one month's salary ================= */
struct record {
    int month, year;
    double basic, allowance, bonus, tax, pf, net;
    struct record *next;
};
typedef struct record record;

/* ================= AVL TREE: one node = one employee ================= */
struct employee {
    int id;
    char name[50];
    char dept[30];
    double basic;
    double bonus;              /* one-time bonus, used in next payroll, then reset to 0 */
    record *head, *tail;       /* payroll history list (tail makes adding O(1)) */
    int height;
    struct employee *left, *right;
};
typedef struct employee employee;

employee *root = NULL;

/* ---------------- input helpers (stop the program crashing on bad input) ---------------- */
void clearInput() {
    int c;
    while ((c = getchar()) != '\n') {
        if (c == EOF) exit(0);
    }
}

int readRange(char *msg, int low, int high) {
    int x;
    while (1) {
        printf("%s", msg);
        if (scanf("%d", &x) == 1 && x >= low && x <= high) return x;
        printf("Invalid input (allowed %d to %d).\n", low, high);
        clearInput();
    }
}

double readMoney(char *msg) {
    double x;
    while (1) {
        printf("%s", msg);
        if (scanf("%lf", &x) == 1 && x > 0) return x;
        printf("Invalid input (must be a positive number).\n");
        clearInput();
    }
}

void readText(char *msg, char *dest, int size) {
    char temp[50] = "";
    printf("%s", msg);
    scanf(" %49[^\n]", temp);
    strncpy(dest, temp, size - 1);
    dest[size - 1] = '\0';
    for (int i = 0; dest[i] != '\0'; i++)      /* '|' is used in the save file */
        if (dest[i] == '|') dest[i] = ' ';
}

/* ======================= LINKED LIST FUNCTIONS (payroll history) ======================= */
void addRecord(employee *e, int m, int y, double basic, double allowance,
               double bonus, double tax, double pf, double net) {
    record *newnode = (record *)malloc(sizeof(record));
    newnode->month = m;
    newnode->year = y;
    newnode->basic = basic;
    newnode->allowance = allowance;
    newnode->bonus = bonus;
    newnode->tax = tax;
    newnode->pf = pf;
    newnode->net = net;
    newnode->next = NULL;

    if (e->head == NULL) {          /* first record */
        e->head = newnode;
        e->tail = newnode;
    } else {                        /* add at the end using tail */
        e->tail->next = newnode;
        e->tail = newnode;
    }
}

record *findRecord(employee *e, int m, int y) {
    record *temp = e->head;
    while (temp != NULL) {
        if (temp->month == m && temp->year == y) return temp;
        temp = temp->next;
    }
    return NULL;
}

void showHistory(employee *e) {
    if (e->head == NULL) {
        printf("No payroll has been processed for %s yet.\n", e->name);
        return;
    }
    printf("\nPayment history of %s (ID %d)\n", e->name, e->id);
    printf("%-9s %10s %10s %10s %10s %10s\n", "Month", "Gross", "Tax", "PF", "Net", "Bonus");
    record *temp = e->head;
    while (temp != NULL) {
        printf("%02d/%-6d %10.2f %10.2f %10.2f %10.2f %10.2f\n", temp->month, temp->year,
               temp->basic + temp->allowance + temp->bonus, temp->tax, temp->pf,
               temp->net, temp->bonus);
        temp = temp->next;
    }
}

void freeHistory(record *head) {
    while (head != NULL) {
        record *temp = head;
        head = head->next;
        free(temp);
    }
}

/* ======================= AVL TREE FUNCTIONS (employees) ======================= */
int getHeight(employee *n) {
    if (n == NULL) return 0;
    return n->height;
}

void updateHeight(employee *n) {
    int l = getHeight(n->left);
    int r = getHeight(n->right);
    n->height = 1 + (l > r ? l : r);
}

int getBalance(employee *n) {
    if (n == NULL) return 0;
    return getHeight(n->left) - getHeight(n->right);
}

employee *rotateRight(employee *y) {
    employee *x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

employee *rotateLeft(employee *x) {
    employee *y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

/* Used after every insert and delete: fixes the node if it became unbalanced */
employee *balanceTree(employee *n) {
    updateHeight(n);
    int balance = getBalance(n);

    if (balance > 1) {                               /* left side too heavy */
        if (getBalance(n->left) < 0)                 /* left-right case */
            n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (balance < -1) {                              /* right side too heavy */
        if (getBalance(n->right) > 0)                /* right-left case */
            n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

employee *createEmployee(int id, char *name, char *dept, double basic) {
    employee *e = (employee *)malloc(sizeof(employee));
    e->id = id;
    strcpy(e->name, name);
    strcpy(e->dept, dept);
    e->basic = basic;
    e->bonus = 0;
    e->head = e->tail = NULL;
    e->height = 1;
    e->left = e->right = NULL;
    return e;
}

employee *insertEmployee(employee *root, employee *e) {
    if (root == NULL) return e;
    if (e->id < root->id)
        root->left = insertEmployee(root->left, e);
    else
        root->right = insertEmployee(root->right, e);
    return balanceTree(root);
}

employee *findMin(employee *root) {
    while (root != NULL && root->left != NULL) root = root->left;
    return root;
}

employee *deleteEmployee(employee *root, int key) {
    if (root == NULL) return NULL;

    if (key < root->id)
        root->left = deleteEmployee(root->left, key);
    else if (key > root->id)
        root->right = deleteEmployee(root->right, key);
    else {
        /* zero or one child */
        if (root->left == NULL || root->right == NULL) {
            employee *child = root->left ? root->left : root->right;
            freeHistory(root->head);
            free(root);
            return child;
        }
        /* two children: take the data of the smallest node on the right side */
        employee *small = findMin(root->right);
        freeHistory(root->head);
        root->id = small->id;
        strcpy(root->name, small->name);
        strcpy(root->dept, small->dept);
        root->basic = small->basic;
        root->bonus = small->bonus;
        root->head = small->head;           /* history list moves with the employee */
        root->tail = small->tail;
        small->head = NULL;                 /* so it is not freed twice */
        small->tail = NULL;
        root->right = deleteEmployee(root->right, small->id);
    }
    return balanceTree(root);
}

employee *searchEmployee(employee *root, int key) {
    if (root == NULL || root->id == key) return root;
    if (key < root->id) return searchEmployee(root->left, key);
    return searchEmployee(root->right, key);
}

int countEmployees(employee *root) {
    if (root == NULL) return 0;
    return 1 + countEmployees(root->left) + countEmployees(root->right);
}

void freeTree(employee *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        freeHistory(root->head);
        free(root);
    }
}

/* ======================= PAYROLL LOGIC ======================= */
/* Monthly tax slabs: up to 25000 -> 0%, 25000-50000 -> 5%, above 50000 -> 10% */
double calculateTax(double gross) {
    if (gross <= 25000) return 0;
    if (gross <= 50000) return (gross - 25000) * 0.05;
    return 25000 * 0.05 + (gross - 50000) * 0.10;
}

/* returns 1 if payroll was made, 0 if this month was already paid */
int processOne(employee *e, int m, int y) {
    if (findRecord(e, m, y) != NULL) return 0;

    double allowance = e->basic * 0.40 + e->basic * 0.10;   /* house rent 40% + medical 10% */
    double gross = e->basic + allowance + e->bonus;
    double tax = calculateTax(gross);
    double pf = e->basic * 0.05;                            /* provident fund 5% of basic */
    double net = gross - tax - pf;

    addRecord(e, m, y, e->basic, allowance, e->bonus, tax, pf, net);
    printf("  Paid %-6d %-20s net = %.2f\n", e->id, e->name, net);
    e->bonus = 0;
    return 1;
}

int processAll(employee *root, int m, int y) {
    if (root == NULL) return 0;
    int total = 0;
    total += processAll(root->left, m, y);      /* inorder: smallest ID first */
    total += processOne(root, m, y);
    total += processAll(root->right, m, y);
    return total;
}

void printPayslip(employee *e, record *r) {
    printf("\n============ PAYSLIP ============\n");
    printf("Employee   : %s (ID %d)\n", e->name, e->id);
    printf("Department : %s\n", e->dept);
    printf("Month      : %02d/%d\n", r->month, r->year);
    printf("---------------------------------\n");
    printf("Basic      : %12.2f\n", r->basic);
    printf("Allowances : %12.2f\n", r->allowance);
    printf("Bonus      : %12.2f\n", r->bonus);
    printf("Gross      : %12.2f\n", r->basic + r->allowance + r->bonus);
    printf("Tax        : %12.2f\n", -r->tax);
    printf("Prov. fund : %12.2f\n", -r->pf);
    printf("---------------------------------\n");
    printf("NET PAY    : %12.2f\n", r->net);
    printf("=================================\n");
}

/* ======================= REPORTS ======================= */
void printEmployee(employee *e) {
    printf("%-6d %-20s %-12s %10.2f\n", e->id, e->name, e->dept, e->basic);
}

void printHeader() {
    printf("%-6s %-20s %-12s %10s\n", "ID", "Name", "Department", "Basic");
}

void showAll(employee *root) {          /* inorder traversal = sorted by ID */
    if (root != NULL) {
        showAll(root->left);
        printEmployee(root);
        showAll(root->right);
    }
}

void collectEmployees(employee *root, employee **arr, int *count) {
    if (root != NULL) {
        collectEmployees(root->left, arr, count);
        arr[*count] = root;
        (*count)++;
        collectEmployees(root->right, arr, count);
    }
}

void showSortedBySalary() {
    int n = countEmployees(root);
    if (n == 0) { printf("No employees yet.\n"); return; }

    employee **arr = (employee **)malloc(n * sizeof(employee *));
    int count = 0;
    collectEmployees(root, arr, &count);

    for (int i = 0; i < n - 1; i++) {           /* highest salary first */
        for (int j = i + 1; j < n; j++) {
            if (arr[j]->basic > arr[i]->basic) {
                employee *temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
    printHeader();
    for (int i = 0; i < n; i++) printEmployee(arr[i]);
    free(arr);
}

void salaryRange(employee *root, double low, double high, int *found) {
    if (root == NULL) return;
    salaryRange(root->left, low, high, found);
    if (root->basic >= low && root->basic <= high) {
        printEmployee(root);
        (*found)++;
    }
    salaryRange(root->right, low, high, found);
}

void departmentTotal(employee *root, char *dept, double *sum, int *count) {
    if (root == NULL) return;
    departmentTotal(root->left, dept, sum, count);
    if (strcmp(root->dept, dept) == 0) {
        *sum += root->basic;
        (*count)++;
    }
    departmentTotal(root->right, dept, sum, count);
}

/* ======================= SAVE AND LOAD ======================= */
void saveTree(employee *root, FILE *f) {
    if (root == NULL) return;
    saveTree(root->left, f);
    fprintf(f, "E|%d|%s|%s|%.2f|%.2f\n", root->id, root->name, root->dept, root->basic, root->bonus);
    for (record *r = root->head; r != NULL; r = r->next)
        fprintf(f, "R|%d|%d|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f\n", r->month, r->year,
                r->basic, r->allowance, r->bonus, r->tax, r->pf, r->net);
    saveTree(root->right, f);
}

void saveToFile() {
    FILE *f = fopen(FILE_NAME, "w");
    if (f == NULL) { printf("Could not save the file.\n"); return; }
    saveTree(root, f);
    fclose(f);
    printf("Data saved to %s\n", FILE_NAME);
}

void loadFromFile() {
    FILE *f = fopen(FILE_NAME, "r");
    if (f == NULL) return;                       /* first run: no file yet */

    char line[200];
    employee *current = NULL;
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == 'E') {
            int id;
            char name[50], dept[30];
            double basic, bonus;
            if (sscanf(line, "E|%d|%49[^|]|%29[^|]|%lf|%lf", &id, name, dept, &basic, &bonus) == 5) {
                current = createEmployee(id, name, dept, basic);
                current->bonus = bonus;
                root = insertEmployee(root, current);
            }
        } else if (line[0] == 'R' && current != NULL) {
            int m, y;
            double b, a, bo, t, p, n;
            if (sscanf(line, "R|%d|%d|%lf|%lf|%lf|%lf|%lf|%lf", &m, &y, &b, &a, &bo, &t, &p, &n) == 8)
                addRecord(current, m, y, b, a, bo, t, p, n);
        }
    }
    fclose(f);
    printf("Loaded %d employee(s) from %s\n", countEmployees(root), FILE_NAME);
}

/* ======================= MENU FUNCTIONS ======================= */
employee *askAndFind() {
    int id = readRange("Employee ID: ", 1, 999999);
    employee *e = searchEmployee(root, id);
    if (e == NULL) printf("Employee not found.\n");
    return e;
}

void addEmployeeMenu() {
    int id = readRange("Employee ID: ", 1, 999999);
    if (searchEmployee(root, id) != NULL) {
        printf("This ID already exists.\n");
        return;
    }
    char name[50], dept[30];
    readText("Name: ", name, 50);
    readText("Department: ", dept, 30);
    double basic = readMoney("Basic salary: ");
    root = insertEmployee(root, createEmployee(id, name, dept, basic));
    printf("Employee added.\n");
}

void removeEmployeeMenu() {
    employee *e = askAndFind();
    if (e == NULL) return;
    root = deleteEmployee(root, e->id);
    printf("Employee removed.\n");
}

void searchMenu() {
    employee *e = askAndFind();
    if (e == NULL) return;
    printHeader();
    printEmployee(e);
    printf("Pending bonus: %.2f | Months paid so far: ", e->bonus);
    int months = 0;
    for (record *r = e->head; r != NULL; r = r->next) months++;
    printf("%d\n", months);
}

void raiseMenu() {
    employee *e = askAndFind();
    if (e == NULL) return;
    double percent = readMoney("Raise percentage: ");
    e->basic += e->basic * percent / 100;
    printf("New basic salary of %s: %.2f\n", e->name, e->basic);
}

void bonusMenu() {
    employee *e = askAndFind();
    if (e == NULL) return;
    e->bonus += readMoney("Bonus amount: ");
    printf("Bonus will be added in the next payroll.\n");
}

void payrollMenu() {
    if (root == NULL) { printf("No employees yet.\n"); return; }
    int m = readRange("Month (1-12): ", 1, 12);
    int y = readRange("Year: ", 2000, 2100);
    int done = processAll(root, m, y);
    printf("Payroll processed for %d employee(s).\n", done);
}

void payslipMenu() {
    employee *e = askAndFind();
    if (e == NULL) return;
    int m = readRange("Month (1-12): ", 1, 12);
    int y = readRange("Year: ", 2000, 2100);
    record *r = findRecord(e, m, y);
    if (r == NULL) printf("No payroll found for that month. Process payroll first.\n");
    else printPayslip(e, r);
}

void historyMenu() {
    employee *e = askAndFind();
    if (e != NULL) showHistory(e);
}

void rangeMenu() {
    double low = readMoney("Minimum salary: ");
    double high = readMoney("Maximum salary: ");
    int found = 0;
    printHeader();
    salaryRange(root, low, high, &found);
    printf("%d employee(s) found.\n", found);
}

void departmentMenu() {
    char dept[30];
    readText("Department: ", dept, 30);
    double sum = 0;
    int count = 0;
    departmentTotal(root, dept, &sum, &count);
    if (count == 0) printf("No employees in that department.\n");
    else printf("%s: %d employee(s), total basic = %.2f, average = %.2f\n",
                dept, count, sum, sum / count);
}

void showMenu() {
    printf("\n====== EMPLOYEE PAYROLL SYSTEM ======\n");
    printf(" 1. Add employee\n");
    printf(" 2. Remove employee\n");
    printf(" 3. Search employee\n");
    printf(" 4. Show all employees\n");
    printf(" 5. Give raise\n");
    printf(" 6. Give bonus\n");
    printf(" 7. Process monthly payroll\n");
    printf(" 8. Show payslip\n");
    printf(" 9. Show payment history\n");
    printf("10. Employees sorted by salary\n");
    printf("11. Salary range search\n");
    printf("12. Department summary\n");
    printf("13. Save data\n");
    printf(" 0. Save and exit\n");
}

int main() {
    loadFromFile();
    int choice;
    do {
        showMenu();
        choice = readRange("Choose: ", 0, 13);
        switch (choice) {
            case 1:  addEmployeeMenu();    break;
            case 2:  removeEmployeeMenu(); break;
            case 3:  searchMenu();         break;
            case 4:
                if (root == NULL) { printf("No employees yet.\n"); break; }
                printHeader();
                showAll(root);
                printf("Employees: %d | Tree height: %d\n", countEmployees(root), getHeight(root));
                break;
            case 5:  raiseMenu();          break;
            case 6:  bonusMenu();          break;
            case 7:  payrollMenu();        break;
            case 8:  payslipMenu();        break;
            case 9:  historyMenu();        break;
            case 10: showSortedBySalary(); break;
            case 11: rangeMenu();          break;
            case 12: departmentMenu();     break;
            case 13: saveToFile();         break;
        }
    } while (choice != 0);

    saveToFile();
    freeTree(root);
    return 0;
}
