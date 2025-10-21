#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>

class Player {
private:
    int ID;                // Player number
    std::string firstName; // Player first name
    std::string lastName;  // Player last name
    float memberData[20];  // Stats array, max size 20
    int numStat;           // Number of stats, should be less than or equal to 20

public:
    // Default constructor
    Player();

int getID() {
    return ID;
}
    
    /***
     * int setStats(float* stats, int statSize)
     * Sets a players stats
     * Parameters:
     * stats : a pointer, in this case to the first element of an array. Should be a temporary array to store values from old.txt
     * statSize : # of stats in a file, not including first or last name or player ID
     * Returns:
     * 0 if memberData was successfully populated, 1 if an error occured
     */
    int setStats(float* stats, int statSize);
    
    /***
     * int updateStats(float* newData, int statSize)
     * Updates a players stats
     * Parameters:
     * newData : a pointer, in this case to the first element of an array. Should be a temporary array to store values from updated.txt
     * statSize : # of stats in a file, not including first or last name or player ID
     * Returns:
     * 0 if memberData was successfully updated, 1 if an error occured
     */
    int updateStats(float* newData, int statSize);
    
    /***
     * void printPlayer(std::ostream& out)
     * Prints the players stats to an output file
     * Parameters:
     * out : the name of the output file or terminal, wherever the player is being printed
     */
    void printPlayer(std::ostream& out);
    
    /***
     * int setAll(int num, std::string fname, std::string lname, float* stats, int statSize)
     * sets all the attributes for a player, including first and last name and ID
     * Parameters:
     * fname : the first name of a player
     * lname : the last name of a player
     * stats : the stats of a player
     * statSize : the # of stats present in the file not including first or last name or player ID
     */
    int setAll(int num, std::string fname, std::string lname, float* stats, int statSize);
};

#endif // PLAYER_H
