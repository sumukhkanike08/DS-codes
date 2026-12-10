
#include <iostream>
#include <queue>
using namespace std;

struct Product
{
    int id, quantity;
    string name;
    Product *left, *right;
};

Product* create(int id, string name, int q)
{
    Product *p = new Product;
    p->id = id;
    p->name = name;
    p->quantity = q;
    p->left = p->right = NULL;
    return p;
}

// Insert product
Product* insert(Product *root, int id, string name, int q)
{
    if (root == NULL)
        return create(id, name, q);

    if (id < root->id)
        root->left = insert(root->left, id, name, q);
    else if (id > root->id)
        root->right = insert(root->right, id, name, q);
    else
        cout << "Product ID already exists!";

    return root;
}

// Search product
Product* search(Product *root, int id)
{
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return search(root->left, id);

    return search(root->right, id);
}

// Inorder traversal
void inorder(Product *root)
{
    if (root == NULL) return;

    inorder(root->left);
    cout << root->id << " " << root->name
         << " Quantity: " << root->quantity << endl;
    inorder(root->right);
}

// Preorder traversal
void preorder(Product *root)
{
    if (root == NULL) return;

    cout << root->id << " " << root->name << endl;
    preorder(root->left);
    preorder(root->right);
}

// Postorder traversal
void postorder(Product *root)
{
    if (root == NULL) return;

    postorder(root->left);
    postorder(root->right);
    cout << root->id << " " << root->name << endl;
}

int main()
{
    Product *root = NULL;

    int heap[100], size = 0;
    int ch, id, q, priority;
    string name;

    do
    {
        cout << "\n\n--- Warehouse Inventory System ---";
        cout << "\n1. Add Product";
        cout << "\n2. Search Product";
        cout << "\n3. Inorder Report";
        cout << "\n4. Preorder Report";
        cout << "\n5. Postorder Report";
        cout << "\n6. Level Order Report";
        cout << "\n7. Add Restocking Request";
        cout << "\n8. Process Urgent Request";
        cout << "\n9. Exit";

        cout << "\nEnter choice: ";
        cin >> ch;

        if (ch == 1)
        {
            cout << "Enter Product ID, Name and Quantity: ";
            cin >> id >> name >> q;

            if (search(root, id) != NULL)
                cout << "Product ID already exists!";
            else
                root = insert(root, id, name, q);
        }

        else if (ch == 2)
        {
            cout << "Enter Product ID: ";
            cin >> id;

            Product *p = search(root, id);

            if (p != NULL)
                cout << "Name: " << p->name
                     << "\nQuantity: " << p->quantity;
            else
                cout << "Product not found!";
        }

        else if (ch == 3)
            inorder(root);

        else if (ch == 4)
            preorder(root);

        else if (ch == 5)
            postorder(root);

        else if (ch == 6)
        {
            if (root == NULL)
                cout << "No products available!";
            else
            {
                queue<Product*> qu;
                qu.push(root);

                while (!qu.empty())
                {
                    Product *p = qu.front();
                    qu.pop();

                    cout << p->id << " " << p->name
                         << " Quantity: " << p->quantity << endl;

                    if (p->left != NULL)
                        qu.push(p->left);

                    if (p->right != NULL)
                        qu.push(p->right);
                }
            }
        }

        else if (ch == 7)
        {
            if (size == 99)
                cout << "Heap is full!";
            else
            {
                cout << "Enter restocking priority: ";
                cin >> priority;

                size++;
                int i = size;

                while (i > 1 && heap[i / 2] < priority)
                {
                    heap[i] = heap[i / 2];
                    i = i / 2;
                }

                heap[i] = priority;
                cout << "Restocking request added!";
            }
        }

        else if (ch == 8)
        {
            if (size == 0)
                cout << "No restocking requests!";
            else
            {
                cout << "Urgent priority: " << heap[1];

                heap[1] = heap[size];
                size--;

                int i = 1;

                while (2 * i <= size)
                {
                    int k = 2 * i;

                    if (k + 1 <= size && heap[k + 1] > heap[k])
                        k++;

                    if (heap[i] >= heap[k])
                        break;

                    swap(heap[i], heap[k]);
                    i = k;
                }
            }
        }

    } while (ch != 9);

    return 0;
}
