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

int heuristic(int r,int c) {
    return abs(r-5)+abs(c-5);
}

int main() {
    bool visited[6][6]={};
    int pr[6][6],pc[6][6];

    for(int i=0;i<6;i++)
        for(int j=0;j<6;j++)
            pr[i][j]=-1;

    priority_queue<
        tuple<int,int,int>,
        vector<tuple<int,int,int>>,
        greater<tuple<int,int,int>>
    > pq;

    pq.push({heuristic(0,0),0,0});
    visited[0][0]=true;

    bool found=false;

    while(!pq.empty()) {
        auto [h,r,c]=pq.top();
        pq.pop();

        cout<<"Expanded: ("<<r<<","<<c<<")\n";

        if(r==5&&c==5) {
            found=true;
            break;
        }

        for(int d=0;d<4;d++) {
            int nr=r+dr[d],nc=c+dc[d];

            if(nr>=0&&nr<6&&nc>=0&&nc<6&&
               grid[nr][nc]==0&&!visited[nr][nc]) {

                visited[nr][nc]=true;
                pr[nr][nc]=r;
                pc[nr][nc]=c;

                pq.push({heuristic(nr,nc),nr,nc});
            }
        }
    }

    if(!found) {
        cout<<"No path found";
        return 0;
    }

    vector<pair<int,int>> path;
    int r=5,c=5;

    while(r!=-1) {
        path.push_back({r,c});
        int nr=pr[r][c],nc=pc[r][c];
        r=nr;c=nc;
    }

    reverse(path.begin(),path.end());

    cout<<"\nGreedy Best First Path:\n";
    for(auto [x,y]:path)
        cout<<"("<<x<<","<<y<<") ";
    cout<<"\nPath Length: "<<path.size()-1;
}