
#include <bits/stdc++.h>
using namespace std;

const int N = 9;
const int ANTS = 20;
const int ITER = 100;

int dist[N][N] = {
    {0,10,15,20,12,18,14,16,11},
    {10,0,8,12,9,15,11,13,7},
    {15,8,0,10,6,12,9,14,8},
    {20,12,10,0,7,9,13,11,15},
    {12,9,6,7,0,8,10,12,5},
    {18,15,12,9,8,0,7,10,11},
    {14,11,9,13,10,7,0,6,9},
    {16,13,14,11,12,10,6,0,8},
    {11,7,8,15,5,11,9,8,0}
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

    // Initialize pheromone
    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++)
            pher[i][j] = 1;

    vector<int> bestPath;
    int bestCost = INT_MAX;

    for(int t = 0; t < ITER; t++) {
        vector<vector<int>> routes;

        // Ant tour construction
        for(int a = 0; a < ANTS; a++) {
            vector<int> path = {0};
            bool visited[N] = {};
            visited[0] = true;

            while(path.size() < N) {
                int u = path.back();

                vector<double> prob(N,0);
                double sum = 0;

                for(int j = 0; j < N; j++) {
                    if(!visited[j]) {
                        prob[j] =
                            pow(pher[u][j],alpha) *
                            pow(1.0/dist[u][j],beta);

                        sum += prob[j];
                    }
                }

                double r = (rand()%10000)/10000.0*sum;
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

            int c = routeCost(path);
            routes.push_back(path);

            if(c < bestCost) {
                bestCost = c;
                bestPath = path;
            }
        }

        // Evaporation
        for(int i = 0; i < N; i++)
            for(int j = 0; j < N; j++)
                pher[i][j] *= (1-rho);

        // Deposition
        for(auto path : routes) {
            int c = routeCost(path);

            for(int i = 0; i < N; i++) {
                int u = path[i];
                int v = path[(i+1)%N];

                pher[u][v] += Q/c;
                pher[v][u] += Q/c;
            }
        }
    }

    cout << "Optimized Tourist Itinerary:\n";

    for(int x : bestPath)
        cout << x << " -> ";

    cout << "0 (Hotel)\n";
    cout << "Minimum Distance: " << bestCost;

    return 0;
}
