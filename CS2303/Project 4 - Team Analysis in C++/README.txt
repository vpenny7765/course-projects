analyze_team.cpp reads data from an oldData file and a newData file then produces
an output file with updated data.
The pseudocode and program are entirely my own.

The compile command is:
make

To recompile:
1. make clean
2. make

The run command is:
./teamData oldData.txt newData.txt output.txt numStats numPlayers

where oldData.txt is the name of the file to update, newData.txt is the name of the file with the data to add on to oldData and output.txt is the file to write the updated data to.
numStats is the number of additional columns the program should expect (exlcluding ID, firstName, and lastName).
numPlayers is the number of rows the program should expect (excluding the file header)