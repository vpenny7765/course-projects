#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "team_member.h"

int main(int argc, char* argv[]) {
    if (argc != 6) {
        printf("Missing command line arguments\n");
        printf("\n./teamData oldData.txt newData.txt outName.txt numStats numPlayers\n");
        return 1;
    }

    char* oldFile = argv[1]; //get user args
    char* newFile = argv[2];
    char* outFile = argv[3];
    int numStats = atoi(argv[4]);
    int numPlayers = atoi(argv[5]);

    TeamMember theTeam[numPlayers];

    // load data and get the oldData file header
    char* firstLine = load_data(numPlayers, theTeam, oldFile, numStats);
    if (!firstLine) {
        return 1;  //error
    }

    // add new data and get the newData file header
    char* newHeader = add_data(numPlayers, theTeam, newFile, numStats);
    if (!newHeader) {
        printf("Error loading new data.\n");
        free(firstLine);
        return 1; //error
    }

    // compare headers to ensure data will be written properly
    if (strcmp(firstLine, newHeader) != 0) {
        printf("Error: Headers in oldData.txt and newData.txt do not match!\n");
        free(firstLine);
        free(newHeader);
        return 1; //error
    }

    // write final results to file
    print_data(numPlayers, theTeam, outFile, numStats, firstLine);

    // free memory from the heap
    free(firstLine);
    free(newHeader);
    free_memory(theTeam, numPlayers);

    return 0;
}
