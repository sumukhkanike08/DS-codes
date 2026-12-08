
#include <iostream>
#include <string>
using namespace std;

struct Product
{
    int id, quantity;
    string name, category, expiry;
    float price;
};

int main()
{
    Product p[100], temp;
    int n = 0, ch, id, i, j;
    string name;

    do
    {
        cout << "\n--- GROCERY INVENTORY SYSTEM ---\n";
        cout << "1.Add  2.Display  3.Search\n";
        cout << "4.Update  5.Delete  6.Sort Price\n";
        cout << "7.Sort Quantity  8.Sort Expiry  9.Exit\n";
        cout << "Enter Choice: ";
        cin >> ch;

        switch (ch)
        {
            case 1:
                cout << "Enter ID, Name, Category, Price, Quantity, Expiry:\n";
                cin >> p[n].id >> p[n].name >> p[n].category
                    >> p[n].price >> p[n].quantity >> p[n].expiry;
                n++;
                break;

            case 2:
                for (i = 0; i < n; i++)
                {
                    cout << "\n" << p[i].id << " " << p[i].name
                         << " " << p[i].category << " "
                         << p[i].price << " " << p[i].quantity
                         << " " << p[i].expiry << "\n";
                }
                break;

            case 3:
                cout << "Enter ID or Name: ";
                cin >> id;
                for (i = 0; i < n; i++)
                {
                    if (p[i].id == id)
                    {
                        cout << p[i].name << " " << p[i].category
                             << " " << p[i].price << " "
                             << p[i].quantity << " " << p[i].expiry;
                        break;
                    }
                }
                if (i == n)
                    cout << "Product Not Found!";
                break;

            case 4:
                cout << "Enter ID to Update: ";
                cin >> id;
                for (i = 0; i < n; i++)
                {
                    if (p[i].id == id)
                    {
                        cout << "Enter New Name, Category, Price, Quantity, Expiry:\n";
                        cin >> p[i].name >> p[i].category
                            >> p[i].price >> p[i].quantity >> p[i].expiry;
                        break;
                    }
                }
                if (i == n)
                    cout << "Product Not Found!";
                break;

            case 5:
                cout << "Enter ID to Delete: ";
                cin >> id;
                for (i = 0; i < n; i++)
                {
                    if (p[i].id == id)
                    {
                        for (j = i; j < n - 1; j++)
                            p[j] = p[j + 1];
                        n--;
                        break;
                    }
                }
                if (i == n)
                    cout << "Product Not Found!";
                break;

            case 6:
            case 7:
            case 8:
                for (i = 0; i < n - 1; i++)
                {
                    for (j = 0; j < n - i - 1; j++)
                    {
                        if ((ch == 6 && p[j].price > p[j+1].price) ||
                            (ch == 7 && p[j].quantity > p[j+1].quantity) ||
                            (ch == 8 && p[j].expiry > p[j+1].expiry))
                        {
                            temp = p[j];
                            p[j] = p[j+1];
                            p[j+1] = temp;
                        }
                    }
                }
                cout << "Products Sorted!\n";
                for (i = 0; i < n; i++)
                    cout << p[i].id << " " << p[i].name << " "
                         << p[i].price << " " << p[i].quantity
                         << " " << p[i].expiry << "\n";
                break;

            case 9:
                cout << "Thank You!";
                break;

            default:
                cout << "Invalid Choice!";
        }

    } while (ch != 9);

    return 0;
}
