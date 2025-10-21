analyze_scores.c reads data from multiple files and produces an output file with more detailed information about each team for the year.
Terminal output includes the winning team for the year and any ties there may have been.
The pseudocode and program are entirely my own though I did research how to condense the process of initializing an array to all zeros
@https://www.geeksforgeeks.org/how-to-initialize-array-to-0-in-c/#

The compile command is:
make

To recompile:
1. make clean
2. make


The run command is:
./runScores INPUT1.txt INPUT2.txt INPUT3.txt ... OUPUT.txt
INPUT and OUTPUT should be the actual file name. ex scores20.txt