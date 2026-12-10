
#include <iostream>
#include <string>
#include <queue>
using namespace std;

int main()
{
    int n, choice, start, end;

    cout << "Enter number of delivery locations: ";
    cin >> n;

    string location[10];
    int graph[10][10];

    cout << "\nEnter location names:\n";
    for (int i = 0; i < n; i++)
        cin >> location[i];

    cout << "\nEnter delivery costs (0 if no road):\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];
    }

    do
    {
        cout << "\n--- COURIER ROUTE OPTIMIZATION ---";
        cout << "\n1. Display Locations";
        cout << "\n2. BFS Traversal";
        cout << "\n3. DFS Traversal";
        cout << "\n4. Shortest Route (Dijkstra)";
        cout << "\n5. Minimum Cost Network (Prim)";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "\nDelivery Locations:\n";
            for (int i = 0; i < n; i++)
                cout << i << " - " << location[i] << endl;
            break;

        case 2:
        {
            cout << "Enter starting location index: ";
            cin >> start;

            int visited[10] = {0};
            queue<int> q;

            visited[start] = 1;
            q.push(start);

            cout << "BFS: ";

            while (!q.empty())
            {
                int u = q.front();
                q.pop();

                cout << location[u] << " ";

                for (int v = 0; v < n; v++)
                {
                    if (graph[u][v] > 0 && !visited[v])
                    {
                        visited[v] = 1;
                        q.push(v);
                    }
                }
            }

            cout << endl;
            break;
        }

        case 3:
        {
            cout << "Enter starting location index: ";
            cin >> start;

            int visited[10] = {0};
            int stack[10], top = -1;

            stack[++top] = start;

            cout << "DFS: ";

            while (top != -1)
            {
                int u = stack[top--];

                if (!visited[u])
                {
                    visited[u] = 1;
                    cout << location[u] << " ";

                    for (int v = n - 1; v >= 0; v--)
                    {
                        if (graph[u][v] > 0 && !visited[v])
                            stack[++top] = v;
                    }
                }
            }

            cout << endl;
            break;
        }

        case 4:
        {
            cout << "Enter source and destination index: ";
            cin >> start >> end;

            int dist[10], visited[10] = {0};

            for (int i = 0; i < n; i++)
                dist[i] = 99999;

            dist[start] = 0;

            for (int i = 0; i < n; i++)
            {
                int u = -1;

                for (int j = 0; j < n; j++)
                {
                    if (!visited[j] && (u == -1 || dist[j] < dist[u]))
                        u = j;
                }

                if (u == -1 || dist[u] == 99999)
                    break;

                visited[u] = 1;

                for (int v = 0; v < n; v++)
                {
                    if (graph[u][v] > 0 && !visited[v] &&
                        dist[u] + graph[u][v] < dist[v])
                    {
                        dist[v] = dist[u] + graph[u][v];
                    }
                }
            }

            if (dist[end] == 99999)
                cout << "No delivery route available.\n";
            else
                cout << "Minimum delivery cost: " << dist[end] << endl;

            break;
        }

        case 5:
        {
            int key[10], parent[10], selected[10] = {0};
            int total = 0;

            for (int i = 0; i < n; i++)
            {
                key[i] = 99999;
                parent[i] = -1;
            }

            key[0] = 0;

            for (int i = 0; i < n; i++)
            {
                int u = -1;

                for (int j = 0; j < n; j++)
                {
                    if (!selected[j] && (u == -1 || key[j] < key[u]))
                        u = j;
                }

                if (u == -1 || key[u] == 99999)
                    break;

                selected[u] = 1;

                if (parent[u] != -1)
                {
                    cout << location[parent[u]] << " - "
                         << location[u] << " : "
                         << graph[u][parent[u]] << endl;

                    total += graph[u][parent[u]];
                }

                for (int v = 0; v < n; v++)
                {
                    if (graph[u][v] > 0 && !selected[v] &&
                        graph[u][v] < key[v])
                    {
                        key[v] = graph[u][v];
                        parent[v] = u;
                    }
                }
            }

            cout << "Total minimum network cost: " << total << endl;
            break;
        }

        case 6:
            cout << "Exiting program...";
            break;

        default:
            cout << "Invalid choice!";
        }

    } while (choice != 6);

    return 0;
}
