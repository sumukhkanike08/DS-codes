
#include <iostream>
using namespace std;

struct Product
{
    int id;
    string name;
    float price;
    int quantity;
    Product *next;
};

Product *head = NULL;
Product *hashTable[10] = {NULL};

// Add product
void addProduct(int id, string name, float price, int quantity)
{
    Product *p = new Product;
    p->id = id;
    p->name = name;
    p->price = price;
    p->quantity = quantity;
    p->next = head;
    head = p;

    int index = id % 10;
    p->next = hashTable[index];
    hashTable[index] = p;

    cout << "Product added successfully!\n";
}

// Display products
void displayProducts()
{
    Product *temp = head;

    if (temp == NULL)
    {
        cout << "No products available.\n";
        return;
    }

    while (temp != NULL)
    {
        cout << "\nID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nPrice: " << temp->price;
        cout << "\nQuantity: " << temp->quantity << endl;
        temp = temp->next;
    }
}

// Search product using Hash Table
void searchProduct(int id)
{
    int index = id % 10;
    Product *temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "\nProduct Found!";
            cout << "\nName: " << temp->name;
            cout << "\nPrice: " << temp->price;
            cout << "\nQuantity: " << temp->quantity << endl;
            return;
        }
        temp = temp->next;
    }

    cout << "Product not found!\n";
}

// Update product
void updateProduct(int id)
{
    int index = id % 10;
    Product *temp = hashTable[index];

    while (temp != NULL)
    {
        if (temp->id == id)
        {
            cout << "Enter new name, price and quantity: ";
            cin >> temp->name >> temp->price >> temp->quantity;
            cout << "Product updated successfully!\n";
            return;
        }
        temp = temp->next;
    }

    cout << "Product not found!\n";
}

// Delete product
void deleteProduct(int id)
{
    Product *temp = head;
    Product *prev = NULL;

    while (temp != NULL && temp->id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        cout << "Product not found!\n";
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    int index = id % 10;
    Product *h = hashTable[index];
    Product *hp = NULL;

    while (h != NULL && h != temp)
    {
        hp = h;
        h = h->next;
    }

    if (hp == NULL)
        hashTable[index] = h->next;
    else
        hp->next = h->next;

    delete temp;
    cout << "Product deleted successfully!\n";
}

int main()
{
    int choice, id, quantity;
    string name;
    float price;

    do
    {
        cout << "\n\n--- E-Commerce Product System ---";
        cout << "\n1. Add Product";
        cout << "\n2. Display Products";
        cout << "\n3. Search Product";
        cout << "\n4. Update Product";
        cout << "\n5. Delete Product";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter ID, Name, Price and Quantity: ";
            cin >> id >> name >> price >> quantity;
            addProduct(id, name, price, quantity);
            break;

        case 2:
            displayProducts();
            break;

        case 3:
            cout << "Enter Product ID: ";
            cin >> id;
            searchProduct(id);
            break;

        case 4:
            cout << "Enter Product ID: ";
            cin >> id;
            updateProduct(id);
            break;

        case 5:
            cout << "Enter Product ID: ";
            cin >> id;
            deleteProduct(id);
            break;

        case 6:
            cout << "Exiting program...";
            break;

        default:
            cout << "Invalid choice!";
        }

    } while (choice != 6);

    return 0;
}
