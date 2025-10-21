#include <stdio.h>
#include <stdlib.h>
#include "team_member.h"

char* load_data(int size, TeamMember theTeam[], char* filename, int numStats) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return NULL; //error checking
    }

    // allocate memory on heap for header line
    char* header = (char*)malloc(200 * sizeof(char));
    if (!header) {
        printf("Memory allocation failed\n");
        fclose(file);
        return NULL;
    }

    fgets(header, 200, file);  // read header line

    for (int i = 0; i < size; i++) {
        fscanf(file, "%d %49s %49s", &theTeam[i].ID, theTeam[i].firstName, theTeam[i].lastName);

        theTeam[i].memberData = (int*)malloc(numStats * sizeof(int)); //allocate space for numStats * int(size) requirement
            if (!theTeam[i].memberData) {
            printf("Memory allocation failed\n"); //error checking
            free(header);
            fclose(file);
            return NULL;
            }

        for (int j = 0; j < numStats; j++) {
            if (fscanf(file, "%d", &theTeam[i].memberData[j]) != 1) { //populate the array on the heap until true condition is met
                printf("Error reading stat %d for player %d\n", j, i);
                free(header);
                fclose(file); //error checking
                return NULL;
            }
        }
    }
    fclose(file);
    return header;
}


char* add_data(int size, TeamMember theTeam[], char* filename, int numStats) {
    FILE* file = fopen(filename, "r");
    if (!file) return NULL;  // file couldn't be opened

    // allocate memory for file header
    char* header = (char*)malloc(200 * sizeof(char));
    if (!header) {
        fclose(file);
        return NULL;
    }

    fgets(header, 200, file);  // read file header

    int id;
    char firstName[50];
    char lastName[50];

    while (fscanf(file, "%d %49s %49s", &id, firstName, lastName) == 3) {
        for (int i = 0; i < size; i++) {  
            if (theTeam[i].ID == id) {  //check for ID equality before changing values
                for (int j = 0; j < numStats; j++) {
                    int newStat;
                    fscanf(file, "%d", &newStat);
                    theTeam[i].memberData[j] += newStat;  // modify values stored on the heap in theTeam[]
                }
            }
        }
    }
    fclose(file);
    return header;  // return newData file header
}

void print_data(int size, TeamMember theTeam[], char* filename, int numStats, char* firstLine) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    fprintf(file, "%s", firstLine); // print header
    for (int i = 0; i < size; i++) {
        fprintf(file, "%d\t%s\t%s", theTeam[i].ID, theTeam[i].firstName, theTeam[i].lastName); //print first 3 stats
        for (int j = 0; j < numStats; j++) {
            fprintf(file, "\t%d", theTeam[i].memberData[j]); //print numerical stats
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

void free_memory(TeamMember theTeam[], int size) {
    for (int i = 0; i < size; i++) { //for loop to free the data for each struct on the heap
        free(theTeam[i].memberData);
    }
}


