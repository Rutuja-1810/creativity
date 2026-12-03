
#include <bits/stdc++.h>
using namespace std;

const int N = 4, P = 20;

struct Particle {
    double x[N], v[N], best[N];
    double fit, bestFit;
};

// Demonstration validation accuracy
double fitness(double x[]) {
    double error =
        abs(x[0]-0.01)*10 +
        abs(x[1]-64)*0.002 +
        abs(x[2]-32)*0.001 +
        abs(x[3]-2)*0.1;

    return 100.0/(1.0+error);
}

int main() {
    srand(time(0));

    Particle p[P];
    double gBest[N], gFit = -1e18;

    double low[N] = {0.001, 16, 16, 1};
    double high[N] = {0.1, 128, 128, 5};

    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = low[j] +
                (rand()%100)/100.0*(high[j]-low[j]);

            p[i].v[j] = 0;
            p[i].best[j] = p[i].x[j];
        }

        p[i].fit = fitness(p[i].x);
        p[i].bestFit = p[i].fit;

        if(p[i].fit > gFit) {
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

                p[i].x[j] = max(low[j],
                    min(high[j], p[i].x[j]));
            }

            p[i].fit = fitness(p[i].x);

            if(p[i].fit > p[i].bestFit) {
                p[i].bestFit = p[i].fit;
                copy(p[i].x, p[i].x+N, p[i].best);
            }

            if(p[i].fit > gFit) {
                gFit = p[i].fit;
                copy(p[i].x, p[i].x+N, gBest);
            }
        }
    }

    cout << "Best Hyperparameters\n";
    cout << "Learning Rate: " << gBest[0];
    cout << "\nHidden Neurons: " << round(gBest[1]);
    cout << "\nBatch Size: " << round(gBest[2]);
    cout << "\nHidden Layers: " << round(gBest[3]);
    cout << "\nValidation Score: " << gFit;

    return 0;
}
