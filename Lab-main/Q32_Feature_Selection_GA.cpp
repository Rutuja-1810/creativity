
#include <bits/stdc++.h>
using namespace std;

const int N = 20;
const int POP = 20;

double score[N] = {
    0.9,0.8,0.7,0.2,0.1,
    0.85,0.3,0.75,0.4,0.2,
    0.95,0.6,0.1,0.8,0.3,
    0.7,0.2,0.9,0.4,0.1
};

double fitness(vector<int> c) {
    double total = 0;
    int count = 0;

    for(int i = 0; i < N; i++) {
        if(c[i] == 1) {
            total += score[i];
            count++;
        }
    }

    if(count == 0) return 0;

    return total / count - 0.01 * count;
}

int main() {
    srand(time(0));

    vector<vector<int>> pop(POP, vector<int>(N));

    // Initialize population
    for(auto &c : pop)
        for(int &x : c) x = rand()%2;

    vector<int> best;
    
    for(int gen = 0; gen < 100; gen++) {
        sort(pop.begin(), pop.end(),
             [](auto a, auto b) {
                 return fitness(a) > fitness(b);
             });

        best = pop[0];

        vector<vector<int>> next = pop;

        while(next.size() < POP) {
            auto child = pop[rand()%10];

            // Crossover
            auto p = pop[rand()%10];
            int point = rand()%N;

            for(int i = point; i < N; i++)
                child[i] = p[i];

            // Mutation
            int pos = rand()%N;
            child[pos] = 1 - child[pos];

            next.push_back(child);
        }

        pop = next;
    }

    cout << "Selected Features:\n";
    for(int i = 0; i < N; i++)
        if(best[i]) cout << i+1 << " ";

    cout << "\nFitness: " << fitness(best);
    return 0;
}
