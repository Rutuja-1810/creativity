#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=5, ants=30, iterations=100;
    int cost[N][N]={
        {0,4,3,0,0},
        {4,0,2,5,0},
        {3,2,0,3,6},
        {0,5,3,0,2},
        {0,0,6,2,0}
    };
    double pher[N][N];
    for(auto &r:pher) fill(r,r+N,1.0);

    vector<pair<int,int>> bestEdges;
    int bestCost=INT_MAX;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            bool used[N]={};
            used[0]=true;
            vector<pair<int,int>> edges;
            int total=0;

            while(edges.size()<N-1) {
                double sum=0, p[N][N]={};
                for(int i=0;i<N;i++) if(used[i])
                    for(int j=0;j<N;j++)
                        if(!used[j]&&cost[i][j]>0) {
                            p[i][j]=pher[i][j]/cost[i][j];
                            sum+=p[i][j];
                        }

                if(sum==0) break;
                double x=(double)rand()/RAND_MAX*sum;
                int u=-1,v=-1;

                for(int i=0;i<N&&u==-1;i++)
                    for(int j=0;j<N;j++) if(p[i][j]>0) {
                        x-=p[i][j];
                        if(x<=0) {u=i;v=j;break;}
                    }

                if(u==-1) break;
                used[v]=true;
                edges.push_back({u,v});
                total+=cost[u][v];
            }

            if(edges.size()==N-1 && total<bestCost) {
                bestCost=total;
                bestEdges=edges;
            }

            for(auto &r:pher)
                for(double &x:r) x*=0.8;

            if(edges.size()==N-1)
                for(auto [u,v]:edges)
                    pher[u][v]+=1.0/total, pher[v][u]+=1.0/total;
        }
    }

    if(bestEdges.empty()) cout<<"No connected network found";
    else {
        cout<<"Selected Pipeline Connections:\n";
        for(auto [u,v]:bestEdges)
            cout<<u<<" -- "<<v<<" Cost: "<<cost[u][v]<<"\n";
        cout<<"Total Installation Cost: "<<bestCost;
    }
}