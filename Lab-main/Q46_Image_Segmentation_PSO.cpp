
#include <bits/stdc++.h>
using namespace std;

const int P = 20;

int hist[256] = {};

double fitness(int threshold) {
    double w0 = 0, w1 = 0;
    double sum0 = 0, sum1 = 0;

    for(int i = 0; i <= threshold; i++) {
        w0 += hist[i];
        sum0 += i*hist[i];
    }

    for(int i = threshold+1; i < 256; i++) {
        w1 += hist[i];
        sum1 += i*hist[i];
    }

    if(w0 == 0 || w1 == 0)
        return 0;

    double m0 = sum0/w0;
    double m1 = sum1/w1;

    return (w0*w1)*(m0-m1)*(m0-m1);
}

int main() {
    srand(time(0));

    // Sample grayscale image histogram
    for(int i = 0; i < 256; i++)
        hist[i] = rand()%100;

    double x[P], v[P], best[P];
    double pBest[P], gBest = 0;
    double gFit = -1;

    // Initialization
    for(int i = 0; i < P; i++) {
        x[i] = rand()%256;
        v[i] = 0;
        best[i] = x[i];

        pBest[i] = fitness(x[i]);

        if(pBest[i] > gFit) {
            gFit = pBest[i];
            gBest = x[i];
        }
    }

    // PSO
    for(int t = 0; t < 100; t++) {
        for(int i = 0; i < P; i++) {
            double r1 = (rand()%100)/100.0;
            double r2 = (rand()%100)/100.0;

            v[i] = 0.7*v[i]
                + 1.5*r1*(best[i]-x[i])
                + 1.5*r2*(gBest-x[i]);

            x[i] += v[i];

            x[i] = max(0.0, min(255.0, x[i]));

            double f = fitness((int)x[i]);

            if(f > pBest[i]) {
                pBest[i] = f;
                best[i] = x[i];
            }

            if(f > gFit) {
                gFit = f;
                gBest = x[i];
            }
        }
    }

    int threshold = round(gBest);

    cout << "Optimal Threshold: " << threshold;
    cout << "\nOtsu Fitness: " << gFit;

    cout << "\n\nSegmented Intensity Regions:\n";
    cout << "0 to " << threshold << " = Region 1";
    cout << "\n" << threshold+1
         << " to 255 = Region 2";

    return 0;
}
