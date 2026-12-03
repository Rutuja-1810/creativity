
#include <bits/stdc++.h>
using namespace std;

struct Chromosome {
    double lr;
    int layers, neurons, batch;
    double fitness;
};

double evaluate(Chromosome c) {
    // Demonstration validation score
    double error = abs(c.lr - 0.01) * 10
                 + abs(c.layers - 2) * 0.1
                 + abs(c.neurons - 64) * 0.002
                 + abs(c.batch - 32) * 0.001;

    return 1.0 / (1.0 + error);
}

int main() {
    srand(time(0));

    const int POP = 20;
    vector<Chromosome> pop(POP);

    // Initialize population
    for(auto &c : pop) {
        c.lr = 0.001 + (rand()%100)/10000.0;
        c.layers = 1 + rand()%5;
        c.neurons = 16 + rand()%113;
        c.batch = 16 + rand()%113;
        c.fitness = evaluate(c);
    }

    for(int gen = 0; gen < 50; gen++) {
        sort(pop.begin(), pop.end(),
             [](auto a, auto b) {
                 return a.fitness > b.fitness;
             });

        vector<Chromosome> next = pop;

        while(next.size() < POP) {
            Chromosome child = pop[rand()%10];
            Chromosome p = pop[rand()%10];

            // Crossover
            child.lr = p.lr;
            child.neurons = p.neurons;

            // Mutation
            child.layers = 1 + rand()%5;
            child.batch = 16 + rand()%113;

            child.fitness = evaluate(child);
            next.push_back(child);
        }

        pop = next;
    }

    sort(pop.begin(), pop.end(),
         [](auto a, auto b) {
             return a.fitness > b.fitness;
         });

    auto b = pop[0];

    cout << "Best Hyperparameters\n";
    cout << "Learning Rate: " << b.lr;
    cout << "\nHidden Layers: " << b.layers;
    cout << "\nNeurons: " << b.neurons;
    cout << "\nBatch Size: " << b.batch;
    cout << "\nFitness: " << b.fitness;

    return 0;
}
