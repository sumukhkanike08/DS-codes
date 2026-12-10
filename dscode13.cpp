
#include <iostream>
using namespace std;

int main()
{
    int n, ch;
    int graph[10][10] = {0};
    string city[10];

    cout << "Enter number of locations: ";
    cin >> n;

    cout << "Enter location names:\n";
    for (int i = 0; i < n; i++)
        cin >> city[i];

    cout << "\nEnter road distances (0 if no road):\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];
    }

    do
    {
        cout << "\n\n--- Smart City Navigation ---";
        cout << "\n1. Display Graph";
        cout << "\n2. BFS Traversal";
        cout << "\n3. DFS Traversal";
        cout << "\n4. Dijkstra Shortest Path";
        cout << "\n5. Prim Minimum Spanning Tree";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        if (ch == 1)
        {
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                    cout << graph[i][j] << " ";
                cout << endl;
            }
        }

        // BFS
        else if (ch == 2)
        {
            int visited[10] = {0};
            int q[10], front = 0, rear = 0;

            int start;
            cout << "Enter starting location (0 to " << n - 1 << "): ";
            cin >> start;

            visited[start] = 1;
            q[rear++] = start;

            cout << "BFS: ";

            while (front < rear)
            {
                int v = q[front++];
                cout << city[v] << " ";

                for (int i = 0; i < n; i++)
                {
                    if (graph[v][i] > 0 && !visited[i])
                    {
                        visited[i] = 1;
                        q[rear++] = i;
                    }
                }
            }
        }

        // DFS
        else if (ch == 3)
        {
            int visited[10] = {0};
            int stack[10], top = -1;
            int start;

            cout << "Enter starting location (0 to " << n - 1 << "): ";
            cin >> start;

            stack[++top] = start;

            cout << "DFS: ";

            while (top != -1)
            {
                int v = stack[top--];

                if (!visited[v])
                {
                    visited[v] = 1;
                    cout << city[v] << " ";

                    for (int i = n - 1; i >= 0; i--)
                    {
                        if (graph[v][i] > 0 && !visited[i])
                            stack[++top] = i;
                    }
                }
            }
        }

        // Dijkstra
        else if (ch == 4)
        {
            int dist[10], visited[10] = {0};
            int start, end;

            cout << "Enter source and destination (0 to " << n - 1 << "): ";
            cin >> start >> end;

            for (int i = 0; i < n; i++)
                dist[i] = 99999;

            dist[start] = 0;

            for (int i = 0; i < n; i++)
            {
                int min = 99999, u = -1;

                for (int j = 0; j < n; j++)
                {
                    if (!visited[j] && dist[j] < min)
                    {
                        min = dist[j];
                        u = j;
                    }
                }

                if (u == -1)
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
                cout << "No path available!";
            else
                cout << "Shortest distance: " << dist[end];
        }

        // Prim's Algorithm
        else if (ch == 5)
        {
            int visited[10] = {0};
            int edges = 0, cost = 0;

            visited[0] = 1;

            cout << "Minimum Spanning Tree:\n";

            while (edges < n - 1)
            {
                int min = 99999, x = -1, y = -1;

                for (int i = 0; i < n; i++)
                {
                    if (visited[i])
                    {
                        for (int j = 0; j < n; j++)
                        {
                            if (!visited[j] && graph[i][j] > 0 &&
                                graph[i][j] < min)
                            {
                                min = graph[i][j];
                                x = i;
                                y = j;
                            }
                        }
                    }
                }

                if (x == -1)
                {
                    cout << "Graph is not connected!";
                    break;
                }

                cout << city[x] << " - " << city[y]
                     << " : " << min << endl;

                cost += min;
                visited[y] = 1;
                edges++;
            }

            if (edges == n - 1)
                cout << "Total minimum cost: " << cost;
        }

    } while (ch != 6);

    return 0;
}

