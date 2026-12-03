#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 8;
const int POP = 50;
const int GEN = 100;

using Chromosome = vector<int>;

vector<Chromosome> population;

int compatibility[N][N] = {
    {90, 60, 70, 50, 80, 65, 55, 75},
    {65, 95, 60, 70, 55, 80, 75, 50},
    {50, 70, 90, 65, 75, 60, 80, 55},
    {75, 55, 65, 95, 60, 70, 50, 80},
    {80, 65, 50, 60, 90, 75, 55, 70},
    {55, 80, 70, 50, 65, 95, 60, 75},
    {60, 50, 80, 75, 70, 55, 90, 65},
    {70, 75, 55, 80, 50, 60, 65, 95}
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int total = 0;

    for (int i = 0; i < N; i++)
        total += compatibility[i][c[i]];

    return -total;
}

// 3. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome c(N);
        iota(c.begin(), c.end(), 0);

        shuffle(c.begin(), c.end(), rng);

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

// 5. Order crossover
Chromosome crossover(Chromosome p1,
                     Chromosome p2)
{
    Chromosome child(N, -1);

    int a = rng() % N;
    int b = rng() % N;

    if (a > b)
        swap(a, b);

    for (int i = a; i <= b; i++)
        child[i] = p1[i];

    int pos = (b+1) % N;

    for (int i = 0; i < N; i++)
    {
        int gene = p2[(b+1+i) % N];

        if (find(child.begin(), child.end(), gene)
            == child.end())
        {
            child[pos] = gene;
            pos = (pos+1) % N;
        }
    }

    return child;
}

// 6. Mutation
void mutation(Chromosome &c)
{
    if (rng() % 100 < 10)
    {
        int a = rng() % N;
        int b = rng() % N;

        swap(c[a], c[b]);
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
    cout << "--- Employee Task Allocation ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << "Employee " << i+1
             << " -> Task " << best[i]+1
             << " | Score: "
             << compatibility[i][best[i]]
             << endl;
    }

    cout << "\nBest Productivity Score: "
         << -fitness(best) << endl;
}

// 9. Main function
int main()
{
    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}