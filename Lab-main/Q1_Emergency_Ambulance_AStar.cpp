#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;

char nodes[N] = {'S', 'A', 'B', 'C', 'D', 'G'};

// Adjacency matrix (0 means no edge)
int graph[N][N] = {
    {0, 2, 4, 0, 0, 0},
    {2, 0, 1, 3, 0, 0},
    {4, 1, 0, 0, 2, 0},
    {0, 3, 0, 0, 0, 4},
    {0, 0, 2, 0, 0, 3},
    {0, 0, 0, 4, 3, 0}
};

// Heuristic values
int h[N] = {7, 6, 5, 3, 2, 0};

// 2. Display OPEN and CLOSED lists
void display(int g[], bool closed[])
{
    cout << "OPEN: ";

    for (int i = 0; i < N; i++)
    {
        if (!closed[i] && g[i] != INT_MAX)
        {
            cout << nodes[i]
                 << "(f=" << g[i] + h[i] << ") ";
        }
    }

    cout << "\nCLOSED: ";

    for (int i = 0; i < N; i++)
    {
        if (closed[i])
            cout << nodes[i] << " ";
    }

    cout << "\n\n";
}

// 3. A* Search Algorithm
void aStar(int start, int goal)
{
    int g[N], parent[N];
    bool closed[N] = {false};

    // Initialize arrays
    for (int i = 0; i < N; i++)
    {
        g[i] = INT_MAX;
        parent[i] = -1;
    }

    g[start] = 0;
    int iteration = 1;

    while (true)
    {
        int current = -1;
        int minF = INT_MAX;

        // Select node having minimum f = g + h
        for (int i = 0; i < N; i++)
        {
            if (!closed[i] && g[i] != INT_MAX)
            {
                int f = g[i] + h[i];

                if (f < minF)
                {
                    minF = f;
                    current = i;
                }
            }
        }

        // Check whether path exists
        if (current == -1)
        {
            cout << "No path found!";
            return;
        }

        // Move current node to CLOSED list
        closed[current] = true;

        cout << "Iteration " << iteration++ << endl;
        cout << "Selected Node: "
             << nodes[current] << endl;

        // Check goal condition
        if (current == goal)
        {
            display(g, closed);
            break;
        }

        // Explore neighbouring nodes
        for (int i = 0; i < N; i++)
        {
            if (graph[current][i] > 0)
            {
                int newG = g[current]
                           + graph[current][i];

                if (newG < g[i])
                {
                    g[i] = newG;
                    parent[i] = current;

                    // Reopen if a better path is found
                    closed[i] = false;
                }
            }
        }

        display(g, closed);
    }

    // 4. Construct final path
    vector<int> path;

    for (int i = goal; i != -1; i = parent[i])
    {
        path.push_back(i);
    }

    reverse(path.begin(), path.end());

    cout << "Optimal Ambulance Path: ";

    for (int i = 0; i < path.size(); i++)
    {
        cout << nodes[path[i]];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nMinimum Travel Time: "
         << g[goal] << " minutes\n";
}

// 5. Main function
int main()
{
    int start = 0;
    int goal = 5;

    aStar(start, goal);

    return 0;
}