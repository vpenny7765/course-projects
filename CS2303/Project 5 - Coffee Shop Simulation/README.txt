myShop.cpp reads data from an input file then produces an output file 
with statistics on each order such as the order ID, arrival time, cook time,
start time, and time spent waiting before the order was completed.
myShop.cpp also outputs a greeting, %idle time for each barista, # of baristas
# of customers waiting for their order, # of customers served, and average wait time.
This program is entirely my own.

The compile command is:
make

To recompile:
1. make clean
2. make

The run command is:
./run_simulation input.txt numOfBaristas output.txt simulationRunTime

ex. input.txt - friday_data.txt (Data from a text file for Friday)
ex. numofBaristas - 2 (There are 2 baristas)
ex. output.txt - results.txt (The name of the desired output file is results.txt)
ex. simulationRunTime - 400 (The program will run 400 simulation minutes)