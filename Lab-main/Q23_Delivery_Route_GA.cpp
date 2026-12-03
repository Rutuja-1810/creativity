#include <bits/stdc++.h>
using namespace std;

// 1. Problem-specific data
const int N = 10;
const int POP = 50;
const int GEN = 100;

using Chromosome = vector<int>;

vector<Chromosome> population;

// Warehouse = 0, Customers = 1 to 10
int x[N+1] = {0, 2, 5, 7, 3, 8, 9, 4, 6, 1, 5};
int y[N+1] = {0, 3, 2, 6, 8, 4, 9, 5, 7, 2, 9};

mt19937 rng(42);

// 2. Distance function
double distanceBetween(int a, int b)
{
    return hypot(x[a]-x[b], y[a]-y[b]);
}

// 3. Fitness function
double fitness(Chromosome c)
{
    double total = distanceBetween(0, c[0]);

    for (int i = 0; i < N-1; i++)
        total += distanceBetween(c[i], c[i+1]);

    total += distanceBetween(c[N-1], 0);

    return total;
}

// 4. Initialize population
void initializePopulation()
{
    for (int i = 0; i < POP; i++)
    {
        Chromosome c(N);
        iota(c.begin(), c.end(), 1);

        shuffle(c.begin(), c.end(), rng);

        population.push_back(c);
    }
}

// 5. Tournament selection
Chromosome selection()
{
    Chromosome a = population[rng() % POP];
    Chromosome b = population[rng() % POP];

    return fitness(a) < fitness(b) ? a : b;
}

// 6. Order crossover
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

// 7. Mutation
void mutation(Chromosome &c)
{
    if (rng() % 100 < 10)
    {
        int a = rng() % N;
        int b = rng() % N;

        swap(c[a], c[b]);
    }
}

// 8. Genetic Algorithm
Chromosome geneticAlgorithm()
{
    initializePopulation();

    Chromosome best = population[0];

    ofstream file("fitness.csv");
    file << "Generation,Distance\n";

    for (int gen = 0; gen < GEN; gen++)
    {
        for (Chromosome c : population)
        {
            if (fitness(c) < fitness(best))
                best = c;
        }

        file << gen+1 << "," << fitness(best) << endl;

        if ((gen+1) % 10 == 0)
        {
            cout << "Generation " << gen+1
                 << " | Distance: "
                 << fitness(best) << endl;
        }

        vector<Chromosome> newPopulation;

        // Elitism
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

    file << GEN+1 << "," << fitness(best) << endl;

    return best;
}

// 9. Display result
void display(Chromosome best)
{
    cout << "\n--- Best Delivery Route ---\n";

    cout << "Warehouse";

    for (int customer : best)
        cout << " -> C" << customer;

    cout << " -> Warehouse\n";

    cout << "Minimum distance found: "
         << fitness(best) << endl;

    cout << "Fitness history saved in fitness.csv\n";
}

// 10. Main function
int main()
{
    Chromosome best = geneticAlgorithm();

    display(best);

    return 0;
}