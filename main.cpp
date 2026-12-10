#include <iostream>
#include <string>
#include <fstream>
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

int main() {
    // create vector to store softball teams and records
    vector<Team> teams;

    // open data file and check for errors
    ifstream inputFile("data.txt");

    if (!inputFile.is_open()) {
        cout << "File couldn't open" << endl;
        return 1;
    }

    string name;
    int id, wins, losses, ties;

    // read team records and insert them into the vector
    while (inputFile >> name >> id >> wins >> losses >> ties) {
        Team team(name, id, wins, losses, ties);
        teams.push_back(team);
    }
    inputFile.close();

    // display the number of teams loaded
    cout << "Successfully loaded " << teams.size() << " teams." << endl;
}