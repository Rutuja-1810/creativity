#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 7;
const int M = 4;

char states[N] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G'
};

string colors[M] = {
    "Red", "Green", "Blue", "Yellow"
};

// Adjacency matrix
int graph[N][N] = {
    {0, 1, 1, 0, 0, 0, 0},
    {1, 0, 1, 1, 1, 0, 0},
    {1, 1, 0, 0, 1, 0, 0},
    {0, 1, 0, 0, 1, 1, 0},
    {0, 1, 1, 1, 0, 1, 1},
    {0, 0, 0, 1, 1, 0, 1},
    {0, 0, 0, 0, 1, 1, 0}
};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    for (int i = 0; i < index; i++)
    {
        // Adjacent states cannot have same color
        if (graph[index][i] == 1 &&
            assignment[i] == value)
            return false;
    }

    return true;
}

// 3. CSP using backtracking
bool solve(int index)
{
    if (index == N)
        return true;

    for (int value = 0; value < M; value++)
    {
        if (isSafe(index, value))
        {
            assignment[index] = value;

            if (solve(index + 1))
                return true;

            // Backtracking
            assignment[index] = -1;
        }
    }

    return false;
}

// 4. Display result
void display()
{
    cout << "--- Map Coloring ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << "State " << states[i]
             << " -> " << colors[assignment[i]]
             << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid coloring!\n";

    return 0;
}