
#include <iostream>
#include <string>
using namespace std;

struct Patient
{
    int id, age;
    string name, disease;
    Patient *next;
};

Patient *head = NULL;
Patient *hashTable[10] = {NULL};

// Register Patient
void addPatient()
{
    Patient *p = new Patient;

    cout << "Enter Patient ID: ";
    cin >> p->id;

    cout << "Enter Name, Age and Disease: ";
    cin >> p->name >> p->age >> p->disease;

    p->next = head;
    head = p;

    int index = p->id % 10;
    p->next = hashTable[index];
    hashTable[index] = p;

    cout << "Patient Registered!\n";
}

// Display Patients
void display()
{
    Patient *temp = head;

    while (temp != NULL)
    {
        cout << "\nID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nAge: " << temp->age;
        cout << "\nDisease: " << temp->disease << "\n";

        temp = temp->next;
    }
}

// Search Patient using Hash Table
void search()
{
    int id;
    cout << "Enter Patient ID: ";
    cin >> id;

    int index = id % 10;
    Patient *temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "Patient Found!\n";
            cout << "Name: " << temp->name;
            cout << "\nAge: " << temp->age;
            cout << "\nDisease: " << temp->disease << "\n";
            return;
        }
        temp = temp->next;
    }

    cout << "Patient Not Found!\n";
}

// Update Patient
void update()
{
    int id;
    cout << "Enter Patient ID: ";
    cin >> id;

    int index = id % 10;
    Patient *temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "Enter New Name, Age and Disease: ";
            cin >> temp->name >> temp->age >> temp->disease;
            cout << "Patient Updated!\n";
            return;
        }
        temp = temp->next;
    }

    cout << "Patient Not Found!\n";
}

// Discharge Patient
void discharge()
{
    int id;
    cout << "Enter Patient ID: ";
    cin >> id;

    Patient *temp = head, *prev = NULL;

    while (temp != NULL && temp->id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Patient Not Found!\n";
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    int index = id % 10;
    Patient *h = hashTable[index], *old = NULL;

    while (h != NULL && h->id != id)
    {
        old = h;
        h = h->next;
    }

    if (old == NULL)
        hashTable[index] = h->next;
    else
        old->next = h->next;

    delete temp;
    cout << "Patient Discharged!\n";
}

int main()
{
    int ch;

    do
    {
        cout << "\n--- HOSPITAL PATIENT SYSTEM ---\n";
        cout << "1. Register Patient\n";
        cout << "2. Display Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Update Patient\n";
        cout << "5. Discharge Patient\n";
        cout << "6. Exit\n";

        cout << "Enter Choice: ";
        cin >> ch;

        switch (ch)
        {
            case 1: addPatient(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: update(); break;
            case 5: discharge(); break;
            case 6: cout << "Thank You!\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (ch != 6);

    return 0;
}
