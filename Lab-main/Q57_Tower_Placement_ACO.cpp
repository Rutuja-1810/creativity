#include <bits/stdc++.h>
using namespace std;

int main() {
    const int T=5, A=8, ants=30, iterations=100;
    int coverage[T][A]={
        {1,1,1,0,0,0,0,0},
        {0,1,1,1,0,0,0,0},
        {0,0,1,1,1,1,0,0},
        {0,0,0,0,1,1,1,0},
        {0,0,0,0,0,1,1,1}
    };
    int cost[T]={5,4,6,3,5};
    double pher[T];
    fill(pher,pher+T,1.0);

    vector<int> best;
    double bestFit=-1;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> selected;
            bool covered[A]={};

            for(int i=0;i<T;i++) {
                double p=pher[i]/(pher[i]+1.0);
                if((double)rand()/RAND_MAX<p) {
                    selected.push_back(i);
                    for(int j=0;j<A;j++)
                        covered[j]|=coverage[i][j];
                }
            }

            int count=0,totalCost=0;
            for(bool x:covered) count+=x;
            for(int i:selected) totalCost+=cost[i];
            if(selected.empty()) continue;

            double fitness=(double)count/(1+totalCost);

            if(fitness>bestFit) {
                bestFit=fitness;
                best=selected;
            }

            for(int i=0;i<T;i++) pher[i]*=0.8;
            for(int i:selected) pher[i]+=fitness;
        }
    }

    bool covered[A]={};
    int totalCost=0;
    cout<<"Selected Tower Locations: ";
    for(int i:best) {
        cout<<i+1<<" ";
        totalCost+=cost[i];
        for(int j=0;j<A;j++) covered[j]|=coverage[i][j];
    }

    int count=0;
    for(bool x:covered) count+=x;

    cout<<"\nCoverage: "<<count*100/A<<"%";
    cout<<"\nInstallation Cost: "<<totalCost;
}