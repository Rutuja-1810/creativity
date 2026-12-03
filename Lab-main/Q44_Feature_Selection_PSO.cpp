
#include <bits/stdc++.h>
using namespace std;

const int N = 20, P = 20;

double relevance[N] = {
    0.9,0.8,0.7,0.2,0.1,
    0.85,0.3,0.75,0.4,0.2,
    0.95,0.6,0.1,0.8,0.3,
    0.7,0.2,0.9,0.4,0.1
};

struct Particle {
    int x[N], best[N];
    double v[N];
    double fit, bestFit;
};

double fitness(int x[]) {
    double score = 0;
    int count = 0;

    for(int i = 0; i < N; i++) {
        if(x[i] == 1) {
            score += relevance[i];
            count++;
        }
    }

    if(count == 0) return -100;

    return score/count - 0.01*count;
}

double sigmoid(double x) {
    return 1.0/(1.0+exp(-x));
}

int main() {
    srand(time(0));

    Particle p[P];
    int gBest[N] = {};
    double gFit = -1e18;

    for(int i = 0; i < P; i++) {
        for(int j = 0; j < N; j++) {
            p[i].x[j] = rand()%2;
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

                p[i].x[j] = (rand()%100)/100.0
                    < sigmoid(p[i].v[j]);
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

    cout << "Selected Features:\n";

    for(int i = 0; i < N; i++)
        if(gBest[i])
            cout << "Feature " << i+1 << " ";

    cout << "\nFitness: " << gFit;

    return 0;
}
