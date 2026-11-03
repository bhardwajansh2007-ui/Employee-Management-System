
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Employee
{
private:
    int id;
    string name, department, joiningDate;
    float salary;

public:

    // Add Employee Details
    void addEmployee()
    {
        cout << "\nEnter Employee ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Department: ";
        getline(cin, department);

        cout << "Enter Salary: ";
        cin >> salary;

        cin.ignore();

        cout << "Enter Joining Date: ";
        getline(cin, joiningDate);
    }

    // Update Employee Details
    void updateEmployee()
    {
        cin.ignore();

        cout << "\nEnter New Name: ";
        getline(cin, name);

        cout << "Enter New Department: ";
        getline(cin, department);

        cout << "Enter New Salary: ";
        cin >> salary;

        cin.ignore();

        cout << "Enter New Joining Date: ";
        getline(cin, joiningDate);
    }

    // Display Employee
    void display()
    {
        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nDepartment: " << department;
        cout << "\nSalary: " << salary;
        cout << "\nJoining Date: " << joiningDate;
        cout << "\n-----------------------------";
    }

    // Get Employee ID
    int getID()
    {
        return id;
    }

    // Get Employee Name
    string getName()
    {
        return name;
    }

    // Get Department
    string getDepartment()
    {
        return department;
    }

    // Get Salary
    float getSalary()
    {
        return salary;
    }
};


class EmployeeManagement
{
private:

    Employee emp[100];
    int count = 0;

public:

    // MODULE 1: ADD EMPLOYEE

    void addEmployee()
    {
        if(count >= 100)
        {
            cout << "\nEmployee Limit Reached!";
            return;
        }

        Employee temp;
        temp.addEmployee();

        for(int i = 0; i < count; i++)
        {
            if(emp[i].getID() == temp.getID())
            {
                cout << "\nEmployee ID Already Exists!";
                return;
            }
        }

        emp[count] = temp;
        count++;

        cout << "\nEmployee Added Successfully!";
    }


    // UPDATE EMPLOYEE

    void updateEmployee()
    {
        int id, found = 0;

        cout << "\nEnter Employee ID: ";
        cin >> id;

        for(int i = 0; i < count; i++)
        {
            if(emp[i].getID() == id)
            {
                emp[i].updateEmployee();
                found = 1;
                cout << "\nEmployee Updated Successfully!";
                break;
            }
        }

        if(!found)
            cout << "\nEmployee Not Found!";
    }


    // DELETE EMPLOYEE

    void deleteEmployee()
    {
        int id, found = -1;

        cout << "\nEnter Employee ID: ";
        cin >> id;

        for(int i = 0; i < count; i++)
        {
            if(emp[i].getID() == id)
            {
                found = i;
                break;
            }
        }

        if(found == -1)
        {
            cout << "\nEmployee Not Found!";
            return;
        }

        for(int i = found; i < count - 1; i++)
        {
            emp[i] = emp[i + 1];
        }

        count--;

        cout << "\nEmployee Deleted Successfully!";
    }


    // MODULE 2: DISPLAY EMPLOYEES

    void displayEmployees()
    {
        if(count == 0)
        {
            cout << "\nNo Employee Records!";
            return;
        }

        for(int i = 0; i < count; i++)
        {
            emp[i].display();
        }
    }


    // DEPARTMENT-WISE LISTING

    void departmentReport()
    {
        string dept;
        float total = 0;
        int found = 0;

        cin.ignore();

        cout << "\nEnter Department: ";
        getline(cin, dept);

        for(int i = 0; i < count; i++)
        {
            if(emp[i].getDepartment() == dept)
            {
                emp[i].display();
                total += emp[i].getSalary();
                found++;
            }
        }

        if(found == 0)
        {
            cout << "\nNo Employees Found!";
            return;
        }

        cout << "\nTotal Employees: " << found;
        cout << "\nTotal Salary: " << total;
        cout << "\nAverage Salary: " << total / found;
    }


    // MODULE 3: LINEAR SEARCH

    void linearSearch()
    {
        int choice, found = 0, comparisons = 0;
        string value;

        cout << "\n1. Search By Name";
        cout << "\n2. Search By Department";

        cout << "\nEnter Choice: ";
        cin >> choice;

        cin.ignore();

        cout << "\nEnter Search Value: ";
        getline(cin, value);

        for(int i = 0; i < count; i++)
        {
            comparisons++;

            if(choice == 1 && emp[i].getName() == value)
            {
                emp[i].display();
                found++;
            }

            else if(choice == 2 &&
                    emp[i].getDepartment() == value)
            {
                emp[i].display();
                found++;
            }
        }

        if(found == 0)
            cout << "\nEmployee Not Found!";

        cout << "\nTotal Comparisons: " << comparisons;
    }


    // SORT EMPLOYEES BY ID

    void sortEmployees()
    {
        for(int i = 0; i < count - 1; i++)
        {
            for(int j = 0; j < count - i - 1; j++)
            {
                if(emp[j].getID() > emp[j + 1].getID())
                {
                    swap(emp[j], emp[j + 1]);
                }
            }
        }

        cout << "\nEmployees Sorted By ID!";
    }


    // MODULE 4: BINARY SEARCH

    void binarySearch()
    {
        int id, low = 0, high, mid;
        int comparisons = 0;

        sortEmployees();

        cout << "\nEnter Employee ID: ";
        cin >> id;

        high = count - 1;

        while(low <= high)
        {
            mid = (low + high) / 2;

            comparisons++;

            if(emp[mid].getID() == id)
            {
                cout << "\nEmployee Found!";
                emp[mid].display();

                cout << "\nBinary Search Comparisons: "
                     << comparisons;

                return;
            }

            else if(emp[mid].getID() < id)
            {
                low = mid + 1;
            }

            else
            {
                high = mid - 1;
            }
        }

        cout << "\nEmployee Not Found!";

        cout << "\nBinary Search Comparisons: "
             << comparisons;
    }


    // COMPARE LINEAR AND BINARY SEARCH

    void compareSearch()
    {
        int id, linearCount = 0;
        int binaryCount = 0;

        int low = 0, high, mid;
        bool found = false;

        cout << "\nEnter Employee ID: ";
        cin >> id;

        // Linear Search

        for(int i = 0; i < count; i++)
        {
            linearCount++;

            if(emp[i].getID() == id)
                break;
        }

        // Binary Search

        sortEmployees();

        low = 0;
        high = count - 1;

        while(low <= high)
        {
            mid = (low + high) / 2;

            binaryCount++;

            if(emp[mid].getID() == id)
            {
                found = true;
                break;
            }

            else if(emp[mid].getID() < id)
                low = mid + 1;

            else
                high = mid - 1;
        }

        cout << "\nLinear Search Comparisons: "
             << linearCount;

        cout << "\nBinary Search Comparisons: "
             << binaryCount;

        if(found)
            cout << "\nEmployee Found!";
        else
            cout << "\nEmployee Not Found!";
    }

};


// MAIN FUNCTION

int main()
{
    EmployeeManagement system;

    int choice;

    do
    {
        cout << "\n\n================================";
        cout << "\n   EMPLOYEE MANAGEMENT SYSTEM";
        cout << "\n================================";

        cout << "\n1. Add Employee";
        cout << "\n2. Update Employee";
        cout << "\n3. Delete Employee";
        cout << "\n4. Display All Employees";
        cout << "\n5. Department-wise Salary Report";
        cout << "\n6. Linear Search";
        cout << "\n7. Binary Search";
        cout << "\n8. Compare Linear and Binary Search";
        cout << "\n0. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                system.addEmployee();
                break;

            case 2:
                system.updateEmployee();
                break;

            case 3:
                system.deleteEmployee();
                break;

            case 4:
                system.displayEmployees();
                break;

            case 5:
                system.departmentReport();
                break;

            case 6:
                system.linearSearch();
                break;

            case 7:
                system.binarySearch();
                break;

            case 8:
                system.compareSearch();
                break;

            case 0:
                cout << "\nThank You!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while(choice != 0);

    return 0;
}