#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 5;

string tasks[N] = {
    "Book Venue",
    "Confirm Speakers",
    "Send Invitations",
    "Install Equipment",
    "Final Preparation"
};

// Directed graph of ordering constraints
vector<int> graph[N] = {
    {3},       // Venue before equipment
    {2},       // Speakers before invitations
    {4},       // Invitations before preparation
    {4},       // Equipment before preparation
    {}
};

// 2. Partial Order Planning
void partialOrderPlanning()
{
    int indegree[N] = {0};

    // Calculate indegree
    for (int i = 0; i < N; i++)
    {
        for (int next : graph[i])
            indegree[next]++;
    }

    queue<int> q;
    vector<int> plan;

    // Independent tasks
    for (int i = 0; i < N; i++)
    {
        if (indegree[i] == 0)
            q.push(i);
    }

    // Topological sorting
    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        plan.push_back(current);

        for (int next : graph[current])
        {
            indegree[next]--;

            if (indegree[next] == 0)
                q.push(next);
        }
    }

    // Check whether valid plan exists
    if (plan.size() != N)
    {
        cout << "No valid plan exists!\n";
        return;
    }

    // 3. Display ordering constraints
    cout << "--- Ordering Constraints ---\n";

    for (int i = 0; i < N; i++)
    {
        for (int next : graph[i])
            cout << tasks[i] << " -> "
                 << tasks[next] << endl;
    }

    // 4. Display execution plan
    cout << "\n--- Valid Execution Plan ---\n";

    for (int i = 0; i < plan.size(); i++)
        cout << i + 1 << ". "
             << tasks[plan[i]] << endl;

    cout << "\nPlanning Successful!\n";
}

// 5. Main function
int main()
{
    partialOrderPlanning();

    return 0;
}