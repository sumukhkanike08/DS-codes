
#include <iostream>
using namespace std;

int q[100], front = 0, rear = -1;
int vip[100], count = 0;
int cancelled[100], top = -1;

// Recursive Menu Navigation
void menu()
{
    int ch;
    cout << "\n1. Food Menu\n2. Drinks\n3. Desserts\n4. Back\n";
    cout << "Enter Choice: ";
    cin >> ch;

    if (ch == 4)
        return;

    if (ch >= 1 && ch <= 3)
        cout << "Menu Selected!\n";
    else
        cout << "Invalid Choice!\n";

    menu();
}

int main()
{
    int ch, id, i;

    do
    {
        cout << "\n--- RESTAURANT ORDER SYSTEM ---\n";
        cout << "1. Add Order\n2. Process Order\n";
        cout << "3. Add VIP Order\n4. Process VIP Order\n";
        cout << "5. Cancel Order\n6. View Cancelled Orders\n";
        cout << "7. Menu Navigation\n8. Exit\n";
        cout << "Enter Choice: ";
        cin >> ch;

        switch (ch)
        {
            case 1:
                cout << "Enter Order ID: ";
                cin >> id;
                q[++rear] = id;
                cout << "Order Added!\n";
                break;

            case 2:
                if (front <= rear)
                {
                    cout << "Order Processed: " << q[front++] << "\n";
                }
                else
                    cout << "No Orders Available!\n";
                break;

            case 3:
                cout << "Enter VIP Order ID: ";
                cin >> id;
                vip[count++] = id;
                cout << "VIP Order Added!\n";
                break;

            case 4:
                if (count > 0)
                {
                    cout << "VIP Order Processed: " << vip[0] << "\n";

                    for (i = 0; i < count - 1; i++)
                        vip[i] = vip[i + 1];

                    count--;
                }
                else
                    cout << "No VIP Orders!\n";
                break;

            case 5:
                cout << "Enter Cancelled Order ID: ";
                cin >> id;
                cancelled[++top] = id;
                cout << "Order Cancelled!\n";
                break;

            case 6:
                if (top == -1)
                    cout << "No Cancelled Orders!\n";
                else
                {
                    cout << "Cancelled Order History:\n";
                    for (i = top; i >= 0; i--)
                        cout << cancelled[i] << "\n";
                }
                break;

            case 7:
                menu();
                break;

            case 8:
                cout << "Thank You!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (ch != 8);

    return 0;
}
