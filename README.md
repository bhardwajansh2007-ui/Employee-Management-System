# Employee Management System

## Project Overview

The **Employee Management System** is a menu-driven **C** project built using **Data Structures and Algorithms (DSA)** concepts. It manages employee records through an array-based Abstract Data Type (`EmployeeList` of `Employee` structs) and demonstrates **Linear Search**, **Bubble Sort**, and **Binary Search**, including direct comparison-count benchmarking between Linear Search and Binary Search.

---

## Project Modules

### Module 1: Employee Data Entry, Update & Deletion

* Add new employee records with duplicate ID validation (capacity: `100` employees).
* Store Employee ID, Name, Department, Salary, and Joining Date.
* Update existing employee details by ID.
* Delete employee records by ID using array shifting.

### Module 2: Employee Display & Department Salary Report

* Display all stored employee records.
* Generate department-wise employee listings.
* Calculate total employee count, total salary, and average salary per department.

### Module 3: Linear Search

* Search employees by **Name** or **Department**.
* Count and display the total number of comparisons made.

### Module 4: Bubble Sort & Binary Search

* Sort employee records by ID in ascending order using **Bubble Sort** (with early-exit optimization).
* Search employees by ID using **Binary Search**.
* Compare **Linear Search** vs. **Binary Search** comparison counts side-by-side for a given Employee ID.

---

## Technologies Used

* **Language:** C (C11 standard)
* **Compiler:** GCC / MinGW
* **IDE:** VS Code / Code::Blocks

---

## Data Structures & Algorithms Used

| Concept | Implementation in C |
| :--- | :--- |
| **Structure (`struct`)** | `Employee` record (`id`, `name`, `department`, `salary`, `joiningDate`) |
| **Array-Based List ADT** | `EmployeeList` (`Employee data[MAX_EMPLOYEES]`, `int count`) |
| **Linear Search** | Searching by Name, Department, and ID |
| **Bubble Sort** | Sorting employee records by `id` before Binary Search |
| **Binary Search** | Fast ID-based lookup on the sorted employee array |

---

## Time Complexity

| Operation | Time Complexity | Notes |
| :--- | :--- | :--- |
| **Add Employee** | O(n) | O(n) duplicate ID check + O(1) append |
| **Update Employee** | O(n) | Linear lookup by ID |
| **Delete Employee** | O(n) | Linear lookup + array element shifting |
| **Display Employees** | O(n) | Iterates through all `count` records |
| **Department Report** | O(n) | Scans all records matching department |
| **Linear Search** | O(n) | Checks records sequentially |
| **Bubble Sort** | O(n²) | O(n) best case when already sorted |
| **Binary Search** | O(log n) | Requires array sorted by Employee ID |

> **Note:** Binary Search automatically invokes Bubble Sort first to ensure the employee array is sorted by ID.

---

## Project Structure

```text
Employee-Management-System/
├── employee_management.c   # Main C source file (DSA implementation)
├── README.md               # Project documentation
└── .gitignore              # Ignores compiled binaries
```

---

## How to Compile & Run

### Compile

```bash
gcc -Wall -Wextra -std=c11 employee_management.c -o employee
```

### Run on Windows

```powershell
.\employee.exe
```

### Run on Linux / macOS

```bash
./employee
```

---

## Future Enhancements

* Persistent storage using binary/CSV file handling (`fopen`, `fread`, `fwrite`).
* Dynamic memory allocation (`malloc` / `realloc`) to remove the fixed 100-employee limit.
* Additional sorting algorithms (Merge Sort / Quick Sort) for larger datasets.
* Search by salary range or joining date.

---

**Project Name:** Employee Management System  
**Language:** C  
**Project Type:** Data Structures and Algorithms (DSA)
