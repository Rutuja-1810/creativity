#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 7;

string nodes[N] = {
    "Reservoir", "Junction A", "Junction B",
    "Junction C", "Junction D",
    "Residential Area", "Junction E"
};

vector<int> graph[N] = {
    {1, 2},
    {0, 3},
    {0, 5},
    {1, 4},
    {3, 5},
    {2, 4},
    {}
};

// 2. Display path
int displayPath(int parent[], int goal)
{
    vector<int> path;

    for (int i = goal; i != -1; i = parent[i])
        path.push_back(i);

    reverse(path.begin(), path.end());

    cout << "Path: ";

    for (int i = 0; i < path.size(); i++)
    {
        cout << nodes[path[i]];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nNumber of edges: "
         << path.size() - 1 << endl;

    return path.size() - 1;
}

// 3. Display unreachable junctions
void unreachable(bool visited[])
{
    cout << "Unreachable junctions: ";

    bool found = false;

    for (int i = 0; i < N; i++)
    {
        if (!visited[i])
        {
            cout << nodes[i] << " ";
            found = true;
        }
    }

    if (!found)
        cout << "None";

    cout << endl;
}

// 4. BFS algorithm
void BFS(int start, int goal)
{
    bool visited[N] = {false};
    int parent[N];

    fill(parent, parent + N, -1);

    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "\nBFS Traversal: ";

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        cout << nodes[current] << " ";

        for (int next : graph[current])
        {
            if (!visited[next])
            {
                visited[next] = true;
                parent[next] = current;
                q.push(next);
            }
        }
    }

    cout << endl;

    if (visited[goal])
    {
        cout << "Water can reach target.\n";
        displayPath(parent, goal);
    }
    else
        cout << "Water cannot reach target.\n";

    unreachable(visited);
}

// 5. DFS supporting function
void dfsVisit(int current, bool visited[],
              int parent[])
{
    visited[current] = true;

    cout << nodes[current] << " ";

    for (int next : graph[current])
    {
        if (!visited[next])
        {
            parent[next] = current;
            dfsVisit(next, visited, parent);
        }
    }
}

// 6. DFS algorithm
void DFS(int start, int goal)
{
    bool visited[N] = {false};
    int parent[N];

    fill(parent, parent + N, -1);

    cout << "\nDFS Traversal: ";

    dfsVisit(start, visited, parent);

    cout << endl;

    if (visited[goal])
    {
        cout << "Water can reach target.\n";
        displayPath(parent, goal);
    }
    else
        cout << "Water cannot reach target.\n";

    unreachable(visited);
}

// 7. Main function
int main()
{
    int start = 0;
    int goal = 5;

    BFS(start, goal);
    DFS(start, goal);

    return 0;
}