
#include <bits/stdc++.h>
using namespace std;

const int S = 3;
const int P = 20;
const int AREA = 10;
const double R = 3;

struct Particle {
    double x[2*S], v[2*S], best[2*S];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    int covered = 0;

    for(int i = 0; i < AREA; i++) {
        for(int j = 0; j < AREA; j++) {
            for(int k = 0; k < S; k++) {
                double dx = i-x[2*k];
                double dy = j-x[2*k+1];

                if(dx*dx + dy*dy <= R*R) {
                    covered++;
                    break;
                }
            }
        }
    }

    return -covered;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[2*S], gFitness = 1e9;

    // Initialize particles
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < 2*S; j++) {
            p[i].x[j] = rand()%AREA;
            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fitness = fitness(p[i].x);
        p[i].bestFitness = p[i].fitness;

        if(p[i].fitness < gFitness) {
            gFitness = p[i].fitness;
            copy(p[i].x, p[i].x+2*S, gBest);
        }
    }

    // PSO iterations
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < 2*S; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(0.0,
                    min(9.0, p[i].x[j]));
            }

            p[i].fitness = fitness(p[i].x);

            if(p[i].fitness < p[i].bestFitness) {
                p[i].bestFitness = p[i].fitness;
                copy(p[i].x, p[i].x+2*S, p[i].best);
            }

            if(p[i].fitness < gFitness) {
                gFitness = p[i].fitness;
                copy(p[i].x, p[i].x+2*S, gBest);
            }
        }
    }

    cout << "Optimized Sensor Positions:\n";

    for(int i = 0; i < S; i++)
        cout << "(" << gBest[2*i] << ","
             << gBest[2*i+1] << ")\n";

    cout << "Covered Area: " << -gFitness << "%";

    return 0;
}
