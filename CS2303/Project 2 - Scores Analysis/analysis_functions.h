#ifndef ANALYSIS_FUNCTIONS_H
#define ANALYSIS_FUNCTIONS_H

#include<stdio.h>

/***
 * int load_data(int numRows, int numCols, int team_data[][numCols], char *fileName)
 * Loads data from an input file populating a 2d array based on the year found in the file
 * Parameters:
 * numRows : the number of rows to scan in the file
 * numCols : number of columns to scan in a file (should be four)
 * team_data[][numCols] : stores data for a single year
 * *filename : the name of the file to process data from.
 * Returns:
 * an integer representing the year that was processed.
 */
int load_data(int numRows, int numCols, int team_data[][numCols], char *fileName);

/***
 * void findTotals(int numTeams, int totals[], int dataRows, int dataCol, int team_data[][dataCol])
 * Searches through the 2d array team_data and specifically populates totals[]
 * with total annual points scored by a team.
 * Parameters:
 * numTeams : the number of teams that played in a year
 * totals[] : an array to store total points scored by each team. index 0 would be team 1, index 1 would be 2 etc.
 * dataRows : the amount of rows in the file to process
 * dataCol : the amount of columns in the file to process
 * team_data[][dataCol] : the 2d array which holds all the teams and scores for each year
 */
void findTotals(int numTeams, int totals[], int dataRows, int dataCol, int team_data[][dataCol]);

/***
 * void findWins(int numTeams, int wins[], int dataRows, int dataCol, int team_data[][dataCol])
 * Searches through the 2d array team_data and specifically populates wins[]
 * with total annual wins for a team.
 * Parameters:
 * numTeams : the number of teams that played in a year
 * wins[] : an array to store total wins for each team. index 0 would be team 1, index 1 would be 2 etc.
 * dataRows : the amount of rows in the file to process
 * dataCol : the amount of columns in the file to process
 * team_data[][dataCol] : the 2d array which holds all the teams and scores for each year
 */
void findWins(int numTeams, int wins[], int dataRows, int dataCol, int team_data[][dataCol]);

/***
 * int findTop(int numRows, int wins[], int totals[], int is_top[])
 * Uses data in wins[] to determine the top team for that year, if there is a tie in wins
 * data from totals[] will be used as a tiebreaker. If a tie still remains, return 2 indicating a tie. 1 otherwise
 * Parameters:
 * numRows : the number of rows to process
 * wins[] : an array that has the wins data for every team during a year
 * totals[] : an array that has the total points scored by each individual team during a year
 * is_top[] : array that stores the results of a team, 0 = not top team, 1 = top team.
 * Returns:
 * an integer of 1 or 2 to determine if there was a tie
 */
int findTop(int numRows, int wins[], int totals[], int is_top[]);






#endif //ANALYSIS_FUNCTIONS_H