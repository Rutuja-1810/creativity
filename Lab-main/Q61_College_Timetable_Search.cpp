#include <bits/stdc++.h>
using namespace std;

const int N=5, S=4, R=3;

string course[N]={"AI","CN","DBMS","OS","ML"};
int faculty[N]={0,1,0,2,1};
int group[N]={0,0,1,1,2};

int slot[N],room[N];

bool isSafe(int c,int s,int r) {
    for(int i=0;i<c;i++) {
        if(slot[i]==s) {
            if(faculty[i]==faculty[c]) return false;
            if(group[i]==group[c]) return false;
            if(room[i]==r) return false;
        }
    }
    return true;
}

bool solve(int c) {
    if(c==N) return true;

    for(int s=0;s<S;s++) {
        for(int r=0;r<R;r++) {
            if(isSafe(c,s,r)) {
                slot[c]=s;
                room[c]=r;

                if(solve(c+1)) return true;
            }
        }
    }
    return false;
}

int main() {
    if(solve(0)) {
        cout<<"Valid Timetable:\n";
        for(int i=0;i<N;i++) {
            cout<<course[i]
                <<" -> Slot "<<slot[i]+1
                <<", Classroom "<<room[i]+1<<"\n";
        }
    }
    else {
        cout<<"No valid timetable found";
    }
}