
#include <bits/stdc++.h>
using namespace std;

const int N = 10;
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

int cost(vector<int> r) {
    int total = 0;
    for(int i = 0; i < (int)r.size()-1; i++) {
        int w = graph[r[i]][r[i+1]];
        if(w == 0) return 10000;
        total += w;
    }
    return total;
}

int main() {
    srand(time(0));

    const int POP = 30;
    vector<vector<int>> population(POP);

    // Initial population
    for(auto &r : population) {
        r = {0,1,2,3,4,5,6,7,8,9};
        random_shuffle(r.begin()+1, r.end()-1);
    }

    vector<int> best;
    int bestCost = INT_MAX;

    for(int gen = 0; gen < 100; gen++) {
        sort(population.begin(), population.end(),
             [](auto a, auto b) {
                 return cost(a) < cost(b);
             });

        if(cost(population[0]) < bestCost) {
            best = population[0];
            bestCost = cost(best);
        }

        vector<vector<int>> next = population;

        while(next.size() < POP) {
            auto child = population[rand()%10];

            // Mutation: swap two intermediate routers
            int a = 1 + rand()%8;
            int b = 1 + rand()%8;
            swap(child[a], child[b]);

            next.push_back(child);
        }

        population = next;
    }

    cout << "Best Route: ";
    for(int x : best) cout << x << " ";

    cout << "\nMinimum Routing Cost: " << bestCost;
    return 0;
}
