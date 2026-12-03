#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=20, ants=30, iterations=100;
    double relevance[N]={
        0.9,0.8,0.2,0.7,0.3,0.95,0.4,0.6,0.1,0.85,
        0.5,0.2,0.75,0.3,0.9,0.4,0.65,0.15,0.8,0.25
    };
    double pher[N];
    fill(pher,pher+N,1.0);

    vector<int> best;
    double bestFit=-1;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> selected;
            double quality=0;

            for(int i=0;i<N;i++) {
                double probability=pher[i]/(pher[i]+1.0);
                double randomValue=(double)rand()/RAND_MAX;
                if(randomValue<probability) {
                    selected.push_back(i);
                    quality+=relevance[i];
                }
            }

            if(selected.empty()) continue;

            // Illustrative fitness; actual accuracy needs a classifier and dataset.
            double accuracy=quality/selected.size();
            double fitness=accuracy-0.01*selected.size();

            if(fitness>bestFit) {
                bestFit=fitness;
                best=selected;
            }

            for(int i=0;i<N;i++) pher[i]*=0.8;
            for(int i:selected) pher[i]+=fitness;
        }
    }

    cout<<"Selected Features: ";
    for(int i:best) cout<<i+1<<" ";
    cout<<"\nNumber of Selected Features: "<<best.size();
    cout<<"\nIllustrative Fitness: "<<bestFit;
    cout<<"\nNote: Train and evaluate a classifier to obtain real accuracy.";
}