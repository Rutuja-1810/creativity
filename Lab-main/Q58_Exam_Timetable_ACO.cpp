#include <bits/stdc++.h>
using namespace std;

int main() {
    const int N=5, S=4, ants=40, iterations=100;

    // 1 means two subjects have common students.
    int conflict[N][N]={
        {0,1,0,0,0},
        {1,0,0,1,0},
        {0,0,0,1,1},
        {0,1,1,0,0},
        {0,0,1,0,0}
    };

    double pher[N][S];
    for(auto &r:pher) fill(r,r+S,1.0);

    vector<int> best;
    int bestConflicts=INT_MAX;

    for(int it=0;it<iterations;it++) {
        for(int a=0;a<ants;a++) {
            vector<int> slot(N);
            for(int i=0;i<N;i++) {
                double total=0;
                for(int s=0;s<S;s++) total+=pher[i][s];
                double x=(double)rand()/RAND_MAX*total;
                slot[i]=S-1;
                for(int s=0;s<S;s++) {
                    x-=pher[i][s];
                    if(x<=0) {slot[i]=s;break;}
                }
            }

            int errors=0;
            for(int i=0;i<N;i++)
                for(int j=i+1;j<N;j++)
                    if(conflict[i][j]&&slot[i]==slot[j])
                        errors++;

            if(errors<bestConflicts) {
                bestConflicts=errors;
                best=slot;
            }

            for(auto &r:pher)
                for(double &x:r) x*=0.8;

            for(int i=0;i<N;i++)
                pher[i][slot[i]]+=1.0/(1+errors);
        }
    }

    string subject[N]={"AI","CN","DBMS","OS","ML"};
    cout<<"Optimized Examination Timetable:\n";
    for(int i=0;i<N;i++)
        cout<<subject[i]<<" -> Time Slot "<<best[i]+1<<"\n";

    cout<<"Number of Conflicts: "<<bestConflicts;
}