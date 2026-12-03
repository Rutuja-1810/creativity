#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N = 10, ants = 20, iterations = 100;
    int time[N] = {8, 4, 6, 3, 9, 5, 7, 2, 6, 4};
    double pher[N][N], bestCost = 1e9;
    vector<int> best;

    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++) pher[i][j] = 1;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> path;
            vector<bool> used(N,false);
            int current = rand()%N;
            path.push_back(current);
            used[current] = true;

            while(path.size()<N) {
                double total=0, prob[N]={0};
                for(int j=0;j<N;j++)
                    if(!used[j]) {
                        prob[j] = pher[current][j] / time[j];
                        total += prob[j];
                    }

                double r = (double)rand()/RAND_MAX * total;
                int next=-1;
                for(int j=0;j<N;j++) if(!used[j]) {
                    r -= prob[j];
                    if(r<=0) { next=j; break; }
                }
                if(next==-1)
                    for(int j=0;j<N;j++) if(!used[j]) {next=j;break;}

                path.push_back(next);
                used[next]=true;
                current=next;
            }

            // Simplified objective: total processing time
            double cost=0;
            for(int j:path) cost += time[j];

            if(cost<bestCost) bestCost=cost, best=path;
            for(int i=0;i<N;i++)
                for(int j=0;j<N;j++) pher[i][j]*=0.8;

            for(int i=0;i<N-1;i++)
                pher[path[i]][path[i+1]] += 1.0/cost;
        }
    }

    cout<<"Best Job Sequence: ";
    for(int j:best) cout<<"J"<<j+1<<" ";
    cout<<"\nTotal Processing Time: "<<bestCost;
}