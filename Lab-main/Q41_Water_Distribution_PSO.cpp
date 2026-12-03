
#include <bits/stdc++.h>
using namespace std;

const int N = 5, P = 20;

double demand[N] = {20, 30, 25, 35, 40};
double capacity[N] = {30, 40, 35, 45, 50};
double energy[N] = {2, 3, 2.5, 4, 3.5};

struct Particle {
    double x[N], v[N], best[N];
    double fit, bestFit;
};

double fitness(double x[]) {
    double cost = 0, penalty = 0;

    for(int i = 0; i < N; i++) {
        cost += x[i] * energy[i];

        if(x[i] < demand[i])
            penalty += 1000 * pow(demand[i]-x[i], 2);

        if(x[i] > capacity[i])
            penalty += 1000 * pow(x[i]-capacity[i], 2);
    }

    return cost + penalty;
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFit = 1e18;

    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = demand[j] +
                (rand()%100)/100.0 *
                (capacity[j]-demand[j]);

            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fit = fitness(p[i].x);
        p[i].bestFit = p[i].fit;

        if(p[i].fit < gFit) {
            gFit = p[i].fit;
            copy(p[i].x, p[i].x+N, gBest);
        }
    }

    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            for(int j = 0; j < N; j++) {
                double r1 = (rand()%100)/100.0;
                double r2 = (rand()%100)/100.0;

                p[i].v[j] = 0.7*p[i].v[j]
                    + 1.5*r1*(p[i].best[j]-p[i].x[j])
                    + 1.5*r2*(gBest[j]-p[i].x[j]);

                p[i].x[j] += p[i].v[j];

                p[i].x[j] = max(demand[j],
                    min(capacity[j], p[i].x[j]));
            }

            p[i].fit = fitness(p[i].x);

            if(p[i].fit < p[i].bestFit) {
                p[i].bestFit = p[i].fit;
                copy(p[i].x, p[i].x+N, p[i].best);
            }

            if(p[i].fit < gFit) {
                gFit = p[i].fit;
                copy(p[i].x, p[i].x+N, gBest);
            }
        }
    }

    cout << "Optimized Water Distribution:\n";

    for(int i = 0; i < N; i++)
        cout << "Area " << i+1 << ": "
             << gBest[i] << " units\n";

    cout << "Total Pumping Energy: " << gFit;

    return 0;
}
