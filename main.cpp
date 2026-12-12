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
        int getTies() const { return ties; }

        void addWin() { wins++; }
        void addLoss() { losses++; }
        void addTie() { ties++; }

        // calculate win percentage (each tie as half a win)
        double getWinPercentage() const {
            int totalGames = wins + losses + ties;

            if (totalGames == 0) {
                return 0.0;
            }

            return (wins + 0.5 * ties) / totalGames;
        }

        // define team ranking for priority queue
        // rank by winning percentage, then wins, then lowest team ID
        bool operator<(const Team &other) const {
            if (getWinPercentage() != other.getWinPercentage()) {
                return getWinPercentage() < other.getWinPercentage();
            }

            if (wins != other.wins) {
                return wins < other.wins;
            }

            return id > other.id;
        }
};

// represents a scheduled game using IDs of both teams
struct Game {
    int homeTeamId;
    int awayTeamId;
};

// function prototypes
void displayTeams(const vector<Team>& teams);
// generate hash index for positive team IDs
int gen_hash_index(int id);
int findTeamIndex(const vector<Team>& teams, 
                  const map<int, list<int> >& teamLookup,
                  int id);
void scheduleGame(const vector<Team>& teams, 
                  const map<int, list<int> >& teamLookup,
                  queue<Game>& upcomingGames);
void displayUpcomingGames(const vector<Team>& teams, 
                          const map<int, list<int> >& teamLookup,
                          queue<Game> upcomingGames);
void recordGameResult(vector<Team>& teams,
                      const map<int, list<int> >& teamLookup,
                      queue<Game>& upcomingGames);
void displayStandings(const vector<Team>& teams);


int main() {
    // store all teams and records
    vector<Team> teams;
    // hash table that maps hash indices to team vector indices
    map<int, list<int> > teamLookup;
    // store scheduled games in FIFO order
    queue<Game> upcomingGames;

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

        // calculate hash index and store the team's vector index
        int hashIndex = gen_hash_index(id);
        int teamIndex = teams.size() - 1;
        teamLookup[hashIndex].push_back(teamIndex);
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

        // check for valid menu input
        if (cin.fail()) {
            if (cin.eof()) {
                break;
            }

            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInvalid input. Enter a number." << endl;
            continue;
        }

        // process selection
        switch (menuChoice) {
            case 1: {
                displayTeams(teams);
                break;
            }
            case 2: {
                int searchId;

                cout << "Enter team ID: ";
                cin >> searchId;

                // check for invalid team ID input
                if (cin.fail()) {
                    if (!cin.eof()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }
                    cout << "\nInvalid input. Enter a number." << endl;
                    break;
                }

                int index = findTeamIndex(teams, teamLookup, searchId);

                if (index == -1) {
                    cout << "Team not found." << endl;
                } else {
                    cout << "\n====== TEAM INFORMATION ======" << endl;
                    cout << "ID: " << teams[index].getId() << endl;
                    cout << "Name: " << teams[index].getName() << endl;
                    cout << "Wins: " << teams[index].getWins() << endl;
                    cout << "Losses: " << teams[index].getLosses() << endl;
                    cout << "Ties: " << teams[index].getTies() << endl;
                }
                break;
            }
            case 3: {
                scheduleGame(teams, teamLookup, upcomingGames);
                break;
            }
            case 4: {
                displayUpcomingGames(teams, teamLookup, upcomingGames);
                break;
            }
            case 5: {
                recordGameResult(teams, teamLookup, upcomingGames);
                break;
            }
            case 6: {
                displayStandings(teams);
                break;
            }
            case 7: {
                cout << "\nThank you for using our Softball League Manager!" << endl;
                break;
            }
            default:
                cout << "\nInvalid choice. Try again." << endl;
        }
    } while (menuChoice != 7);

    return 0;
}

// function definitions
void displayTeams(const vector<Team>& teams) {
    // display formatted column headings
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

int findTeamIndex(const vector<Team>& teams, 
                  const map<int, list<int> >& teamLookup,
                  int id) {
    int hashIndex = gen_hash_index(id);

    auto it = teamLookup.find(hashIndex);

    if (it != teamLookup.end()) {
        // search bucket for matching team ID, multiple teams may share same hash index
        for (int teamIndex : it->second) {
            if (teams[teamIndex].getId() == id) {
                return teamIndex;
            }
        }
    }
    // return -1 if requested team doesn't exist
    return -1;
}

void scheduleGame(const vector<Team>& teams, 
                  const map<int, list<int> >& teamLookup,
                  queue<Game>& upcomingGames) {
    
    int homeId, awayId;

    cout << "Enter home team ID: ";
    cin >> homeId;

    // validate home team ID input
    if (cin.fail()) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Invalid input. Enter a number." << endl;
        return;
    }

    cout << "Enter away team ID: ";
    cin >> awayId;

    // validate away team ID input
    if (cin.fail()) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Invalid input. Enter a number." << endl;
        return;
    }

    int homeIndex = findTeamIndex(teams, teamLookup, homeId);
    int awayIndex = findTeamIndex(teams, teamLookup, awayId);

    // verify both teams exist
    if (homeIndex == -1 || awayIndex == -1) {
        cout << "Invalid team ID." << endl;
        return;
    }
    
    // prevent a team from playing itself
    if (homeId == awayId) {
        cout << "A team can't play itself." << endl;
        return;
    }

    // create and insert game into the queue
    Game game;
    game.homeTeamId = homeId;
    game.awayTeamId = awayId;

    upcomingGames.push(game);

    cout << "\nGame successfully scheduled!" << endl;
    cout << teams[awayIndex].getName() << " vs "
         << teams[homeIndex].getName() << endl;
}

// pass the queue by value so displaying games doesn't remove them from the original queue
void displayUpcomingGames(const vector<Team>& teams, 
                          const map<int, list<int> >& teamLookup,
                          queue<Game> upcomingGames) {
    
    if (upcomingGames.empty()) {
        cout << "No upcoming games scheduled." << endl;
        return;
    }

    cout << "\n========== UPCOMING GAMES ==========" << endl;

    int gameNumber = 1;

    while (!upcomingGames.empty()) {
        Game game = upcomingGames.front();

        int homeIndex = findTeamIndex(teams, teamLookup, game.homeTeamId);
        int awayIndex = findTeamIndex(teams, teamLookup, game.awayTeamId);

        cout << "Game " << gameNumber << ": "
             << teams[awayIndex].getName() << " vs "
             << teams[homeIndex].getName() << endl;

        upcomingGames.pop();
        gameNumber++;
    }

    cout << string(40, '-') << endl;
    cout << "Total upcoming games: " << gameNumber - 1 << endl;
}

// Record the result of the next scheduled game
void recordGameResult(vector<Team>& teams,
                      const map<int, list<int> >& teamLookup,
                      queue<Game>& upcomingGames) {

    // Check if there are any scheduled games
    if (upcomingGames.empty()) {
        cout << "No upcoming games scheduled." << endl;
        return;
    }

    // Retrieve the next scheduled game
    Game game = upcomingGames.front();

    int homeIndex = findTeamIndex(teams, teamLookup, game.homeTeamId);
    int awayIndex = findTeamIndex(teams, teamLookup, game.awayTeamId);

    cout << "\n===== RECORD GAME RESULT =====" << endl;
    cout << teams[awayIndex].getName() << " vs. "
         << teams[homeIndex].getName() << endl;

    int homeScore, awayScore;

    cout << "Enter " << teams[homeIndex].getName() << " score: ";
    cin >> homeScore;

    // validate home score input
    if (cin.fail()) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Invalid input. Enter a number." << endl;
        return;
    }

    cout << "Enter " << teams[awayIndex].getName() << " score: ";
    cin >> awayScore;

    // validate away score input
    if (cin.fail()) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Invalid input. Enter a number." << endl;
        return;
    }

    // Prevent negative scores
    if (homeScore < 0 || awayScore < 0) {
        cout << "Scores cannot be negative." << endl;
        return;
    }

    // Determine the result and update team records
    if (homeScore > awayScore) {
        teams[homeIndex].addWin();
        teams[awayIndex].addLoss();

        cout << teams[homeIndex].getName() << " wins!" << endl;
    } else if (awayScore > homeScore) {
        teams[awayIndex].addWin();
        teams[homeIndex].addLoss();

        cout << teams[awayIndex].getName() << " wins!" << endl;
    } else {
        teams[homeIndex].addTie();
        teams[awayIndex].addTie();

        cout << "The game ended in a tie." << endl;
    }

    // Remove the completed game from the queue
    upcomingGames.pop();

    cout << "Game result successfully recorded!" << endl;
}

// rank and display teams using a priority queue
void displayStandings(const vector<Team>& teams) {
    // rebuild priority queue using most recent records
    priority_queue<Team> standings;

    // insert all teams into the priority queue
    for (const Team& team : teams) {
        standings.push(team);
    }

    cout << "\n========= LEAGUE STANDINGS ==========" << endl;

    cout << left << setw(6) << "Rank"
         << setw(8) << "ID"
         << setw(16) << "Name"
         << right << setw(6) << "Wins"
         << setw(8) << "Losses"
         << setw(6) << "Ties"
         << setw(10) << "Win %" << endl;

    cout << string(60, '-') << endl;

    int rank = 1;

    while (!standings.empty()) {
        Team team = standings.top();

        cout << left << setw(6) << rank
             << setw(8) << team.getId()
             << setw(16) << team.getName()
             << right << setw(6) << team.getWins()
             << setw(8) << team.getLosses()
             << setw(6) << team.getTies()
             << setw(9) << fixed << setprecision(2)
             << team.getWinPercentage() * 100 << "%" << endl;

        standings.pop();
        rank++;
    }
    cout << string(60, '-') << endl;
}