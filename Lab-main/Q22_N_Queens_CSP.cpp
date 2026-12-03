#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 4;
const int M = N;

int assignment[N];

// 2. Check constraints
bool isSafe(int index, int value)
{
    for (int i = 0; i < index; i++)
    {
        // Check same column
        if (assignment[i] == value)
            return false;

        // Check same diagonal
        if (abs(i - index) ==
            abs(assignment[i] - value))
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

            assignment[index] = -1;
        }
    }

    return false;
}

// 4. Display result
void display()
{
    cout << "--- N-Queens Solution ---\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (assignment[i] == j)
                cout << "Q ";
            else
                cout << ". ";
        }

        cout << endl;
    }
}

// 5. Main function
int main()
{
    fill(assignment, assignment + N, -1);

    if (solve(0))
        display();
    else
        cout << "No valid solution!\n";

    return 0;
}       