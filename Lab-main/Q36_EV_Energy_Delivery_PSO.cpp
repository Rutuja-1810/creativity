
#include <bits/stdc++.h>
using namespace std;

const int N = 10;
const int P = 20;

struct Particle {
    double x[N], v[N], best[N];
    double fitness, bestFitness;
};

double demand = 300;
double battery = 40;

double fitness(double x[]) {
    double total = 0, cost = 0;
    double penalty = 0;

    for(int i = 0; i < N; i++) {
        total += x[i];
        cost += x[i] * (1 + 0.01*i);

        if(x[i] > battery)
            penalty += 1000;
    }

    penalty += 100 * abs(total-demand);

    return cost + penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFitness = 1e9;

    // Initialization
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = 30 + rand()%11;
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

    // PSO
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < N; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];
                p[i].x[j] = max(0.0, min(40.0, p[i].x[j]));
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

    cout << "Vehicle Energy Allocation:\n";

    for(int i = 0; i < N; i++)
        cout << "Vehicle " << i+1 << ": "
             << gBest[i] << " units\n";

    cout << "Total Energy: ";
    double total = 0;
    for(double x : gBest) total += x;

    cout << total << "\nFitness: " << gFitness;

    return 0;
}
