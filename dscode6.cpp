
#include <iostream>
using namespace std;

int q[100], front = 0, rear = -1;
int priority[100], count = 0;
int history[100], top = -1;

int main()
{
    int ch, token, type, i;

    do
    {
        cout << "\n--- BANK TOKEN MANAGEMENT SYSTEM ---\n";
        cout << "1. Generate Token\n";
        cout << "2. Serve Normal Customer\n";
        cout << "3. Generate Priority Token\n";
        cout << "4. Serve Priority Customer\n";
        cout << "5. View Served History\n";
        cout << "6. Exit\n";

        cout << "Enter Choice: ";
        cin >> ch;

        switch (ch)
        {
            case 1:
                cout << "Enter Token Number: ";
                cin >> token;
                q[++rear] = token;
                cout << "Token Generated!\n";
                break;

            case 2:
                if (front <= rear)
                {
                    token = q[front++];
                    cout << "Serving Customer: " << token << "\n";
                    history[++top] = token;
                }
                else
                    cout << "No Normal Customers!\n";
                break;

            case 3:
                cout << "Enter Token Number: ";
                cin >> token;
                priority[count++] = token;
                cout << "Priority Token Generated!\n";
                break;

            case 4:
                if (count > 0)
                {
                    token = priority[0];
                    cout << "Serving Priority Customer: " << token << "\n";
                    history[++top] = token;

                    for (i = 0; i < count - 1; i++)
                        priority[i] = priority[i + 1];

                    count--;
                }
                else
                    cout << "No Priority Customers!\n";
                break;

            case 5:
                if (top == -1)
                    cout << "No History Available!\n";
                else
                {
                    cout << "Recently Served Customers:\n";
                    for (i = top; i >= 0; i--)
                        cout << history[i] << "\n";
                }
                break;

            case 6:
                cout << "Thank You!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (ch != 6);

    return 0;
}
