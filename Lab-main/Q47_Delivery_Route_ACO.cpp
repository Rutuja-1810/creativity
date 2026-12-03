
#include <bits/stdc++.h>
using namespace std;

const int N = 11;
const int ANTS = 20;
const int ITER = 100;

int dist[N][N] = {
    {0,12,10,19,8,15,14,20,11,17,13},
    {12,0,3,7,6,9,8,14,5,11,10},
    {10,3,0,6,9,8,12,11,7,13,9},
    {19,7,6,0,10,5,9,8,12,6,14},
    {8,6,9,10,0,7,5,13,4,9,8},
    {15,9,8,5,7,0,6,10,11,4,12},
    {14,8,12,9,5,6,0,7,9,10,6},
    {20,14,11,8,13,10,7,0,8,5,9},
    {11,5,7,12,4,11,9,8,0,6,7},
    {17,11,13,6,9,4,10,5,6,0,8},
    {13,10,9,14,8,12,6,9,7,8,0}
};

double pher[N][N];

int routeCost(vector<int> path) {
    int total = 0;

    for(int i = 0; i < N-1; i++)
        total += dist[path[i]][path[i+1]];

    total += dist[path[N-1]][0];

    return total;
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

    for(int t = 0; t < ITER; t++) {
        vector<vector<int>> routes;

        for(int a = 0; a < ANTS; a++) {
            vector<int> path = {0};
            bool visited[N] = {};
            visited[0] = true;

            while(path.size() < N) {
                int u = path.back();
                vector<double> prob(N, 0);
                double sum = 0;

                for(int j = 0; j < N; j++) {
                    if(!visited[j]) {
                        prob[j] =
                            pow(pher[u][j], alpha) *
                            pow(1.0/dist[u][j], beta);

                        sum += prob[j];
                    }
                }

                double r = (rand()%10000)/10000.0 * sum;
                int next = -1;

                for(int j = 0; j < N; j++) {
                    if(!visited[j]) {
                        r -= prob[j];

                        if(r <= 0) {
                            next = j;
                            break;
                        }
                    }
                }

                if(next == -1)
                    for(int j = 0; j < N; j++)
                        if(!visited[j]) {
                            next = j;
                            break;
                        }

                path.push_back(next);
                visited[next] = true;
            }

            int cost = routeCost(path);

            if(cost < bestCost) {
                bestCost = cost;
                bestPath = path;
            }

            routes.push_back(path);
        }

        // Pheromone evaporation
        for(int i = 0; i < N; i++)
            for(int j = 0; j < N; j++)
                pher[i][j] *= (1-rho);

        // Pheromone deposition
        for(auto path : routes) {
            int cost = routeCost(path);

            for(int i = 0; i < N; i++) {
                int u = path[i];
                int v = path[(i+1)%N];

                pher[u][v] += Q/cost;
                pher[v][u] += Q/cost;
            }
        }

        cout << "Iteration " << t+1
             << " Best Distance: " << bestCost << "\n";
    }

    cout << "\nOptimal Delivery Route:\n";

    for(int x : bestPath)
        cout << x << " -> ";

    cout << "0\nMinimum Distance: " << bestCost;

    return 0;
}
