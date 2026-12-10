
#include <iostream>
#include <queue>
using namespace std;

struct Candidate
{
    int id, skill, interview, total;
    string name;
    Candidate *left, *right;
};

Candidate* create(int id, string name, int skill, int interview)
{
    Candidate *p = new Candidate;
    p->id = id;
    p->name = name;
    p->skill = skill;
    p->interview = interview;
    p->total = skill + interview;
    p->left = p->right = NULL;
    return p;
}

// Add candidate
Candidate* add(Candidate *root, int id, string name, int s, int i)
{
    if (root == NULL)
        return create(id, name, s, i);

    if (id < root->id)
        root->left = add(root->left, id, name, s, i);
    else if (id > root->id)
        root->right = add(root->right, id, name, s, i);
    else
        cout << "Candidate ID already exists!";

    return root;
}

// Search candidate
Candidate* search(Candidate *root, int id)
{
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return search(root->left, id);

    return search(root->right, id);
}

// Inorder traversal
void inorder(Candidate *root)
{
    if (root == NULL) return;

    inorder(root->left);
    cout << root->id << " " << root->name
         << " Score: " << root->total << endl;
    inorder(root->right);
}

// Preorder traversal
void preorder(Candidate *root)
{
    if (root == NULL) return;

    cout << root->id << " " << root->name << endl;
    preorder(root->left);
    preorder(root->right);
}

// Postorder traversal
void postorder(Candidate *root)
{
    if (root == NULL) return;

    postorder(root->left);
    postorder(root->right);
    cout << root->id << " " << root->name << endl;
}

// Delete candidate
Candidate* deleteCandidate(Candidate *root, int id)
{
    if (root == NULL) return root;

    if (id < root->id)
        root->left = deleteCandidate(root->left, id);

    else if (id > root->id)
        root->right = deleteCandidate(root->right, id);

    else
    {
        if (root->left == NULL)
        {
            Candidate *p = root->right;
            delete root;
            return p;
        }

        else if (root->right == NULL)
        {
            Candidate *p = root->left;
            delete root;
            return p;
        }

        Candidate *p = root->right;

        while (p->left != NULL)
            p = p->left;

        root->id = p->id;
        root->name = p->name;
        root->skill = p->skill;
        root->interview = p->interview;
        root->total = p->total;

        root->right = deleteCandidate(root->right, p->id);
    }

    return root;
}

int main()
{
    Candidate *root = NULL;

    int heap[100], size = 0;
    int ch, id, s, i;
    string name;

    do
    {
        cout << "\n\n--- AI Job Recruitment System ---";
        cout << "\n1. Add Candidate";
        cout << "\n2. Search Candidate";
        cout << "\n3. Update Candidate";
        cout << "\n4. Delete Candidate";
        cout << "\n5. Inorder Report";
        cout << "\n6. Preorder Report";
        cout << "\n7. Postorder Report";
        cout << "\n8. Level Order Report";
        cout << "\n9. Rank Candidates (Max Heap)";
        cout << "\n10. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        if (ch == 1)
        {
            cout << "Enter ID, Name, Skill Score and Interview Score: ";
            cin >> id >> name >> s >> i;
            root = add(root, id, name, s, i);
        }

        else if (ch == 2)
        {
            cout << "Enter Candidate ID: ";
            cin >> id;

            Candidate *p = search(root, id);

            if (p != NULL)
                cout << "Name: " << p->name
                     << "\nTotal Score: " << p->total;
            else
                cout << "Candidate not found!";
        }

        else if (ch == 3)
        {
            cout << "Enter Candidate ID: ";
            cin >> id;

            Candidate *p = search(root, id);

            if (p != NULL)
            {
                cout << "Enter new Name, Skill Score and Interview Score: ";
                cin >> p->name >> p->skill >> p->interview;
                p->total = p->skill + p->interview;
                cout << "Updated successfully!";
            }
            else
                cout << "Candidate not found!";
        }

        else if (ch == 4)
        {
            cout << "Enter Candidate ID: ";
            cin >> id;

            if (search(root, id) != NULL)
            {
                root = deleteCandidate(root, id);
                cout << "Candidate deleted!";
            }
            else
                cout << "Candidate not found!";
        }

        else if (ch == 5)
            inorder(root);

        else if (ch == 6)
            preorder(root);

        else if (ch == 7)
            postorder(root);

        else if (ch == 8)
        {
            if (root == NULL)
                cout << "No candidates available!";
            else
            {
                queue<Candidate*> q;
                q.push(root);

                while (!q.empty())
                {
                    Candidate *p = q.front();
                    q.pop();

                    cout << p->id << " " << p->name
                         << " Score: " << p->total << endl;

                    if (p->left != NULL)
                        q.push(p->left);

                    if (p->right != NULL)
                        q.push(p->right);
                }
            }
        }

        else if (ch == 9)
        {
            Candidate *p;
            queue<Candidate*> q;

            if (root != NULL)
                q.push(root);

            size = 0;

            while (!q.empty())
            {
                p = q.front();
                q.pop();

                size++;
                heap[size] = p->total;
                int j = size;

                while (j > 1 && heap[j] > heap[j / 2])
                {
                    swap(heap[j], heap[j / 2]);
                    j = j / 2;
                }

                if (p->left != NULL)
                    q.push(p->left);

                if (p->right != NULL)
                    q.push(p->right);
            }

            cout << "Candidate scores in ranking order:\n";

            while (size > 0)
            {
                cout << heap[1] << " ";

                heap[1] = heap[size];
                size--;

                int j = 1;

                while (2 * j <= size)
                {
                    int k = 2 * j;

                    if (k + 1 <= size && heap[k + 1] > heap[k])
                        k++;

                    if (heap[j] >= heap[k])
                        break;

                    swap(heap[j], heap[k]);
                    j = k;
                }
            }
        }

    } while (ch != 10);

    return 0;
}
