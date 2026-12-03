#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 10;
const int M = 15;
const int POP = 50;
const int GEN = 100;

using Chromosome = vector<int>;

vector<Chromosome> population;

string subjects[N] = {
    "AI", "CN", "DBMS", "OS", "ML",
    "DAA", "DS", "Maths", "SE", "IoT"
};

// Pairs of subjects having common students
vector<pair<int, int>> conflicts = {
    {0,1}, {0,2}, {1,3}, {2,4},
    {3,5}, {4,6}, {5,7}, {6,8},
    {7,9}, {0,9}, {2,5}, {3,8}
};

mt19937 rng(42);

// 2. Fitness function
double fitness(Chromosome c)
{
    int penalty = 0;

    // Penalize simultaneous conflicting exams
    for (auto p : conflicts)
    {
        if (c[p.first] == c[p.second])
            penalty += 100;
    }

    // Encourage balanced daily distribution
    int dayCount[5] = {0};

    for (int slot : c)
        dayCount[slot / 3]++;

    for (int i = 0; i < 5; i++)
        penalty += abs(dayCount[i] - 2);

    return penalty;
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
    if (rng() % 100 < 10)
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
    cout << "--- Examination Timetable ---\n";

    for (int i = 0; i < N; i++)
    {
        cout << subjects[i]
             << " -> Day " << best[i]/3 + 1
             << ", Slot " << best[i]%3 + 1
             << endl;
    }

    int count = 0;

    for (auto p : conflicts)
    {
        if (best[p.first] == best[p.second])
            count++;
    }

    cout << "\nTotal Conflicts: " << count << endl;
    cout << "Fitness Score: " << fitness(best) << endl;

    if (count == 0)
        cout << "Conflict-free timetable!\n";
    else
        cout << "Conflicts remain in the best solution.\n";
}

// 9. Main function
int main()
{
    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}