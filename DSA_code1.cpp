
#include <iostream>
#include <string>
using namespace std;

struct Book
{
    int id;
    string title;
    string author;
    string department;
    int available;
};

Book b[100];
int n = 0;

// Insert Book
void insertBook()
{
    cout << "\nEnter Book ID: ";
    cin >> b[n].id;

    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, b[n].title);

    cout << "Enter Author Name: ";
    getline(cin, b[n].author);

    cout << "Enter Department: ";
    getline(cin, b[n].department);

    cout << "Enter Available Copies: ";
    cin >> b[n].available;

    n++;

    cout << "\nBook Added Successfully!\n";
}

// Display All Books
void displayBooks()
{
    if (n == 0)
    {
        cout << "\nNo Books Available!\n";
        return;
    }

    cout << "\n--- Library Book Records ---\n";

    for (int i = 0; i < n; i++)
    {
        cout << "\nBook ID: " << b[i].id;
        cout << "\nTitle: " << b[i].title;
        cout << "\nAuthor: " << b[i].author;
        cout << "\nDepartment: " << b[i].department;
        cout << "\nAvailable Copies: " << b[i].available;
        cout << "\n----------------------\n";
    }
}

// Search Book
void searchBook()
{
    int id, found = 0;

    cout << "\nEnter Book ID to Search: ";
    cin >> id;

    for (int i = 0; i < n; i++)
    {
        if (b[i].id == id)
        {
            cout << "\nBook Found!";
            cout << "\nTitle: " << b[i].title;
            cout << "\nAuthor: " << b[i].author;
            cout << "\nDepartment: " << b[i].department;
            cout << "\nAvailable Copies: " << b[i].available;
            found = 1;
            break;
        }
    }

    if (found == 0)
        cout << "\nBook Not Found!\n";
}

// Delete Book
void deleteBook()
{
    int id, found = 0;

    cout << "\nEnter Book ID to Delete: ";
    cin >> id;

    for (int i = 0; i < n; i++)
    {
        if (b[i].id == id)
        {
            for (int j = i; j < n - 1; j++)
            {
                b[j] = b[j + 1];
            }

            n--;
            found = 1;

            cout << "\nBook Deleted Successfully!\n";
            break;
        }
    }

    if (found == 0)
        cout << "\nBook Not Found!\n";
}

// Sort Books by ID
void sortBooks()
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (b[j].id > b[j + 1].id)
            {
                Book temp = b[j];
                b[j] = b[j + 1];
                b[j + 1] = temp;
            }
        }
    }

    cout << "\nBooks Sorted by Book ID!\n";
    displayBooks();
}

// Department-wise Display
void departmentBooks()
{
    string dept;
    int found = 0;

    cin.ignore();

    cout << "\nEnter Department Name: ";
    getline(cin, dept);

    for (int i = 0; i < n; i++)
    {
        if (b[i].department == dept)
        {
            cout << "\nBook ID: " << b[i].id;
            cout << "\nTitle: " << b[i].title;
            cout << "\nAuthor: " << b[i].author;
            cout << "\nAvailable Copies: " << b[i].available;
            cout << "\n----------------------\n";

            found = 1;
        }
    }

    if (found == 0)
        cout << "\nNo Books Found in This Department!\n";
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n\n===== SMART LIBRARY MANAGEMENT SYSTEM =====";
        cout << "\n1. Insert Book";
        cout << "\n2. Display All Books";
        cout << "\n3. Search Book";
        cout << "\n4. Delete Book";
        cout << "\n5. Sort Books by ID";
        cout << "\n6. Department-wise Books";
        cout << "\n7. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                insertBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                deleteBook();
                break;

            case 5:
                sortBooks();
                break;

            case 6:
                departmentBooks();
                break;

            case 7:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
