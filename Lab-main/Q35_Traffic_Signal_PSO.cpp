
#include <bits/stdc++.h>
using namespace std;

const int N = 4;
const int P = 20;

double target[N] = {30, 40, 35, 45};

struct Particle {
    double x[N], v[N], best[N];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    double wait = 0;

    for(int i = 0; i < N; i++)
        wait += pow(x[i] - target[i], 2);

    return wait;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N];
    double gFitness = 1e9;

    // Initialize particles
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = 10 + rand()%51;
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

                p[i].v[j] =
                    0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(10.0,
                            min(60.0, p[i].x[j]));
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

    cout << "Optimized Green Signal Durations:\n";

    for(int i = 0; i < N; i++)
        cout << "Signal " << i+1 << ": "
             << gBest[i] << " seconds\n";

    cout << "Minimum Waiting Fitness: " << gFitness;

    return 0;
}
