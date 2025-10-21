#include "Player.h"
#include <iostream>

// default constructor
Player::Player() : ID(0), firstName(""), lastName(""), numStat(0) {
    for (int i = 0; i < 20; ++i) {
        memberData[i] = 0;
    }
}

// sets player stats from an array
int Player::setStats(float* stats, int statSize) {
    if (statSize > 20) {
        return 1; // error, too many stats
    }
    for (int i = 0; i < statSize; ++i) {
        memberData[i] = stats[i];
    }
    numStat = statSize;
    return 0;
}

// updates a player's stats by adding new values
int Player::updateStats(float* newData, int statSize) {
    if (statSize > numStat) {
        return 1; // error, new stat count exceeds numStat
    }
    for (int i = 0; i < statSize; ++i) {
        memberData[i] += newData[i];
    }
    return 0;
}

// prints player data to output stream
void Player::printPlayer(std::ostream& out) {
    out << ID << "\t" << firstName << "\t" << lastName;
    for (int i = 0; i < numStat; ++i) {
        out << "\t" << memberData[i]; 
    }
    out << std::endl;
}

// sets a players attributes
int Player::setAll(int num, std::string fname, std::string lname, float* stats, int statSize) {
    if (statSize > 20) {
        return 1; // error, too many stats
    }
    ID = num;
    firstName = fname;
    lastName = lname;
    numStat = statSize;
    return setStats(stats, statSize);
}
