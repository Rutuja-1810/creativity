
#include <bits/stdc++.h>
using namespace std;

const int N = 9;
const int P = 20;

// Required quantities of three products
double demand[3] = {50,60,40};

// Machine capacities
double capacity[3] = {70,70,70};

// Production cost per unit
double cost[3][3] = {
    {2,3,4},
    {3,2,5},
    {4,3,2}
};

struct Particle {
    double x[N], v[N], best[N];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    double totalCost = 0;
    double load[3] = {};
    double penalty = 0;

    for(int i = 0; i < 3; i++) {
        double produced = 0;

        for(int j = 0; j < 3; j++) {
            double q = x[i*3+j];

            produced += q;
            load[j] += q;
            totalCost += q*cost[i][j];
        }

        penalty += 1000*pow(produced-demand[i],2);
    }

    for(int j = 0; j < 3; j++) {
        if(load[j] > capacity[j])
            penalty += 1000*pow(load[j]-capacity[j],2);
    }

    double makespan = *max_element(load, load+3);

    return totalCost + makespan + penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFitness = 1e18;

    // Initialization
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = rand()%51;
            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fitness = fitness(p[i].x);
        p[i].bestFitness = p[i].fitness;

        if(p[i].fitness < gFitness) {
            gFitness = p[i].fitness;
            copy(p[i].x, p[i].x+N, gBest);
        }
    }

    // PSO iterations
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < N; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(0.0,
                    min(70.0, p[i].x[j]));
            }

            p[i].fitness = fitness(p[i].x);

            if(p[i].fitness < p[i].bestFitness) {
                p[i].bestFitness = p[i].fitness;
                copy(p[i].x, p[i].x+N, p[i].best);
            }

            if(p[i].fitness < gFitness) {
                gFitness = p[i].fitness;
                copy(p[i].x, p[i].x+N, gBest);
            }
        }
    }

    cout << "Production Allocation:\n";

    for(int i = 0; i < 3; i++) {
        cout << "Product " << i+1 << ": ";

        for(int j = 0; j < 3; j++)
            cout << gBest[i*3+j] << " ";

        cout << "\n";
    }

    cout << "Best Fitness: " << gFitness;

    return 0;
}
