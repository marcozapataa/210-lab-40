#include <iostream>
#include <string>
#include <fsteam>
#include <vector>
#include <iomanip>
using namespace std;

class Team {
    private:
        string name;
        int id;
        int wins;
        int losses;
        int ties;

    public:
        Team(string n, int i, int w, int l, int t) {
            name = n;
            id = i;
            wins = w;
            losses = l;
            ties = t;
        }

        string getName() const { return name; }
        int getId() const { return id; }
        int getWins() const { return wins; }
        int getLosses() const { return losses; }
        int getTies () const { return ties; }
};