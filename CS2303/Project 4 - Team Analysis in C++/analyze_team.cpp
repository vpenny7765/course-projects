#include "Player.h"
#include <iostream>
#include <fstream>
using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 6) {
        cout << "Missing command line arguments\n"; // verify user input before program continues to run
        cout << "\n./teamData oldData.txt newData.txt outName.txt numStats numPlayers\n";
        return 1;
    }

    string oldFile = argv[1];
    string newFile = argv[2];
    string outFile = argv[3]; // assign arguments
    int numStats = stoi(argv[4]);
    int numPlayers = stoi(argv[5]);

    if (numStats > 20) { // make sure numStats is less than 20
        cout << "Too many player stats for this program (max of 20).\n";
        return 1;
    }

    Player theTeam[numPlayers]; // create an array to hold players

    ifstream oldData(oldFile); // input stream from oldData.txt (read)
    if (!oldData) {
        cout << "Error opening file: " << oldFile << "\n"; // error opening oldData.txt
        return 1;
    }
    
    string header;
    getline(oldData, header); // get the first line (the header) from oldData.txt
    
    for (int i = 0; i < numPlayers; ++i) {
        int id;
        string first, last;
        float stats[20];
        oldData >> id >> first >> last; // assign ID, first and last name to a Player and a float array of their stats
        for (int j = 0; j < numStats; ++j) { // populate the stats array
            oldData >> stats[j];
        }
        theTeam[i].setAll(id, first, last, stats, numStats); // set each iteration of player to have their own respective stats
    }
    oldData.close(); //close oldData when done reading

    ifstream newData(newFile); // input stream from newData.txt
    if (!newData) {
        cerr << "Error opening file: " << newFile << "\n"; // error
        return 1;
    }
    getline(newData, header); //get the header from newData.txt
    
    while (true) {
        int id;
        std::string first, last;
        float stats[20];
        if (!(newData >> id >> first >> last)) {
            break; // stop if no more data is present
        }
        for (int j = 0; j < numStats; ++j) { // populate the temp array to add to a players stats
            newData >> stats[j];
        }
        
        for (int i = 0; i < numPlayers; ++i) {
            if (theTeam[i].getID() == id) {
                theTeam[i].updateStats(stats, numStats);
                break; // stop searching if a player has been updated (same ID)
            }
        }
    }
    newData.close(); // close newData when done
    
    ofstream output(outFile); // output stream to output.txt
    if (!output) {
        cout << "Error opening file: " << outFile << "\n"; // error
        return 1;
    }
    output << header << "\n"; // print the header first
    for (int i = 0; i < numPlayers; ++i) {
        theTeam[i].printPlayer(output); // print each player's stats
    }
    output.close(); // close when done
    
    return 0;
}