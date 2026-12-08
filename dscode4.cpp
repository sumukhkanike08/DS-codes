
#include <iostream>
#include <string>
using namespace std;

int q[100], front = 0, rear = -1;
string resolved[100];
int top = -1;

// Recursive IVR
void IVR()
{
    int ch;
    cout << "\n1. Billing\n2. Technical Support\n3. General Enquiry\n4. Back\n";
    cout << "Enter Choice: ";
    cin >> ch;

    if (ch == 4)
        return;

    if (ch >= 1 && ch <= 3)
        cout << "Your request is selected!\n";
    else
        cout << "Invalid Choice!\n";

    IVR();
}

int main()
{
    int ch, id, priority, i;

    // Priority Queue
    int pq[100], pr[100], count = 0;

    do
    {
        cout << "\n--- CUSTOMER SERVICE SYSTEM ---\n";
        cout << "1. Add Call\n2. Process Call\n";
        cout << "3. Add Urgent Request\n4. Process Urgent Request\n";
        cout << "5. View Recent History\n6. IVR Menu\n7. Exit\n";
        cout << "Enter Choice: ";
        cin >> ch;

        switch (ch)
        {
            case 1:
                cout << "Enter Customer ID: ";
                cin >> id;
                q[++rear] = id;
                cout << "Call Added to Queue!\n";
                break;

            case 2:
                if (front <= rear)
                {
                    id = q[front++];
                    cout << "Call Processed: " << id << "\n";
                    resolved[++top] = to_string(id);
                }
                else
                    cout << "No Calls Waiting!\n";
                break;

            case 3:
                cout << "Enter Customer ID and Priority (1=High): ";
                cin >> id >> priority;
                pq[count] = id;
                pr[count] = priority;
                count++;
                cout << "Urgent Request Added!\n";
                break;

            case 4:
                if (count > 0)
                {
                    for (i = 0; i < count - 1; i++)
                    {
                        for (int j = 0; j < count - i - 1; j++)
                        {
                            if (pr[j] > pr[j + 1])
                            {
                                swap(pr[j], pr[j + 1]);
                                swap(pq[j], pq[j + 1]);
                            }
                        }
                    }

                    id = pq[0];
                    cout << "Urgent Request Processed: " << id << "\n";
                    resolved[++top] = to_string(id);

                    for (i = 0; i < count - 1; i++)
                    {
                        pq[i] = pq[i + 1];
                        pr[i] = pr[i + 1];
                    }
                    count--;
                }
                else
                    cout << "No Urgent Requests!\n";
                break;

            case 5:
                if (top == -1)
                    cout << "No History Available!\n";
                else
                {
                    cout << "Recently Resolved Requests:\n";
                    for (i = top; i >= 0; i--)
                        cout << resolved[i] << "\n";
                }
                break;

            case 6:
                IVR();
                break;

            case 7:
                cout << "Thank You!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (ch != 7);

    return 0;
}
