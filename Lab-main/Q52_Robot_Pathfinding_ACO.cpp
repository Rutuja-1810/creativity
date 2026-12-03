#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=6, ants=50, iterations=100;
    int grid[N][N] = {
        {0,0,0,1,0,0},
        {1,1,0,1,0,1},
        {0,0,0,0,0,0},
        {0,1,1,1,1,0},
        {0,0,0,0,0,0},
        {1,1,0,1,1,0}
    };

    pair<int,int> S={0,0}, G={5,5};
    double pher[N][N][4]={};
    for(auto &row:pher)
        for(auto &cell:row)
            for(double &x:cell) x=1;

    int dr[]={-1,1,0,0}, dc[]={0,0,-1,1};
    vector<pair<int,int>> best;
    int bestLen=INT_MAX;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<pair<int,int>> path={S};
            bool visited[N][N]={};
            visited[0][0]=true;
            int r=0,c=0;

            for(int step=0;step<36 && make_pair(r,c)!=G;step++) {
                vector<int> moves;
                double total=0, p[4]={};

                for(int d=0;d<4;d++) {
                    int nr=r+dr[d], nc=c+dc[d];
                    if(nr>=0&&nr<N&&nc>=0&&nc<N&&
                       grid[nr][nc]==0&&!visited[nr][nc]) {
                        moves.push_back(d);
                        p[d]=pher[r][c][d]/
                            (1+abs(nr-G.first)+abs(nc-G.second));
                        total+=p[d];
                    }
                }
                if(moves.empty()) break;

                double x=(double)rand()/RAND_MAX*total;
                int chosen=moves.back();
                for(int d:moves) {
                    x-=p[d];
                    if(x<=0) {chosen=d;break;}
                }

                r+=dr[chosen]; c+=dc[chosen];
                visited[r][c]=true;
                path.push_back({r,c});
            }

            if(make_pair(r,c)==G && (int)path.size()<bestLen) {
                bestLen=path.size();
                best=path;
            }

            for(int i=0;i<N;i++)
                for(int j=0;j<N;j++)
                    for(int d=0;d<4;d++)
                        pher[i][j][d]*=0.8;

            if(make_pair(r,c)==G)
                for(int i=0;i+1<path.size();i++) {
                    int x=path[i].first, y=path[i].second;
                    int nx=path[i+1].first, ny=path[i+1].second;
                    for(int d=0;d<4;d++)
                        if(x+dr[d]==nx&&y+dc[d]==ny)
                            pher[x][y][d]+=1.0/path.size();
                }
        }
    }

    if(best.empty()) cout<<"No feasible path found";
    else {
        cout << "Optimized Path:\n";
        for(int i = 0; i < best.size(); i++) {
            cout << "(" << best[i].first << ","
            << best[i].second << ") ";
        }

        cout << "\nPath length: " << bestLen;
    }
}