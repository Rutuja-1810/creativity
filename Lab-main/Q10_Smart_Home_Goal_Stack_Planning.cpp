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
    "Power_Available",
    "Lights_OFF",
    "AC_OFF",
    "Door_Locked",
    "Curtains_Closed"
};

vector<string> goals = {
    "Lights_ON",
    "AC_ON",
    "Door_Unlocked",
    "Curtains_Open"
};

map<string, Action> actions = {
    {
        "Lights_ON",
        {
            "Switch ON Lights",
            {"Power_Available", "Lights_OFF"},
            {"Lights_ON"},
            {"Lights_OFF"}
        }
    },
    {
        "AC_ON",
        {
            "Switch ON AC",
            {"Power_Available", "AC_OFF"},
            {"AC_ON"},
            {"AC_OFF"}
        }
    },
    {
        "Door_Unlocked",
        {
            "Unlock Main Door",
            {"Door_Locked"},
            {"Door_Unlocked"},
            {"Door_Locked"}
        }
    },
    {
        "Curtains_Open",
        {
            "Open Curtains",
            {"Curtains_Closed"},
            {"Curtains_Open"},
            {"Curtains_Closed"}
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