#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;

string nodes[N] = {
    "Pharmacy", "Reception", "Corridor",
    "Ward", "Lift", "Patient Room"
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
    int count = 0;

    fill(parent, parent + N, -1);

    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "\nBFS Traversal: ";

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        count++;
        cout << nodes[current] << " ";

        if (current == goal)
        {
            cout << endl;
            displayPath(parent, goal);
            return count;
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
    return count;
}

// 4. DFS supporting function
bool dfsVisit(int current, int goal,
              bool visited[], int parent[],
              int &count)
{
    visited[current] = true;
    count++;

    cout << nodes[current] << " ";

    if (current == goal)
        return true;

    for (int next : graph[current])
    {
        if (!visited[next])
        {
            parent[next] = current;

            if (dfsVisit(next, goal, visited,
                         parent, count))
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
    int count = 0;

    fill(parent, parent + N, -1);

    cout << "\nDFS Traversal: ";

    if (dfsVisit(start, goal, visited, parent, count))
    {
        cout << endl;
        displayPath(parent, goal);
    }
    else
        cout << "\nNo path found!\n";

    return count;
}

// 6. Main function
int main()
{
    int start = 0;
    int goal = 5;

    int bfsCount = BFS(start, goal);
    int dfsCount = DFS(start, goal);

    cout << "\n--- Comparison ---\n";
    cout << "BFS explored nodes: " << bfsCount << endl;
    cout << "DFS explored nodes: " << dfsCount << endl;

    if (bfsCount < dfsCount)
        cout << "BFS explored fewer nodes.\n";

    else if (dfsCount < bfsCount)
        cout << "DFS explored fewer nodes.\n";

    else
        cout << "Both explored equal nodes.\n";

    return 0;
}