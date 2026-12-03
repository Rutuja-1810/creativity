
#include <bits/stdc++.h>
using namespace std;

const int P = 20;

struct Particle {
    double x, v, best;
    double fit, bestFit;
};

// Energy generation model
double energy(double angle) {
    return 1000 * cos((angle-30)*3.14159/180);
}

int main() {
    srand(time(0));

    Particle p[P];

    double gBest = 0;
    double gFit = -1e18;

    double initial = 0;

    for(int i = 0; i < P; i++) {
        p[i].x = rand()%91;
        p[i].v = 0;
        p[i].best = p[i].x;

        p[i].fit = energy(p[i].x);
        p[i].bestFit = p[i].fit;

        if(p[i].fit > gFit) {
            gFit = p[i].fit;
            gBest = p[i].x;
        }
    }

    initial = energy(0);

    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            double r1 = (rand()%100)/100.0;
            double r2 = (rand()%100)/100.0;

            p[i].v = 0.7*p[i].v
                + 1.5*r1*(p[i].best-p[i].x)
                + 1.5*r2*(gBest-p[i].x);

            p[i].x += p[i].v;

            p[i].x = max(0.0, min(90.0, p[i].x));

            p[i].fit = energy(p[i].x);

            if(p[i].fit > p[i].bestFit) {
                p[i].bestFit = p[i].fit;
                p[i].best = p[i].x;
            }

            if(p[i].fit > gFit) {
                gFit = p[i].fit;
                gBest = p[i].x;
            }
        }
    }

    cout << "Initial Energy: " << initial;
    cout << "\nOptimal Tilt Angle: " << gBest;
    cout << "\nMaximum Energy: " << gFit;

    return 0;
}
