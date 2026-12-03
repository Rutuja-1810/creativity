#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 5;
const int M = 3;
const int POP = 50;
const int GEN = 100;

using Chromosome = vector<int>;

vector<Chromosome> population;

// Machine sequence for every product
int machine[N][M] = {
    {0, 1, 2},
    {1, 0, 2},
    {2, 1, 0},
    {0, 2, 1},
    {1, 2, 0}
};

// Processing time of each operation
int duration[N][M] = {
    {3, 4, 2},
    {2, 5, 3},
    {4, 2, 3},
    {3, 2, 4},
    {2, 3, 5}
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int machineTime[M] = {0};

    for (int product : c)
    {
        int productTime = 0;

        for (int op = 0; op < M; op++)
        {
            int m = machine[product][op];

            int start = max(machineTime[m],
                            productTime);

            int end = start + duration[product][op];

            machineTime[m] = end;
            productTime = end;
        }
    }

    return *max_element(machineTime,
                        machineTime + M);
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
    int machineTime[M] = {0};

    cout << "--- Production Schedule ---\n";

    for (int product : best)
    {
        int productTime = 0;

        for (int op = 0; op < M; op++)
        {
            int m = machine[product][op];

            int start = max(machineTime[m],
                            productTime);

            int end = start + duration[product][op];

            cout << "Product " << product+1
                 << " | Operation " << op+1
                 << " | Machine " << m+1
                 << " | Start: " << start
                 << " | End: " << end << endl;

            machineTime[m] = end;
            productTime = end;
        }
    }

    cout << "\nBest Makespan: "
         << fitness(best) << " time units\n";
}

// 9. Main function
int main()
{
    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}