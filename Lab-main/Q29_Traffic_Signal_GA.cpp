#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 4;
const int POP = 50;
const int GEN = 100;

const int MIN_TIME = 10;
const int MAX_TIME = 60;
const int CYCLE = 90;

using Chromosome = vector<int>;

vector<Chromosome> population;

// Traffic volume in two directions
int traffic[N] = {120, 200, 150, 180};
int crossTraffic[N] = {100, 80, 130, 90};

Chromosome initial = {30, 30, 30, 30};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    double totalWaiting = 0;
    int totalVehicles = 0;

    for (int i = 0; i < N; i++)
    {
        int green = c[i];

        // Remaining green time for cross traffic
        int crossGreen = CYCLE - 5 - green;

        double red1 = CYCLE - green;
        double red2 = CYCLE - crossGreen;

        // Simplified average waiting time
        double wait1 = red1 * red1 /
                       (2.0 * CYCLE);

        double wait2 = red2 * red2 /
                       (2.0 * CYCLE);

        totalWaiting += traffic[i] * wait1;

        totalWaiting += crossTraffic[i] * wait2;

        totalVehicles += traffic[i] +
                         crossTraffic[i];
    }

    return totalWaiting / totalVehicles;
}

// 3. Initialize population
void initializePopulation()
{
    population.push_back(initial);

    for (int i = 1; i < POP; i++)
    {
        Chromosome c(N);

        for (int j = 0; j < N; j++)
        {
            c[j] = MIN_TIME +
                   rng() % (MAX_TIME-MIN_TIME+1);
        }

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

        c[index] = MIN_TIME +
                   rng() % (MAX_TIME-MIN_TIME+1);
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
    cout << "--- Traffic Signal Optimization ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << "Signal " << i+1
             << " | Initial: " << initial[i]
             << " sec"
             << " | Optimized: " << best[i]
             << " sec"
             << " | Cross green: "
             << CYCLE-5-best[i] << " sec"
             << endl;
    }

    cout << fixed << setprecision(2);

    cout << "\nInitial Average Waiting Time: "
         << fitness(initial) << " seconds\n";

    cout << "Optimized Average Waiting Time: "
         << fitness(best) << " seconds\n";

    cout << "Waiting Time Reduced By: "
         << fitness(initial)-fitness(best)
         << " seconds\n";
}

// 9. Main function
int main()
{
    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}