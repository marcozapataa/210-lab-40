#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
#include <map>
#include <list>
#include <queue>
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

// function prototypes
void displayTeams(const vector<Team>& teams);
int gen_hash_index(int id);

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

    int menuChoice = 0;

    do {
        // display menu and get user input
        cout << "\n====== SOFTBALL LEAGUE MANAGER ======" << endl;
        cout << "1. Display all teams" << endl;
        cout << "2. Search for a team" << endl;
        cout << "3. Schedule a game" << endl;
        cout << "4. Display upcoming games" << endl;
        cout << "5. Record next game results" << endl;
        cout << "6. Display league standings" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter choice > ";
        cin >> menuChoice;

        // process selection
        switch (menuChoice) {
            case 1: {
                displayTeams(teams);
                break;
            }
            case 2: {
                cout << "Coming Soon" << endl;
                break;
            }
            case 3: {
                cout << "Coming Soon" << endl;
                break;
            }
            case 4: {
                cout << "Coming Soon" << endl;
                break;
            }
            case 5: {
                cout << "Coming Soon" << endl;
                break;
            }
            case 6: {
                cout << "Coming Soon" << endl;
                break;
            }
            case 7: {
                cout << "\nThank you for using our Softball League Manager!" << endl;
                break;
            }
            default:
                cout << "\nInvalid choice. Try again." << endl;
        }
    }while (menuChoice != 7);

    return 0;
}

// function definitions
void displayTeams(const vector<Team>& teams) {
    // display formated columns headings
    cout << "\n======== REGISTERED TEAMS ========" << endl;
    cout << left << setw(8) << "ID"
         << setw(16) << "Name";
    cout << right << setw(8) << "Wins"
         << setw(8) << "Losses"
         << setw(8) << "Ties" << endl;
    cout << string(48, '-') << endl;

    // iterate through the vector and display each team's info
    for (const Team& team : teams) {
        cout << left << setw(8) << team.getId()
             << setw(16) << team.getName();
        cout << right << setw(8) << team.getWins()
             << setw(8) << team.getLosses()
             << setw(8) << team.getTies() << endl;
    }

    cout << string(48, '-') << endl;
    cout << "Total number of teams: " << teams.size() << endl;
}

int gen_hash_index(int id) {
    return id % 10;
}