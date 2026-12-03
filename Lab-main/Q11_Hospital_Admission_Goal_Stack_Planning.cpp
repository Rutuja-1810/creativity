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
    "Patient_Arrived",
    "Doctor_Available",
    "Bed_Available"
};

vector<string> goals = {
    "Admission_Confirmed"
};

map<string, Action> actions = {
    {
        "Registered",
        {
            "Patient Registration",
            {"Patient_Arrived"},
            {"Registered"},
            {}
        }
    },
    {
        "Examined",
        {
            "Medical Examination",
            {"Registered", "Doctor_Available"},
            {"Examined"},
            {}
        }
    },
    {
        "Bed_Allocated",
        {
            "Allocate Bed",
            {"Examined", "Bed_Available"},
            {"Bed_Allocated"},
            {"Bed_Available"}
        }
    },
    {
        "Admission_Confirmed",
        {
            "Confirm Admission",
            {"Registered", "Examined", "Bed_Allocated"},
            {"Admission_Confirmed"},
            {}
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
    for (int i = (int)goals.size()-1; i >= 0; i--)
        st.push({goals[i], false});

    while (!st.empty())
    {
        string current = st.top().first;
        bool isAction = st.top().second;

        st.pop();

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

            st.push({current, true});

            // Push preconditions
            for (int i = (int)a.preconditions.size()-1;
                 i >= 0; i--)
            {
                st.push({a.preconditions[i], false});
            }
        }
        else
        {
            Action a = actions[current];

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