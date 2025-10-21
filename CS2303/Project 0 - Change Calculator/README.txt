change_calculator calculates if a consumer has paid enough for an item,
if they have, it prints the change they receive in the format "int - String", or "int - intString" for non cent values.
Each number signifies how many of that given denomination the customer receives as change.
The program and pseudocode are entirely my own, though I did look up how to format the change # to only show 2 decimals and correctly round.
@ https://www.geeksforgeeks.org/rounding-floating-point-number-two-decimal-places-c-c/
@https://www.geeksforgeeks.org/round-function-in-c/

The compile command is standard with "-lm" added on the end to account for the math library.
gcc change_calculator.c -o change_calculator -lm

The run command is the same.
./change_calculator