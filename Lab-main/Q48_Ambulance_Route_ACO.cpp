
#include <bits/stdc++.h>
using namespace std;

const int N = 8;
const int ANTS = 20;

int road[N][N] = {
    {0,4,3,0,0,0,0,0},
    {4,0,2,5,0,0,0,0},
    {3,2,0,3,4,0,0,0},
    {0,5,3,0,2,6,0,0},
    {0,0,4,2,0,3,5,0},
    {0,0,0,6,3,0,2,4},
    {0,0,0,0,5,2,0,3},
    {0,0,0,0,0,4,3,0}
};

double pher[N][N];

int pathCost(vector<int> path) {
    int total = 0;

    for(int i = 0; i+1 < path.size(); i++)
        total += road[path[i]][path[i+1]];

    return total;
}

bool findPath(int u, vector<int>& path,
              bool visited[]) {
    if(u == 7) return true;

    for(int v = 0; v < N; v++) {
        if(road[u][v] > 0 && !visited[v]) {
            visited[v] = true;
            path.push_back(v);

            if(findPath(v,path,visited))
                return true;

            path.pop_back();
            visited[v] = false;
        }
    }

    return false;
}

int main() {
    srand(time(0));

    double alpha = 1, beta = 2;
    double rho = 0.5, Q = 100;

    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            pher[i][j] = 1;

    vector<int> bestPath;
    int bestCost = INT_MAX;

    for(int t = 0; t < 100; t++) {
        vector<vector<int>> paths;

        for(int a = 0; a < ANTS; a++) {
            vector<int> path = {0};
            bool visited[N] = {};
            visited[0] = true;

            while(path.back() != 7) {
                int u = path.back();
                vector<double> prob(N,0);
                double sum = 0;

                for(int v = 0; v < N; v++) {
                    if(road[u][v] && !visited[v]) {
                        prob[v] = pow(pher[u][v],alpha)
                            * pow(1.0/road[u][v],beta);
                        sum += prob[v];
                    }
                }

                if(sum == 0) break;

                double r = (rand()%10000)/10000.0*sum;
                int next = -1;

                for(int v = 0; v < N; v++) {
                    r -= prob[v];

                    if(prob[v] > 0 && r <= 0) {
                        next = v;
                        break;
                    }
                }

                if(next == -1)
                    for(int v = 0; v < N; v++)
                        if(prob[v] > 0) {
                            next = v;
                            break;
                        }

                path.push_back(next);
                visited[next] = true;
            }

            if(path.back() == 7) {
                int cost = pathCost(path);

                paths.push_back(path);

                if(cost < bestCost) {
                    bestCost = cost;
                    bestPath = path;
                }
            }
        }

        // Evaporation
        for(int i = 0; i < N; i++)
            for(int j = 0; j < N; j++)
                pher[i][j] *= (1-rho);

        // Deposition
        for(auto path : paths) {
            int cost = pathCost(path);

            for(int i = 0; i+1 < path.size(); i++) {
                int u = path[i], v = path[i+1];
                pher[u][v] += Q/cost;
                pher[v][u] += Q/cost;
            }
        }
    }

    if(bestPath.empty()) {
        cout << "No route found";
        return 0;
    }

    cout << "Best Ambulance Route:\n";

    for(int x : bestPath)
        cout << x << " -> ";

    cout << "\nMinimum Travelling Time: "
         << bestCost << " minutes";

    return 0;
}
