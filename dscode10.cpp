
#include <iostream>
#include <queue>
using namespace std;

struct Node
{
    string name;
    Node *child[10];
    int count = 0;
    Node *left, *right;
};

Node *root = NULL;
Node *bst = NULL;

Node* create(string name)
{
    Node *p = new Node;
    p->name = name;
    p->count = 0;
    p->left = p->right = NULL;
    return p;
}

// Add folder
void addFolder()
{
    string parent, name;
    cout << "Enter parent folder and new folder: ";
    cin >> parent >> name;

    queue<Node*> q;
    q.push(root);

    while (!q.empty())
    {
        Node *p = q.front();
        q.pop();

        if (p->name == parent)
        {
            if (p->count < 10)
            {
                p->child[p->count++] = create(name);
                cout << "Folder created!";
            }
            return;
        }

        for (int i = 0; i < p->count; i++)
            q.push(p->child[i]);
    }

    cout << "Parent folder not found!";
}

// Display preorder
void preorder(Node *p)
{
    if (p == NULL) return;

    cout << p->name << " ";

    for (int i = 0; i < p->count; i++)
        preorder(p->child[i]);
}

// Add file to BST
void addFile(Node *&p, string name)
{
    if (p == NULL)
    {
        p = create(name);
        return;
    }

    if (name < p->name)
        addFile(p->left, name);
    else if (name > p->name)
        addFile(p->right, name);
    else
        cout << "File already exists!";
}

// Search file
void searchFile()
{
    string name;
    cout << "Enter file name: ";
    cin >> name;

    Node *p = bst;

    while (p != NULL)
    {
        if (p->name == name)
        {
            cout << "File found!";
            return;
        }

        if (name < p->name)
            p = p->left;
        else
            p = p->right;
    }

    cout << "File not found!";
}

// BST Inorder
void inorder(Node *p)
{
    if (p == NULL) return;

    inorder(p->left);
    cout << p->name << " ";
    inorder(p->right);
}

// BST Postorder
void postorder(Node *p)
{
    if (p == NULL) return;

    postorder(p->left);
    postorder(p->right);
    cout << p->name << " ";
}

// Main
int main()
{
    root = create("Root");

    int heap[100], size = 0;
    int ch, priority;
    string name;

    do
    {
        cout << "\n\n1. Create Folder";
        cout << "\n2. Display Folder (Preorder)";
        cout << "\n3. Add File";
        cout << "\n4. Search File";
        cout << "\n5. Display Files (Inorder)";
        cout << "\n6. Display Files (Postorder)";
        cout << "\n7. Add Priority Task";
        cout << "\n8. Execute Highest Priority Task";
        cout << "\n9. Level Order Traversal";
        cout << "\n10. Exit";

        cout << "\nEnter choice: ";
        cin >> ch;

        if (ch == 1)
            addFolder();

        else if (ch == 2)
            preorder(root);

        else if (ch == 3)
        {
            cout << "Enter file name: ";
            cin >> name;
            addFile(bst, name);
            cout << "File added!";
        }

        else if (ch == 4)
            searchFile();

        else if (ch == 5)
            inorder(bst);

        else if (ch == 6)
            postorder(bst);

        else if (ch == 7)
        {
            cout << "Enter task priority: ";
            cin >> priority;

            size++;
            int i = size;

            while (i > 1 && heap[i / 2] < priority)
            {
                heap[i] = heap[i / 2];
                i = i / 2;
            }

            heap[i] = priority;
            cout << "Task added!";
        }

        else if (ch == 8)
        {
            if (size == 0)
                cout << "No tasks available!";
            else
            {
                cout << "Highest priority: " << heap[1];

                heap[1] = heap[size];
                size--;

                int i = 1, child;

                while (2 * i <= size)
                {
                    child = 2 * i;

                    if (child + 1 <= size && heap[child + 1] > heap[child])
                        child++;

                    if (heap[i] >= heap[child])
                        break;

                    swap(heap[i], heap[child]);
                    i = child;
                }
            }
        }

        else if (ch == 9)
        {
            queue<Node*> q;
            q.push(root);

            while (!q.empty())
            {
                Node *p = q.front();
                q.pop();

                cout << p->name << " ";

                for (int i = 0; i < p->count; i++)
                    q.push(p->child[i]);
            }
        }

    } while (ch != 10);

    return 0;
}
