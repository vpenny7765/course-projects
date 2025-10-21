#include <stdio.h>
#include <stdlib.h>
#include "analysis_functions.h"

int load_data(int numRows, int numCols, int team_data[][numCols], char *fileName) {
    FILE *file = fopen(fileName, "r");  // open file
    if (file == NULL) {
        printf("Error: Cannot open file %s\n", fileName); // error checking  
    }

    int year; // store the year of data that was loaded
    fscanf(file, "Year: %d\n", &year); // get the year

    // input data into 2d array
    for (int i = 0; i < numRows; i++) {
        fscanf(file, "%d %d %d %d",
               &team_data[i][0],  // away team
               &team_data[i][1],  // home team
               &team_data[i][2],  // away score
               &team_data[i][3]); // home score
    }

    fclose(file); 
    return year;
}

void findTotals(int numTeams, int totals[], int dataRows, int dataCol, int team_data[][dataCol]) {
    // initialize all totals to 0
    for (int i = 0; i < numTeams; i++) {
        totals[i] = 0;
    }

    // process each match result
    for (int i = 0; i < dataRows; i++) {
        int awayTeam = team_data[i][0] - 1; 
        int homeTeam = team_data[i][1] - 1;
        
        int awayScore = team_data[i][2];
        int homeScore = team_data[i][3];

        totals[awayTeam] += awayScore;
        totals[homeTeam] += homeScore;
    }
}


void findWins(int numTeams, int wins[], int dataRows, int dataCol, int team_data[][dataCol]) {
    // initialize all wins to 0
    for (int i = 0; i < numTeams; i++) {
        wins[i] = 0;
    }

    // go through each match and determine wins for each team
    for (int i = 0; i < dataRows; i++) {
        int awayTeam = team_data[i][0] - 1;
        int homeTeam = team_data[i][1] - 1;
        int awayScore = team_data[i][2];
        int homeScore = team_data[i][3];

        if (awayScore > homeScore) {
            wins[awayTeam]++;  // away team win
        } else if (homeScore > awayScore) {
            wins[homeTeam]++;  // home team wins
        } else {
            // tie, both teams get the win
            wins[awayTeam]++;
            wins[homeTeam]++;
        }
    }
}

int findTop(int numRows, int wins[], int totals[], int is_top[]) {
    int maxWins = 0;
    int maxPoints = 0;
    int tieFlag = 1;  // assume there is one winner initially

    // find the highest value in wins[]
    for (int i = 0; i < numRows; i++) {
        if (wins[i] > maxWins) {
            maxWins = wins[i];
        }
    }

    // find the corresponding team with that win value
    for (int i = 0; i < numRows; i++) {
        is_top[i] = (wins[i] == maxWins) ? 1 : 0;
    }

    // if multiple teams are found with the same win #, use points as a tiebreaker
    int numTopTeams = 0;
    for (int i = 0; i < numRows; i++) {
        if (is_top[i]) {
            numTopTeams++;
            if (totals[i] > maxPoints) {
                maxPoints = totals[i];
            }
        }
    }

    // clear out teams that dont qualify
    for (int i = 0; i < numRows; i++) {
        if (is_top[i] && totals[i] < maxPoints) {
            is_top[i] = 0;
        }
    }

    // get # of remaining top teams
    int finalTopTeams = 0;
    for (int i = 0; i < numRows; i++) {
        if (is_top[i]) {
            finalTopTeams++;
        }
    }

    // determine if there is a tie
    if (finalTopTeams > 1) {
        tieFlag = 2;
    }

    return tieFlag;
}

