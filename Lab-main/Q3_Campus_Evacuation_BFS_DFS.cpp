#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;

string nodes[N] = {
    "Building", "Library", "Lab",
    "Canteen", "Ground", "Safe Point"
};

vector<int> graph[N] = {
    {1, 2},
    {0, 3},
    {0, 5},
    {1, 4},
    {3, 5},
    {2, 4}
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

// 3. BFS algorithm
int BFS(int start, int goal)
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

        if (current == goal)
        {
            cout << endl;
            return displayPath(parent, goal);
        }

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

    cout << "\nNo path found!\n";
    return -1;
}

// 4. DFS supporting function
bool dfsVisit(int current, int goal,
              bool visited[], int parent[])
{
    visited[current] = true;

    cout << nodes[current] << " ";

    if (current == goal)
        return true;

    for (int next : graph[current])
    {
        if (!visited[next])
        {
            parent[next] = current;

            if (dfsVisit(next, goal, visited, parent))
                return true;
        }
    }

    return false;
}

// 5. DFS algorithm
int DFS(int start, int goal)
{
    bool visited[N] = {false};
    int parent[N];

    fill(parent, parent + N, -1);

    cout << "\nDFS Traversal: ";

    if (dfsVisit(start, goal, visited, parent))
    {
        cout << endl;
        return displayPath(parent, goal);
    }

    cout << "\nNo path found!\n";
    return -1;
}

// 6. Main function
int main()
{
    int start = 0;
    int goal = 5;

    int bfsLength = BFS(start, goal);
    int dfsLength = DFS(start, goal);

    cout << "\n--- Comparison ---\n";
    cout << "BFS edges: " << bfsLength << endl;
    cout << "DFS edges: " << dfsLength << endl;

    if (bfsLength != -1)
        cout << "BFS guarantees shortest path "
             << "in an unweighted graph.\n";

    return 0;
}