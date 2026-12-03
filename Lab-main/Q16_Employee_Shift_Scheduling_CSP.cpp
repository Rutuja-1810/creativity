#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 6;
const int M = 3;

string employees[N] = {
    "E1", "E2", "E3", "E4", "E5", "E6"
};

string shifts[M] = {
    "Morning", "Afternoon", "Night"
};

// 1 means employee is available
int available[N][M] = {
    {1, 1, 0},
    {1, 0, 1},
    {0, 1, 1},
    {1, 1, 0},
    {0, 1, 1},
    {1, 0, 1}
};

int minimumStaff[M] = {2, 2, 2};

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    // Check employee availability
    if (available[index][value] == 0)
        return false;

    return true;
}

// Check minimum staffing requirement
bool checkStaff()
{
    int count[M] = {0};

    for (int i = 0; i < N; i++)
        count[assignment[i]]++;

    for (int i = 0; i < M; i++)
    {
        if (count[i] < minimumStaff[i])
            return false;
    }

    return true;
}

// 3. CSP using backtracking
bool solve(int index)
{
    if (index == N)
        return checkStaff();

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
    cout << "--- Employee Shift Schedule ---\n";

    int count[M] = {0};

    for (int i = 0; i < N; i++)
    {
        cout << employees[i] << " -> "
             << shifts[assignment[i]] << endl;

        count[assignment[i]]++;
    }

    cout << "\n--- Shift Staffing ---\n";

    for (int i = 0; i < M; i++)
    {
        cout << shifts[i] << ": "
             << count[i] << " employees\n";
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid schedule!\n";

    return 0;
}