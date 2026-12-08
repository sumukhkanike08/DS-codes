
#include <iostream>
#include <string>
using namespace std;

struct Student
{
    int roll;
    string name;
    string program;
    float marks;
};

Student s[100];
int n = 0;

// Add Student
void addStudent()
{
    cout << "Enter Roll Number: ";
    cin >> s[n].roll;

    cout << "Enter Name: ";
    cin >> s[n].name;

    cout << "Enter Program: ";
    cin >> s[n].program;

    cout << "Enter Marks: ";
    cin >> s[n].marks;

    n++;
    cout << "Student Added Successfully!\n";
}

// Display Students
void displayStudents()
{
    if (n == 0)
    {
        cout << "No Records Found!\n";
        return;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "\nRoll Number: " << s[i].roll;
        cout << "\nName: " << s[i].name;
        cout << "\nProgram: " << s[i].program;
        cout << "\nMarks: " << s[i].marks << "\n";
    }
}

// Search Student
void searchStudent()
{
    int roll;
    cout << "Enter Roll Number to Search: ";
    cin >> roll;

    for (int i = 0; i < n; i++)
    {
        if (s[i].roll == roll)
        {
            cout << "Student Found!\n";
            cout << "Name: " << s[i].name << "\n";
            cout << "Program: " << s[i].program << "\n";
            cout << "Marks: " << s[i].marks << "\n";
            return;
        }
    }

    cout << "Student Not Found!\n";
}

// Update Student
void updateStudent()
{
    int roll;
    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    for (int i = 0; i < n; i++)
    {
        if (s[i].roll == roll)
        {
            cout << "Enter New Name: ";
            cin >> s[i].name;

            cout << "Enter New Program: ";
            cin >> s[i].program;

            cout << "Enter New Marks: ";
            cin >> s[i].marks;

            cout << "Record Updated Successfully!\n";
            return;
        }
    }

    cout << "Student Not Found!\n";
}

// Delete Student
void deleteStudent()
{
    int roll;
    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    for (int i = 0; i < n; i++)
    {
        if (s[i].roll == roll)
        {
            for (int j = i; j < n - 1; j++)
            {
                s[j] = s[j + 1];
            }

            n--;
            cout << "Record Deleted Successfully!\n";
            return;
        }
    }

    cout << "Student Not Found!\n";
}

// Sort by Roll Number
void sortByRoll()
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (s[j].roll > s[j + 1].roll)
            {
                swap(s[j], s[j + 1]);
            }
        }
    }

    cout << "Sorted by Roll Number!\n";
    displayStudents();
}

// Sort by Name
void sortByName()
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (s[j].name > s[j + 1].name)
            {
                swap(s[j], s[j + 1]);
            }
        }
    }

    cout << "Sorted by Name!\n";
    displayStudents();
}

// Sort by Marks (Merit List)
void sortByMarks()
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (s[j].marks < s[j + 1].marks)
            {
                swap(s[j], s[j + 1]);
            }
        }
    }

    cout << "Merit List (Highest Marks First):\n";
    displayStudents();
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Sort by Roll Number\n";
        cout << "7. Sort by Name\n";
        cout << "8. Generate Merit List\n";
        cout << "9. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                sortByRoll();
                break;

            case 7:
                sortByName();
                break;

            case 8:
                sortByMarks();
                break;

            case 9:
                cout << "Thank You!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 9);

    return 0;
}
