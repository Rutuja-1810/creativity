#include <bits/stdc++.h>
using namespace std;

int grid[6][6]={
    {0,0,0,1,0,0},
    {1,1,0,1,0,1},
    {0,0,0,0,0,0},
    {0,1,1,1,1,0},
    {0,0,0,0,0,0},
    {1,1,0,1,1,0}
};

int dr[]={-1,1,0,0}, dc[]={0,0,-1,1};

int h(int r,int c) {
    return abs(r-5)+abs(c-5);
}

int main() {
    pair<int,int> start={0,0}, goal={5,5};

    const int INF=1e9;
    int g[6][6], parentR[6][6], parentC[6][6];
    bool closed[6][6]={};

    for(int i=0;i<6;i++)
        for(int j=0;j<6;j++)
            g[i][j]=INF, parentR[i][j]=-1;

    priority_queue<
        tuple<int,int,int>,
        vector<tuple<int,int,int>>,
        greater<tuple<int,int,int>>
    > open;

    g[0][0]=0;
    open.push({h(0,0),0,0});

    while(!open.empty()) {
        auto [f,r,c]=open.top();
        open.pop();

        if(closed[r][c]) continue;
        closed[r][c]=true;

        cout<<"Expanded: ("<<r<<","<<c<<")\n";

        if(make_pair(r,c)==goal) break;

        for(int d=0;d<4;d++) {
            int nr=r+dr[d], nc=c+dc[d];

            if(nr>=0&&nr<6&&nc>=0&&nc<6&&
               grid[nr][nc]==0&&!closed[nr][nc]) {

                int newG=g[r][c]+1;
                if(newG<g[nr][nc]) {
                    g[nr][nc]=newG;
                    parentR[nr][nc]=r;
                    parentC[nr][nc]=c;
                    open.push({newG+h(nr,nc),nr,nc});
                }
            }
        }
    }

    if(g[5][5]==INF) {
        cout<<"No path found";
        return 0;
    }

    vector<pair<int,int>> path;
    int r=5,c=5;

    while(r!=-1) {
        path.push_back({r,c});
        int nr=parentR[r][c], nc=parentC[r][c];
        r=nr; c=nc;
    }

    reverse(path.begin(),path.end());

    cout<<"\nOptimal Path:\n";
    for(auto [x,y]:path)
        cout<<"("<<x<<","<<y<<") ";

    cout<<"\nPath Cost: "<<g[5][5];
}