
#include <bits/stdc++.h>
using namespace std;

const int TASKS = 20;
const int VMS = 10;
const int P = 20;

double cpu[TASKS] = {
    2,3,4,2,5,3,4,2,3,5,
    2,4,3,5,2,3,4,2,5,3
};

struct Particle {
    double x[TASKS], v[TASKS], best[TASKS];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    double load[VMS] = {};

    for(int i = 0; i < TASKS; i++) {
        int vm = max(0, min(VMS-1, (int)round(x[i])));
        load[vm] += cpu[i];
    }

    double total = 0, penalty = 0;

    for(int i = 0; i < VMS; i++) {
        total += load[i];

        if(load[i] > 12)
            penalty += 1000;

        penalty += pow(load[i]-total/10.0, 2);
    }

    return penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[TASKS], gFitness = 1e18;

    for(int i = 0; i < P; i++) {
        for(int j = 0; j < TASKS; j++) {
            p[i].x[j] = rand()%VMS;
            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fitness = fitness(p[i].x);
        p[i].bestFitness = p[i].fitness;

        if(p[i].fitness < gFitness) {
            gFitness = p[i].fitness;
            copy(p[i].x, p[i].x+TASKS, gBest);
        }
    }

    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < TASKS; j++) {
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
                copy(p[i].x, p[i].x+TASKS, p[i].best);
            }

            if(p[i].fitness < gFitness) {
                gFitness = p[i].fitness;
                copy(p[i].x, p[i].x+TASKS, gBest);
            }
        }
    }

    cout << "Task to VM Allocation:\n";

    for(int i = 0; i < TASKS; i++)
        cout << "Task " << i+1 << " -> VM "
             << (int)round(gBest[i])+1 << "\n";

    cout << "Best Fitness: " << gFitness;

    return 0;
}
