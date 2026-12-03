#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 5;
const int POP = 50;
const int GEN = 200;

const int DEMAND = 400;

using Chromosome = vector<int>;

vector<Chromosome> population;

int minPower[N] = {20, 30, 20, 40, 20};

int maxPower[N] = {100, 120, 90, 150, 110};

// Cost coefficients
double a[N] = {100, 120, 80, 150, 90};

double b[N] = {5, 4, 6, 3, 5};

double c[N] = {
    0.010, 0.015, 0.020, 0.010, 0.012
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome ch)
{
    double totalCost = 0;
    int totalPower = 0;

    for (int i = 0; i < N; i++)
    {
        int p = ch[i];

        totalCost += a[i] + b[i]*p + c[i]*p*p;

        totalPower += p;
    }

    // Penalty for power mismatch
    double penalty = 1000 *
                     abs(DEMAND-totalPower);

    return totalCost + penalty;
}

// 3. Repair chromosome to satisfy demand
void repair(Chromosome &ch)
{
    int total = accumulate(ch.begin(),
                           ch.end(), 0);

    while (total != DEMAND)
    {
        vector<int> possible;

        for (int i = 0; i < N; i++)
        {
            if (total < DEMAND &&
                ch[i] < maxPower[i])
                possible.push_back(i);

            if (total > DEMAND &&
                ch[i] > minPower[i])
                possible.push_back(i);
        }

        if (possible.empty())
            break;

        int index = possible[rng() %
                             possible.size()];

        if (total < DEMAND)
        {
            ch[index]++;
            total++;
        }
        else
        {
            ch[index]--;
            total--;
        }
    }
}

// 4. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome ch(N);

        for (int j = 0; j < N; j++)
        {
            ch[j] = minPower[j] +
                    rng() % (maxPower[j]
                             - minPower[j]+1);
        }

        repair(ch);

        population.push_back(ch);
    }
}

// 5. Tournament selection
Chromosome selection()
{
    Chromosome p1 = population[rng() % POP];
    Chromosome p2 = population[rng() % POP];

    return fitness(p1) < fitness(p2) ? p1 : p2;
}

// 6. One-point crossover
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

    repair(child);

    return child;
}

// 7. Mutation
void mutation(Chromosome &ch)
{
    if (rng() % 100 < 20)
    {
        int index = rng() % N;

        ch[index] = minPower[index] +
                    rng() % (maxPower[index]
                             - minPower[index]+1);

        repair(ch);
    }
}

// 8. Genetic Algorithm
Chromosome geneticAlgorithm()
{
    initializePopulation();

    Chromosome best = population[0];

    for (int gen = 0; gen < GEN; gen++)
    {
        for (Chromosome ch : population)
        {
            if (fitness(ch) < fitness(best))
                best = ch;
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

    for (Chromosome ch : population)
        if (fitness(ch) < fitness(best))
            best = ch;

    return best;
}

// 9. Display result
void display(Chromosome best)
{
    int totalPower = 0;

    cout << "--- Economic Load Dispatch ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << "Generator " << i+1
             << " -> " << best[i]
             << " MW" << endl;

        totalPower += best[i];
    }

    cout << fixed << setprecision(2);

    cout << "\nRequired Demand: "
         << DEMAND << " MW\n";

    cout << "Total Power Generated: "
         << totalPower << " MW\n";

    cout << "Best Generation Cost: "
         << fitness(best) << endl;

    if (totalPower == DEMAND)
        cout << "Demand satisfied successfully!\n";
}

// 10. Main function
int main()
{
    int minimum = accumulate(minPower,
                             minPower+N, 0);

    int maximum = accumulate(maxPower,
                             maxPower+N, 0);

    if (DEMAND < minimum || DEMAND > maximum)
    {
        cout << "Demand cannot be satisfied!\n";
        return 0;
    }

    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}