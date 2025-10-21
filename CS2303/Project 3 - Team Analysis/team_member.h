#ifndef TEAM_MEMBER_H
#define TEAM_MEMBER_H

typedef struct { 
    int ID; //the team members id
    char lastName[50]; //the team members last name
    char firstName[50]; //the team members first name
    int* memberData; //points to an array of data for a team member
} TeamMember;

/***
 * load_data(int size, TeamMember theTeam[], char* name, int numStats)
 * Get data from input file and use dynamic memory allocation to store these values
 * Parameters:
 * size : the number of team members present in the oldData file
 * theTeam[] : array containing TeamMember structs
 * name : the name of the file to load data from
 * numStats : the number of stats (not including ID or any part of name) in the file
 * Returns:
 * The headerline of the file to ensure proper usage with print_data. This headerline
 * is stored on the heap, so free must be called after usage.
 */
char* load_data(int size, TeamMember theTeam[], char* name, int numStats);

/***
 * add_data(int size, TeamMember theTeam[], char* name, int numStats)
 * Gets data from the new data file and adds onto existing data on the heap through theTeam[]
 * Parameters:
 * size : the number of team members present in the newData file
 * theTeam[] : array containing teamMember structs
 * name : the name of the newData file
 * numStats : the number of stats (not including ID or any part of name) in the file
 * Returns:
 * the headerline of the file to ensure future usage with load_data. Free must be called
 * after usage.
 */
char* add_data(int size, TeamMember theTeam[], char* name, int numStats);

/***
 * print_data(int size, TeamMember theTeam[], char* fileName, int numStats, char* firstLine)
 * Reads memory off of the heap through theTeam[] and outputs to fileName.
 * Parameters:
 * size : number of unqiue team members in the file
 * theTeam[] : array containing teamMember structs
 * fileName : name of the output file to write in
 * numStats : number of stats that are not an ID or any part of a name
 * firstLine : the file header found previously in load_data
 */
void print_data(int size, TeamMember theTeam[], char* fileName, int numStats, char* firstLine);

/***
 * free_memory(TeamMember theTeam[], int size)
 * frees memory on the heap
 * Parameters:
 * theTeam[] : array of TeamMember structs
 * size : number of team members in theTeam[]
 */
void free_memory(TeamMember theTeam[], int size);

#endif //TEAM_MEMBER_H