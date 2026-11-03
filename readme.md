# Employee Management System

## Project Overview

The Employee Management System is a menu-driven C++ project developed using Object-Oriented Programming (OOP) and Data Structures and Algorithms (DSA).

It manages employee records and demonstrates Linear Search, Binary Search and Bubble Sort.

## Project Modules

### Module 1: Employee Data Entry and Update

* Add employee details.
* Update employee information.
* Delete employee records.
* Store ID, Name, Department, Salary and Joining Date.

### Module 2: Employee Display and Salary Report

* Display all employees.
* Generate department-wise reports.
* Calculate total and average salary.

### Module 3: Linear Search

* Search employees by name.
* Search employees by department.
* Count search comparisons.

### Module 4: Binary Search

* Sort employees by ID using Bubble Sort.
* Search employees using Binary Search.
* Compare Linear Search and Binary Search.

## Technologies Used

* Language: C++
* Compiler: GCC / MinGW
* IDE: VS Code / Code::Blocks

## OOP Concepts

* Classes and Objects
* Encapsulation
* Data Abstraction
* Member Functions

## DSA Concepts

| Concept       | Application                |
| ------------- | -------------------------- |
| Array         | Employee storage           |
| Linear Search | Name and department search |
| Bubble Sort   | Sorting employee IDs       |
| Binary Search | ID-based searching         |

## Time Complexity

| Operation         | Complexity |
| ----------------- | ---------- |
| Add Employee      | O(1)       |
| Update Employee   | O(n)       |
| Delete Employee   | O(n)       |
| Display Employees | O(n)       |
| Linear Search     | O(n)       |
| Bubble Sort       | O(n²)      |
| Binary Search     | O(log n)   |

Note: Binary Search requires sorted employee IDs. Sorting is performed before searching.

## How to Run

Compile:

```bash
g++ employee_management.cpp -o employee
```

Run on Windows:

```bash
employee.exe
```

Run on Linux:

```bash
./employee
```

## Future Enhancements

* File handling for permanent storage.
* Search by salary.
* Sorting by department.
* Database integration.

## Conclusion

This project demonstrates the practical use of OOP concepts and searching and sorting algorithms in C++. It provides basic employee record management and helps understand the performance difference between Linear Search and Binary Search.

**Project Name:** Employee Management System

**Language:** C++

**Project Type:** OOP and DSA
