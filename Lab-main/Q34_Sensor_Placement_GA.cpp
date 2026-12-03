
#include <bits/stdc++.h>
using namespace std;

const int S = 3;
const int AREA = 10;
const int R = 3;

struct Chromosome {
    vector<pair<int,int>> sensors;
    double fitness;
};

double fitness(Chromosome c) {
    int covered = 0;

    for(int x = 0; x < AREA; x++) {
        for(int y = 0; y < AREA; y++) {
            for(auto p : c.sensors) {
                int dx = x-p.first;
                int dy = y-p.second;

                if(dx*dx + dy*dy <= R*R) {
                    covered++;
                    break;
                }
            }
        }
    }

    return covered - 5*S;
}

int main() {
    srand(time(0));

    const int POP = 20;
    vector<Chromosome> pop(POP);

    for(auto &c : pop) {
        c.sensors.resize(S);

        for(auto &p : c.sensors)
            p = {rand()%AREA, rand()%AREA};

        c.fitness = fitness(c);
    }

    for(int gen = 0; gen < 50; gen++) {
        sort(pop.begin(), pop.end(),
             [](auto a, auto b) {
                 return a.fitness > b.fitness;
             });

        vector<Chromosome> next = pop;

        while(next.size() < POP) {
            Chromosome child = pop[rand()%10];
            Chromosome p = pop[rand()%10];

            // Crossover
            child.sensors[0] = p.sensors[0];

            // Mutation
            int i = rand()%S;
            child.sensors[i] = {
                rand()%AREA, rand()%AREA
            };

            child.fitness = fitness(child);
            next.push_back(child);
        }

        pop = next;
    }

    sort(pop.begin(), pop.end(),
         [](auto a, auto b) {
             return a.fitness > b.fitness;
         });

    cout << "Best Sensor Positions:\n";

    for(auto p : pop[0].sensors)
        cout << "(" << p.first << "," << p.second << ")\n";

    cout << "Coverage Fitness: " << pop[0].fitness;

    return 0;
}
