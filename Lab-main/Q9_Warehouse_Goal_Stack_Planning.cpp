#include <bits/stdc++.h>
using namespace std;

// 1. Action structure
struct Action
{
    string name;
    vector<string> preconditions;
    vector<string> addList;
    vector<string> deleteList;
};

// 2. Problem-specific data
set<string> state = {
    "At_Storage_A",
    "Package_At_A"
};

vector<string> goals = {
    "Package_Loaded"
};

map<string, Action> actions = {
    {
        "Holding_Package",
        {
            "Collect Package",
            {"At_Storage_A", "Package_At_A"},
            {"Holding_Package"},
            {"Package_At_A"}
        }
    },
    {
        "At_Loading_Area",
        {
            "Move to Loading Area",
            {"At_Storage_A", "Holding_Package"},
            {"At_Loading_Area"},
            {"At_Storage_A"}
        }
    },
    {
        "Package_Loaded",
        {
            "Load Package on Vehicle",
            {"At_Loading_Area", "Holding_Package"},
            {"Package_Loaded"},
            {"Holding_Package"}
        }
    }
};

// 3. Check whether condition is satisfied
bool satisfied(string condition)
{
    return state.count(condition) > 0;
}

// 4. Execute an action
void executeAction(Action a)
{
    for (string condition : a.deleteList)
        state.erase(condition);

    for (string condition : a.addList)
        state.insert(condition);
}

// 5. Goal Stack Planning algorithm
void goalStackPlanning()
{
    stack<pair<string, bool>> st;
    vector<string> plan;

    // false = goal, true = action
    for (int i = (int)goals.size() - 1; i >= 0; i--)
        st.push({goals[i], false});

    while (!st.empty())
    {
        string current = st.top().first;
        bool isAction = st.top().second;

        st.pop();

        // If stack contains a goal
        if (!isAction)
        {
            if (satisfied(current))
                continue;

            if (actions.count(current) == 0)
            {
                cout << "Goal cannot be achieved!\n";
                return;
            }

            Action a = actions[current];

            // Push action
            st.push({current, true});

            // Push preconditions
            for (int i = (int)a.preconditions.size()-1;
                 i >= 0; i--)
            {
                st.push({a.preconditions[i], false});
            }
        }

        // If stack contains an action
        else
        {
            Action a = actions[current];

            // Check all preconditions
            for (string condition : a.preconditions)
            {
                if (!satisfied(condition))
                {
                    cout << "Precondition failed!\n";
                    return;
                }
            }

            executeAction(a);
            plan.push_back(a.name);

            cout << "Executing: " << a.name << endl;
        }
    }

    // Verify final goals
    for (string goal : goals)
    {
        if (!satisfied(goal))
        {
            cout << "Goal not achieved!\n";
            return;
        }
    }

    // 6. Display final plan
    cout << "\n--- Final Plan ---\n";

    for (int i = 0; i < plan.size(); i++)
        cout << i + 1 << ". " << plan[i] << endl;

    cout << "\nGoal Achieved Successfully!\n";
}

// 7. Main function
int main()
{
    goalStackPlanning();

    return 0;
}