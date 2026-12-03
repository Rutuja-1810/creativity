#include <bits/stdc++.h>
using namespace std;

int main() {
    const int LEVELS=8, ants=30, iterations=100;
    int hist[LEVELS]={10,20,30,40,35,25,15,5};
    double pher[LEVELS][LEVELS];

    for(auto &r:pher) fill(r,r+LEVELS,1.0);

    int bestT1=1,bestT2=5;
    double bestScore=-1;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            int t1=rand()%6+1;
            int t2=t1+1+rand()%(7-t1);

            double w[3]={}, mean[3]={};
            for(int i=0;i<LEVELS;i++) {
                int group=(i<=t1)?0:(i<=t2?1:2);
                w[group]+=hist[i];
                mean[group]+=i*hist[i];
            }

            for(int g=0;g<3;g++)
                if(w[g]) mean[g]/=w[g];

            double total=0, overall=0;
            for(int i=0;i<LEVELS;i++)
                total+=hist[i], overall+=i*hist[i];
            overall/=total;

            double score=0;
            for(int g=0;g<3;g++)
                if(w[g]) score+=w[g]*(mean[g]-overall)*(mean[g]-overall);

            if(score>bestScore) {
                bestScore=score;
                bestT1=t1;
                bestT2=t2;
            }

            pher[t1][t2]*=0.8;
            pher[t1][t2]+=score/10000.0;
        }
    }

    cout<<"Optimal Thresholds: "<<bestT1<<" and "<<bestT2;
    cout<<"\nBest Segmentation Score: "<<bestScore;
    cout<<"\nIntensity regions:\n";
    cout<<"Region 1: 0 to "<<bestT1<<"\n";
    cout<<"Region 2: "<<bestT1+1<<" to "<<bestT2<<"\n";
    cout<<"Region 3: "<<bestT2+1<<" to 7\n";
}