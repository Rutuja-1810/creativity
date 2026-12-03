#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=6, ants=50, iterations=100;
    const int battery=10;
    int dist[N][N]={
        {0,4,6,0,0,0},
        {4,0,0,3,5,0},
        {6,0,0,2,0,0},
        {0,3,2,0,0,4},
        {0,5,0,0,0,3},
        {0,0,0,4,3,0}
    };
    // Nodes 0 and 5 are start and destination.
    // Nodes 2 and 3 are charging stations.
    bool charger[N]={false,false,true,true,true,false};
    double pher[N][N];
    for(auto &row:pher) fill(row,row+N,1.0);

    vector<int> best;
    double bestCost=1e9;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> path={0};
            bool visited[N]={};
            visited[0]=true;
            int u=0, remaining=battery, cost=0;

            for(int step=0;step<N*2 && u!=5;step++) {
                vector<int> choices;
                double total=0, p[N]={};

                for(int v=0;v<N;v++) {
                    if(dist[u][v]>0 && !visited[v] &&
                       dist[u][v]<=remaining) {
                        p[v]=pher[u][v]/dist[u][v];
                        total+=p[v];
                        choices.push_back(v);
                    }
                }
                if(choices.empty()) break;

                double x=(double)rand()/RAND_MAX*total;
                int v=choices.back();
                for(int j:choices) {
                    x-=p[j];
                    if(x<=0) {v=j;break;}
                }

                cost+=dist[u][v];
                remaining-=dist[u][v];
                u=v;
                path.push_back(u);
                visited[u]=true;
                if(charger[u]) remaining=battery;
            }

            if(u==5 && cost<bestCost) {
                bestCost=cost;
                best=path;
            }

            for(int i=0;i<N;i++)
                for(int j=0;j<N;j++) pher[i][j]*=0.8;

            if(u==5)
                for(int i=0;i+1<path.size();i++)
                    pher[path[i]][path[i+1]]+=1.0/cost;
        }
    }

    if(best.empty()) cout<<"No feasible route found";
    else {
        cout<<"Best EV Route: ";
        for(int x:best) cout<<x<<" ";
        cout<<"\nTotal Distance: "<<bestCost;
    }
}