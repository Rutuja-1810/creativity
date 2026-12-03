#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 30;
const int M = 10;
const int POP = 50;
const int GEN = 200;

using Chromosome = vector<int>;

vector<Chromosome> population;

int demand[N];
int energy[N];

int capacity[M] = {
    40, 45, 50, 40, 45,
    50, 40, 45, 50, 45
};

int battery[M] = {
    60, 65, 70, 60, 65,
    70, 60, 65, 70, 65
};

// Energy efficiency multiplier
double efficiency[M] = {
    1.0, 0.9, 0.8, 1.1, 0.9,
    0.8, 1.0, 0.9, 0.8, 1.0
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int load[M] = {0};
    double used[M] = {0};

    double totalEnergy = 0;
    double penalty = 0;

    for (int i = 0; i < N; i++)
    {
        int v = c[i];

        load[v] += demand[i];
        used[v] += energy[i] * efficiency[v];
    }

    for (int v = 0; v < M; v++)
    {
        totalEnergy += used[v];

        // Carrying capacity constraint
        if (load[v] > capacity[v])
            penalty += 1000 *
                       (load[v] - capacity[v]);

        // Battery capacity constraint
        if (used[v] > battery[v])
            penalty += 1000 *
                       (used[v] - battery[v]);
    }

    return totalEnergy + penalty;
}

// 3. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome c(N);

        for (int j = 0; j < N; j++)
            c[j] = rng() % M;

        population.push_back(c);
    }
}

// 4. Tournament selection
Chromosome selection()
{
    Chromosome a = population[rng() % POP];
    Chromosome b = population[rng() % POP];

    return fitness(a) < fitness(b) ? a : b;
}

// 5. One-point crossover
Chromosome crossover(Chromosome p1,
                     Chromosome p2)
{
    Chromosome child(N);

    int point = rng() % N;

    for (int i = 0; i < N; i++)
    {
        if (i < point)
            child[i] = p1[i];
        else
            child[i] = p2[i];
    }

    return child;
}

// 6. Mutation
void mutation(Chromosome &c)
{
    if (rng() % 100 < 20)
    {
        int index = rng() % N;

        c[index] = rng() % M;
    }
}

// 7. Genetic Algorithm
Chromosome geneticAlgorithm()
{
    initializePopulation();

    Chromosome best = population[0];

    for (int gen = 0; gen < GEN; gen++)
    {
        for (Chromosome c : population)
        {
            if (fitness(c) < fitness(best))
                best = c;
        }

        vector<Chromosome> newPopulation;

        newPopulation.push_back(best);

        while (newPopulation.size() < POP)
        {
            Chromosome p1 = selection();
            Chromosome p2 = selection();

            Chromosome child = crossover(p1, p2);
            mutation(child);

            newPopulation.push_back(child);
        }

        population = newPopulation;
    }

    for (Chromosome c : population)
        if (fitness(c) < fitness(best))
            best = c;

    return best;
}

// 8. Display result
void display(Chromosome best)
{
    double totalEnergy = 0;
    bool valid = true;

    cout << "--- Electric Vehicle Allocation ---\n";

    for (int v = 0; v < M; v++)
    {
        int load = 0;
        double used = 0;

        cout << "Vehicle " << v+1 << ": Depot";

        for (int i = 0; i < N; i++)
        {
            if (best[i] == v)
            {
                cout << " -> C" << i+1;

                load += demand[i];
                used += energy[i] * efficiency[v];
            }
        }

        cout << " -> Depot\n";

        cout << "Load: " << load
             << "/" << capacity[v] << endl;

        cout << "Energy: " << used
             << "/" << battery[v] << "\n\n";

        totalEnergy += used;

        if (load > capacity[v] ||
            used > battery[v] + 1e-9)
            valid = false;
    }

    cout << "Total Energy Consumption: "
         << totalEnergy << " kWh\n";

    if (valid)
        cout << "All constraints satisfied!\n";
    else
        cout << "Capacity or battery violations remain.\n";
}

// 9. Main function
int main()
{
    // Generate sample customer requirements
    for (int i = 0; i < N; i++)
    {
        demand[i] = 5 + i % 6;
        energy[i] = 8 + i % 7;
    }

    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}