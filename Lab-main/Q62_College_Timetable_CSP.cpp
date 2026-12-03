#include <bits/stdc++.h>
using namespace std;

const int N=5, S=4, R=3;

string course[N]={"AI","CN","DBMS","OS","ML"};
int faculty[N]={0,1,0,2,1};
int group[N]={0,0,1,1,2};

int slot[N],room[N];
bool assigned[N]={};

bool isSafe(int c,int s,int r) {
    for(int i=0;i<N;i++) {
        if(assigned[i] && slot[i]==s) {
            if(faculty[i]==faculty[c]) return false;
            if(group[i]==group[c]) return false;
            if(room[i]==r) return false;
        }
    }
    return true;
}

// Select unassigned course using MRV
int selectMRV() {
    int best=-1,minOptions=INT_MAX;

    for(int i=0;i<N;i++) {
        if(assigned[i]) continue;

        int count=0;
        for(int s=0;s<S;s++)
            for(int r=0;r<R;r++)
                if(isSafe(i,s,r)) count++;

        if(count<minOptions) {
            minOptions=count;
            best=i;
        }
    }
    return best;
}

bool solve(int count) {
    if(count==N) return true;

    int c=selectMRV();
    if(c==-1) return false;

    for(int s=0;s<S;s++) {
        for(int r=0;r<R;r++) {
            if(isSafe(c,s,r)) {
                slot[c]=s;
                room[c]=r;
                assigned[c]=true;

                if(solve(count+1)) return true;

                assigned[c]=false;
            }
        }
    }
    return false;
}

int main() {
    if(solve(0)) {
        cout<<"CSP Timetable Solution:\n";

        for(int i=0;i<N;i++) {
            cout<<course[i]
                <<" -> Slot "<<slot[i]+1
                <<", Classroom "<<room[i]+1<<"\n";
        }
    }
    else {
        cout<<"No valid timetable exists";
    }
}