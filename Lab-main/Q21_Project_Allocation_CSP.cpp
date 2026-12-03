#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 3;
const int S = 6;

string projects[N] = {
    "AI Project", "Web Project", "Data Project"
};

string students[S] = {
    "S1", "S2", "S3", "S4", "S5", "S6"
};

// Student skills
set<string> skills[S] = {
    {"Python"},
    {"ML"},
    {"HTML"},
    {"CSS"},
    {"Python"},
    {"SQL"}
};

// Project requirements
set<string> required[N] = {
    {"Python", "ML"},
    {"HTML", "CSS"},
    {"Python", "SQL"}
};

vector<pair<int, int>> groups;
int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    int a = groups[value].first;
    int b = groups[value].second;

    // Combine skills of both students
    set<string> combined = skills[a];

    combined.insert(skills[b].begin(),
                    skills[b].end());

    // Check required skills
    for (string skill : required[index])
    {
        if (!combined.count(skill))
            return false;
    }

    // Check whether students are already assigned
    for (int i = 0; i < index; i++)
    {
        int x = groups[assignment[i]].first;
        int y = groups[assignment[i]].second;

        if (a == x || a == y ||
            b == x || b == y)
            return false;
    }

    return true;
}

// 3. CSP using backtracking
bool solve(int index)
{
    if (index == N)
        return true;

    for (int value = 0; value < groups.size(); value++)
    {
        if (isSafe(index, value))
        {
            assignment[index] = value;

            if (solve(index + 1))
                return true;

            assignment[index] = -1;
        }
    }

    return false;
}

// 4. Display result
void display()
{
    cout << "--- Project Allocation ---\n";

    for (int i = 0; i < N; i++)
    {
        int a = groups[assignment[i]].first;
        int b = groups[assignment[i]].second;

        cout << projects[i] << " -> "
             << students[a] << ", "
             << students[b] << endl;
    }
}

// 5. Main function
int main()
{
    // Generate all possible student pairs
    for (int i = 0; i < S; i++)
    {
        for (int j = i + 1; j < S; j++)
            groups.push_back({i, j});
    }

    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid allocation!\n";

    return 0;
}