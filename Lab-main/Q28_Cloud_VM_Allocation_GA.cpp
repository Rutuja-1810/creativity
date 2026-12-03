#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 20;
const int M = 10;
const int POP = 50;
const int GEN = 200;

using Chromosome = vector<int>;

vector<Chromosome> population;

int cpu[N];
int memory[N];

int cpuCapacity[M] = {
    100, 100, 100, 100, 100,
    100, 100, 100, 100, 100
};

int memCapacity[M] = {
    64, 64, 64, 64, 64,
    64, 64, 64, 64, 64
};

Chromosome initial;

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int cpuUsed[M] = {0};
    int memUsed[M] = {0};

    double cpuUtil[M];
    double memUtil[M];

    double avgCPU = 0;
    double avgMem = 0;
    double penalty = 0;

    for (int i = 0; i < N; i++)
    {
        int vm = c[i];

        cpuUsed[vm] += cpu[i];
        memUsed[vm] += memory[i];
    }

    for (int v = 0; v < M; v++)
    {
        cpuUtil[v] = (double)cpuUsed[v] /
                     cpuCapacity[v];

        memUtil[v] = (double)memUsed[v] /
                     memCapacity[v];

        avgCPU += cpuUtil[v];
        avgMem += memUtil[v];

        // Penalize overloaded VMs
        if (cpuUtil[v] > 1)
            penalty += 1000 * (cpuUtil[v] - 1);

        if (memUtil[v] > 1)
            penalty += 1000 * (memUtil[v] - 1);
    }

    avgCPU /= M;
    avgMem /= M;

    double imbalance = 0;
    double wastage = 0;

    for (int v = 0; v < M; v++)
    {
        imbalance += pow(cpuUtil[v]-avgCPU, 2);
        imbalance += pow(memUtil[v]-avgMem, 2);

        // CPU-memory utilization mismatch
        wastage += abs(cpuUtil[v]-memUtil[v]);
    }

    return imbalance + wastage + penalty;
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

    initial = population[0];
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
void display(Chromosome c)
{
    int cpuUsed[M] = {0};
    int memUsed[M] = {0};

    for (int i = 0; i < N; i++)
    {
        cpuUsed[c[i]] += cpu[i];
        memUsed[c[i]] += memory[i];
    }

    bool valid = true;

    for (int v = 0; v < M; v++)
    {
        cout << "VM " << v+1 << " | Tasks: ";

        for (int i = 0; i < N; i++)
        {
            if (c[i] == v)
                cout << "T" << i+1 << " ";
        }

        cout << "\nCPU: "
             << cpuUsed[v]*100.0/cpuCapacity[v]
             << "%";

        cout << " | Memory: "
             << memUsed[v]*100.0/memCapacity[v]
             << "%\n";

        if (cpuUsed[v] > cpuCapacity[v] ||
            memUsed[v] > memCapacity[v])
            valid = false;
    }

    cout << "Fitness Score: " << fitness(c) << endl;

    if (valid)
        cout << "No overloaded VM.\n";
    else
        cout << "Overloaded VMs exist.\n";
}

// 9. Main function
int main()
{
    // Generate sample task requirements
    for (int i = 0; i < N; i++)
    {
        cpu[i] = 10 + i % 16;
        memory[i] = 4 + i % 9;
    }

    Chromosome best = geneticAlgorithm();

    cout << "--- Before Optimization ---\n";
    display(initial);

    cout << "\n--- After Optimization ---\n";
    display(best);

    return 0;
}