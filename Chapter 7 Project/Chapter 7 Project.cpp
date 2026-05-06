#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

bool getTeams(string filename, vector<string>& vector);
int findWinner(string team);

vector<string> teams;
vector<string> winners;
string userTeam;
string teamFile = "Teams.txt";
string winnerFile = "WorldSeriesWinners.txt";

int main()
{
    int sentinel = 0;

    if (!getTeams(teamFile, teams)) {
        return 2;
    }
    else {
        getTeams(winnerFile, winners);

        for (int i = 0; i < size(teams); i++) {
            cout << teams[i] << endl;
        }
    }


    while (sentinel == 0) {
        cout << endl << "Enter the name of a team ('quit' to exit program):" << endl;
        getline(cin, userTeam);
        if (userTeam == "quit") {
            sentinel = 1;
        }
        else {
            cout << "The " << userTeam << " have won the World Series " << findWinner(userTeam) << " times.";
        }
    }
    return 0;
}

// Reads the teams file to a vector
bool getTeams(string filename, vector<string>& vector) {
    fstream inFile(filename);
    string teamName;

    // validates input
    if (!inFile) {
        cout << "Error reading document, please restart program.";
        return false;
    }

    // reads the file to the vector
    while (getline(inFile, teamName)) {
        
        vector.push_back(teamName);
    }
    return true;
}

// Reads team vector to find # of times won
int findWinner(string team) {
    int teamWins = 0;


    for (int i = 0; i < size(winners); i++) {
        if (team == winners[i]) {
            teamWins++;
        }
    }
    
    return teamWins;
}