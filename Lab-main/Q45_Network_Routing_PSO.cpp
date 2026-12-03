
#include <bits/stdc++.h>
using namespace std;

const int N = 10, P = 20;

int graph[N][N] = {
    {0,4,3,0,0,0,0,0,0,0},
    {4,0,2,5,0,0,0,0,0,0},
    {3,2,0,3,4,0,0,0,0,0},
    {0,5,3,0,2,6,0,0,0,0},
    {0,0,4,2,0,3,5,0,0,0},
    {0,0,0,6,3,0,2,4,0,0},
    {0,0,0,0,5,2,0,3,4,0},
    {0,0,0,0,0,4,3,0,2,5},
    {0,0,0,0,0,0,4,2,0,3},
    {0,0,0,0,0,0,0,5,3,0}
};

using Path = vector<int>;

bool valid(Path p) {
    if(p.empty() || p[0] != 0 || p.back() != 9)
        return false;

    set<int> seen;

    for(int x : p) {
        if(x < 0 || x >= N || seen.count(x))
            return false;
        seen.insert(x);
    }

    for(int i = 0; i+1 < (int)p.size(); i++)
        if(graph[p[i]][p[i+1]] == 0)
            return false;

    return true;
}

int cost(Path p) {
    if(!valid(p)) return 100000;

    int total = 0;

    for(int i = 0; i+1 < (int)p.size(); i++)
        total += graph[p[i]][p[i+1]];

    return total;
}

bool dfs(int u, Path &path, bool visited[]) {
    if(u == 9) return true;

    for(int v = 0; v < N; v++) {
        if(graph[u][v] && !visited[v]) {
            visited[v] = true;
            path.push_back(v);

            if(dfs(v, path, visited))
                return true;

            path.pop_back();
            visited[v] = false;
        }
    }

    return false;
}

Path randomPath() {
    Path path = {0};
    bool visited[N] = {};

    visited[0] = true;
    dfs(0, path, visited);

    return path;
}

int main() {
    srand(time(0));

    Path swarm[P], best[P];
    int pBest[P], gBest = 0;

    // Initialize valid paths
    for(int i = 0; i < P; i++) {
        swarm[i] = randomPath();
        best[i] = swarm[i];
        pBest[i] = cost(swarm[i]);

        if(pBest[i] < pBest[gBest])
            gBest = i;
    }

    // Discrete PSO-inspired path optimization
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {

            // Move towards global best path
            Path candidate = swarm[i];

            if(rand()%2)
                candidate = best[gBest];

            // Random path exploration
            if(rand()%2)
                candidate = randomPath();

            if(valid(candidate) &&
               cost(candidate) < pBest[i]) {
                swarm[i] = candidate;
                best[i] = candidate;
                pBest[i] = cost(candidate);
            }

            if(pBest[i] < pBest[gBest])
                gBest = i;
        }
    }

    cout << "Best Network Path: ";

    for(int x : best[gBest])
        cout << x << " ";

    cout << "\nMinimum Routing Cost: "
         << pBest[gBest];

    return 0;
}
