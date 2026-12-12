#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define NAME_LEN 100
#define DEPT_LEN 100
#define DATE_LEN 30

/* Employee record structure */
typedef struct {
    int id;
    char name[NAME_LEN];
    char department[DEPT_LEN];
    float salary;
    char joiningDate[DATE_LEN];
} Employee;

/* Array-based list ADT for storing employees */
typedef struct {
    Employee data[MAX_EMPLOYEES];
    int count;
} EmployeeList;

/* Reads a full line from stdin and strips trailing newline characters. */
static int readLine(const char *prompt, char *buffer, int size) {
    if (prompt != NULL) {
        printf("%s", prompt);
    }

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        len--;
    } else {
        /* Discard remaining characters on the line if input exceeded buffer size */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    if (len > 0 && buffer[len - 1] == '\r') {
        buffer[len - 1] = '\0';
    }

    return 1;
}

/* Reads and validates an integer from stdin; returns 0 on EOF. */
static int readInt(const char *prompt, int *outValue) {
    char line[64];
    while (1) {
        if (!readLine(prompt, line, sizeof(line))) {
            return 0;
        }
        char *start = line;
        while (isspace((unsigned char)*start)) {
            start++;
        }
        if (*start == '\0') {
            printf("Invalid input. Enter a valid integer.\n");
            continue;
        }
        char *endPtr = NULL;
        long val = strtol(start, &endPtr, 10);
        while (isspace((unsigned char)*endPtr)) {
            endPtr++;
        }
        if (*endPtr != '\0') {
            printf("Invalid input. Enter a valid integer.\n");
            continue;
        }
        *outValue = (int)val;
        return 1;
    }
}

/* Reads and validates a floating-point number from stdin; returns 0 on EOF. */
static int readFloat(const char *prompt, float *outValue) {
    char line[64];
    while (1) {
        if (!readLine(prompt, line, sizeof(line))) {
            return 0;
        }
        char *start = line;
        while (isspace((unsigned char)*start)) {
            start++;
        }
        if (*start == '\0') {
            printf("Invalid input. Enter a valid number.\n");
            continue;
        }
        char *endPtr = NULL;
        float val = strtof(start, &endPtr);
        while (isspace((unsigned char)*endPtr)) {
            endPtr++;
        }
        if (*endPtr != '\0') {
            printf("Invalid input. Enter a valid number.\n");
            continue;
        }
        *outValue = val;
        return 1;
    }
}

static void printEmployee(const Employee *emp) {
    printf("\nID: %d", emp->id);
    printf("\nName: %s", emp->name);
    printf("\nDepartment: %s", emp->department);
    printf("\nSalary: %.2f", emp->salary);
    printf("\nJoining Date: %s", emp->joiningDate);
    printf("\n-----------------------------");
}

static int findIndexByID(const EmployeeList *list, int id) {
    for (int i = 0; i < list->count; i++) {
        if (list->data[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void swapEmployees(Employee *a, Employee *b) {
    Employee temp = *a;
    *a = *b;
    *b = temp;
}

/* Bubble Sort: sorts employee array in ascending order of ID. */
static void bubbleSortByID(EmployeeList *list) {
    for (int i = 0; i < list->count - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < list->count - i - 1; j++) {
            if (list->data[j].id > list->data[j + 1].id) {
                swapEmployees(&list->data[j], &list->data[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
    printf("\nEmployees Sorted By ID!");
}

/* MODULE 1: ADD EMPLOYEE */
static void addEmployee(EmployeeList *list) {
    if (list->count >= MAX_EMPLOYEES) {
        printf("\nEmployee Limit Reached!");
        return;
    }

    Employee temp;
    if (!readInt("\nEnter Employee ID: ", &temp.id)) {
        return;
    }

    if (findIndexByID(list, temp.id) != -1) {
        printf("\nEmployee ID Already Exists!");
        return;
    }

    if (!readLine("Enter Name: ", temp.name, NAME_LEN)) {
        return;
    }
    if (!readLine("Enter Department: ", temp.department, DEPT_LEN)) {
        return;
    }
    if (!readFloat("Enter Salary: ", &temp.salary)) {
        return;
    }
    if (!readLine("Enter Joining Date: ", temp.joiningDate, DATE_LEN)) {
        return;
    }

    list->data[list->count] = temp;
    list->count++;

    printf("\nEmployee Added Successfully!");
}

/* UPDATE EMPLOYEE */
static void updateEmployee(EmployeeList *list) {
    int id;
    if (!readInt("\nEnter Employee ID: ", &id)) {
        return;
    }

    int idx = findIndexByID(list, id);
    if (idx == -1) {
        printf("\nEmployee Not Found!");
        return;
    }

    if (!readLine("\nEnter New Name: ", list->data[idx].name, NAME_LEN)) {
        return;
    }
    if (!readLine("Enter New Department: ", list->data[idx].department, DEPT_LEN)) {
        return;
    }
    if (!readFloat("Enter New Salary: ", &list->data[idx].salary)) {
        return;
    }
    if (!readLine("Enter New Joining Date: ", list->data[idx].joiningDate, DATE_LEN)) {
        return;
    }

    printf("\nEmployee Updated Successfully!");
}

/* DELETE EMPLOYEE (Array shift deletion) */
static void deleteEmployee(EmployeeList *list) {
    int id;
    if (!readInt("\nEnter Employee ID: ", &id)) {
        return;
    }

    int idx = findIndexByID(list, id);
    if (idx == -1) {
        printf("\nEmployee Not Found!");
        return;
    }

    for (int i = idx; i < list->count - 1; i++) {
        list->data[i] = list->data[i + 1];
    }
    list->count--;

    printf("\nEmployee Deleted Successfully!");
}

/* MODULE 2: DISPLAY EMPLOYEES */
static void displayEmployees(const EmployeeList *list) {
    if (list->count == 0) {
        printf("\nNo Employee Records!");
        return;
    }

    for (int i = 0; i < list->count; i++) {
        printEmployee(&list->data[i]);
    }
}

/* DEPARTMENT-WISE SALARY REPORT */
static void departmentReport(const EmployeeList *list) {
    if (list->count == 0) {
        printf("\nNo Employee Records!");
        return;
    }

    char dept[DEPT_LEN];
    if (!readLine("\nEnter Department: ", dept, DEPT_LEN)) {
        return;
    }

    float total = 0.0f;
    int found = 0;

    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->data[i].department, dept) == 0) {
            printEmployee(&list->data[i]);
            total += list->data[i].salary;
            found++;
        }
    }

    if (found == 0) {
        printf("\nNo Employees Found!");
        return;
    }

    printf("\nTotal Employees: %d", found);
    printf("\nTotal Salary: %.2f", total);
    printf("\nAverage Salary: %.2f", total / found);
}

/* MODULE 3: LINEAR SEARCH */
static void linearSearch(const EmployeeList *list) {
    if (list->count == 0) {
        printf("\nNo Employee Records!");
        return;
    }

    int choice;
    printf("\n1. Search By Name");
    printf("\n2. Search By Department");
    if (!readInt("\nEnter Choice: ", &choice)) {
        return;
    }

    if (choice != 1 && choice != 2) {
        printf("\nInvalid Search Choice!");
        return;
    }

    char value[NAME_LEN];
    if (!readLine("\nEnter Search Value: ", value, NAME_LEN)) {
        return;
    }

    int found = 0;
    int comparisons = 0;

    for (int i = 0; i < list->count; i++) {
        comparisons++;
        if (choice == 1 && strcmp(list->data[i].name, value) == 0) {
            printEmployee(&list->data[i]);
            found++;
        } else if (choice == 2 && strcmp(list->data[i].department, value) == 0) {
            printEmployee(&list->data[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("\nEmployee Not Found!");
    }
    printf("\nTotal Comparisons: %d", comparisons);
}

/* MODULE 4: BINARY SEARCH */
static void binarySearch(EmployeeList *list) {
    if (list->count == 0) {
        printf("\nNo Employee Records!");
        return;
    }

    bubbleSortByID(list);

    int id;
    if (!readInt("\nEnter Employee ID: ", &id)) {
        return;
    }

    int low = 0;
    int high = list->count - 1;
    int comparisons = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;

        if (list->data[mid].id == id) {
            printf("\nEmployee Found!");
            printEmployee(&list->data[mid]);
            printf("\nBinary Search Comparisons: %d", comparisons);
            return;
        } else if (list->data[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    printf("\nEmployee Not Found!");
    printf("\nBinary Search Comparisons: %d", comparisons);
}

/* COMPARE LINEAR AND BINARY SEARCH */
static void compareSearch(EmployeeList *list) {
    if (list->count == 0) {
        printf("\nNo Employee Records!");
        return;
    }

    int id;
    if (!readInt("\nEnter Employee ID: ", &id)) {
        return;
    }

    int linearCount = 0;
    for (int i = 0; i < list->count; i++) {
        linearCount++;
        if (list->data[i].id == id) {
            break;
        }
    }

    bubbleSortByID(list);

    int low = 0;
    int high = list->count - 1;
    int binaryCount = 0;
    int found = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        binaryCount++;

        if (list->data[mid].id == id) {
            found = 1;
            break;
        } else if (list->data[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    printf("\nLinear Search Comparisons: %d", linearCount);
    printf("\nBinary Search Comparisons: %d", binaryCount);

    if (found) {
        printf("\nEmployee Found!");
    } else {
        printf("\nEmployee Not Found!");
    }
}

int main(void) {
    EmployeeList system = { .count = 0 };
    int choice = -1;

    do {
        printf("\n\n================================");
        printf("\n   EMPLOYEE MANAGEMENT SYSTEM");
        printf("\n================================");
        printf("\n1. Add Employee");
        printf("\n2. Update Employee");
        printf("\n3. Delete Employee");
        printf("\n4. Display All Employees");
        printf("\n5. Department-wise Salary Report");
        printf("\n6. Linear Search");
        printf("\n7. Binary Search");
        printf("\n8. Compare Linear and Binary Search");
        printf("\n0. Exit");

        if (!readInt("\n\nEnter Your Choice: ", &choice)) {
            break;
        }

        switch (choice) {
            case 1:
                addEmployee(&system);
                break;
            case 2:
                updateEmployee(&system);
                break;
            case 3:
                deleteEmployee(&system);
                break;
            case 4:
                displayEmployees(&system);
                break;
            case 5:
                departmentReport(&system);
                break;
            case 6:
                linearSearch(&system);
                break;
            case 7:
                binarySearch(&system);
                break;
            case 8:
                compareSearch(&system);
                break;
            case 0:
                printf("\nThank You!");
                break;
            default:
                printf("\nInvalid Choice!");
                break;
        }
    } while (choice != 0);

    return 0;
}
