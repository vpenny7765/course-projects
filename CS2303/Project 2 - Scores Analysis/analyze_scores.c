#include <stdio.h>
#include <stdlib.h>
#include "analysis_functions.h"

#define NUM_TEAMS 10   // 10 teams max is assumed
#define NUM_COLS 4     // each file should have 4 columns away, home, awayScore, homeScore
#define MAX_YEARS 10   // max years to process

int main(int argc, char *argv[]) {
    if (argc < 3) {  // one input and one output file is needed
        printf("Run the program with a list of input file, followed by the output file\n");
        printf("\n./runScores file_name.txt ... results.txt\n");
        printf("\nwhere file_name.txt ... is a list of files to process\n");
        printf("and results.txt is the name of the output file to produce.\n");
        return 1;  // exit
    }

    int numYears = argc - 2;  // number of input files or years. ./runScores and outputFile.txt is accounted for
    char *outputFile = argv[argc - 1];  // last argument is the output file

    int wins[NUM_TEAMS][MAX_YEARS] = {0};    // store total wins by each team in each year
    int totals[NUM_TEAMS][MAX_YEARS] = {0};  // store total points by each team in each year
    int years[MAX_YEARS] = {0};  // store each year for final output

    // process each year
    for (int y = 0; y < numYears; y++) {
        int team_data[45][NUM_COLS];  // assume 45 rows
        int year = load_data(45, NUM_COLS, team_data, argv[y + 1]);

        years[y] = year;  // Store year for final output

        int yearWins[NUM_TEAMS] = {0};   // temp array to store wins this year
        int yearTotals[NUM_TEAMS] = {0}; // temp array to store totals this year
        int is_top[NUM_TEAMS] = {0};     // array to mark top team(s)

        findTotals(NUM_TEAMS, yearTotals, 45, NUM_COLS, team_data);
        findWins(NUM_TEAMS, yearWins, 45, NUM_COLS, team_data);
        int tieFlag = findTop(NUM_TEAMS, yearWins, yearTotals, is_top);

        // print the top team(s) for the year
        if (tieFlag == 1) {
            for (int i = 0; i < NUM_TEAMS; i++) {
                if (is_top[i] == 1) {
                    printf("The top team of %d was Team %d.\n", year, i + 1);
                }
            }
        } else {
            printf("The top team of %d was tied between", year);
            for (int i = 0; i < NUM_TEAMS; i++) {
                if (is_top[i] == 1) {
                    printf(" Team %d", i + 1);
                }
            }
            printf(".\n");
        }

        // store results in the wins and totals for final output
        for (int i = 0; i < NUM_TEAMS; i++) {
            wins[i][y] = yearWins[i];
            totals[i][y] = yearTotals[i];
        }
    }

    // write results to output file
    FILE *file = fopen(outputFile, "w");
    if (file == NULL) {
        printf("Error: Cannot open output file %s.\n", outputFile);
        return 1;
    }

    // header of output file team# yr yr yr yr....
    fprintf(file, "Team ");
    for (int y = 0; y < numYears; y++) {
        fprintf(file, "%d ", years[y]);
    }
    for (int y = 0; y < numYears; y++) {
        fprintf(file, "%d ", years[y]);
    }
    fprintf(file, "\n");

    // writing data into output file
    for (int i = 0; i < NUM_TEAMS; i++) {
        fprintf(file, "%4d", i + 1);  // print team number
        for (int y = 0; y < numYears; y++) {
            fprintf(file, "%5d", wins[i][y]);  // print wins
        }
        for (int y = 0; y < numYears; y++) {
            fprintf(file, "%5d", totals[i][y]);  // print total points
        }
        fprintf(file, "\n");
    }

    fclose(file);  // close output file
    return 0;
}

