
#include <iostream>
using namespace std;

struct Student
{
    int roll;
    string name, dept;
    string courses[10];
    int count = 0;
    Student *next;
};

Student *head = NULL;

int main()
{
    int ch, r;
    string n, d, c;

    do
    {
        cout << "\n\n1. Register Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Enroll Course";
        cout << "\n6. Withdraw Course";
        cout << "\n7. Delete Student";
        cout << "\n8. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        if (ch == 1)
        {
            cout << "Enter Roll, Name and Department: ";
            cin >> r >> n >> d;

            Student *p = head;
            while (p != NULL && p->roll != r)
                p = p->next;

            if (p != NULL)
                cout << "Roll number already exists!";
            else
            {
                Student *p = new Student;
                p->roll = r;
                p->name = n;
                p->dept = d;
                p->count = 0;
                p->next = head;
                head = p;

                cout << "Student registered!";
            }
        }

        else if (ch == 2)
        {
            Student *p = head;

            while (p != NULL)
            {
                cout << "\nRoll: " << p->roll;
                cout << "\nName: " << p->name;
                cout << "\nDepartment: " << p->dept;
                cout << "\nCourses: ";

                for (int i = 0; i < p->count; i++)
                    cout << p->courses[i] << " ";

                cout << endl;
                p = p->next;
            }
        }

        else if (ch == 3 || ch == 4 || ch == 5 || ch == 6)
        {
            cout << "Enter Roll Number: ";
            cin >> r;

            Student *p = head;

            while (p != NULL && p->roll != r)
                p = p->next;

            if (p == NULL)
                cout << "Student not found!";

            else if (ch == 3)
                cout << "Name: " << p->name
                     << "\nDepartment: " << p->dept;

            else if (ch == 4)
            {
                cout << "Enter new Name and Department: ";
                cin >> p->name >> p->dept;
                cout << "Updated successfully!";
            }

            else if (ch == 5)
            {
                if (p->count < 10)
                {
                    cout << "Enter Course Name: ";
                    cin >> c;
                    p->courses[p->count] = c;
                    p->count++;
                    cout << "Course enrolled!";
                }
                else
                    cout << "Course limit reached!";
            }

            else if (ch == 6)
            {
                cout << "Enter Course Name: ";
                cin >> c;

                int i;
                for (i = 0; i < p->count; i++)
                {
                    if (p->courses[i] == c)
                        break;
                }

                if (i == p->count)
                    cout << "Course not found!";
                else
                {
                    for (int j = i; j < p->count - 1; j++)
                        p->courses[j] = p->courses[j + 1];

                    p->count--;
                    cout << "Course withdrawn!";
                }
            }
        }

        else if (ch == 7)
        {
            cout << "Enter Roll Number: ";
            cin >> r;

            Student *p = head, *prev = NULL;

            while (p != NULL && p->roll != r)
            {
                prev = p;
                p = p->next;
            }

            if (p == NULL)
                cout << "Student not found!";
            else
            {
                if (prev == NULL)
                    head = p->next;
                else
                    prev->next = p->next;

                delete p;
                cout << "Student deleted!";
            }
        }

    } while (ch != 8);

    return 0;
}
