
#include <bits/stdc++.h>
using namespace std;

const int N = 5;
const int P = 20;

double demand = 500;
double capacity[N] = {150,150,120,100,100};
double a[N] = {0.01,0.02,0.015,0.03,0.025};
double b[N] = {5,4,6,3,5};

struct Particle {
    double x[N], v[N], best[N];
    double fitness, bestFitness;
};

double fitness(double x[]) {
    double total = 0, cost = 0;

    for(int i = 0; i < N; i++) {
        total += x[i];
        cost += a[i]*x[i]*x[i] + b[i]*x[i];
    }

    double penalty = 10000*pow(total-demand,2);

    return cost + penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFitness = 1e18;

    // Initialization
    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = rand()%(int)(capacity[j]+1);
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
    for(int t = 0; t < 200; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < N; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(0.0,
                    min(capacity[j], p[i].x[j]));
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

    cout << "Optimal Generator Output:\n";
    double total = 0, cost = 0;

    for(int i = 0; i < N; i++) {
        cout << "Generator " << i+1 << ": "
             << gBest[i] << " MW\n";

        total += gBest[i];
        cost += a[i]*gBest[i]*gBest[i] + b[i]*gBest[i];
    }

    cout << "Total Generation: " << total << " MW";
    cout << "\nTotal Cost: " << cost;

    return 0;
}
