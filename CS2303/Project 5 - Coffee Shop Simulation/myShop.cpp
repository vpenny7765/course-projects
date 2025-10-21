#include "order.h"
#include "Barista.h"
#include "shopQueue.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

int main(int argc, char* argv[]) {
    // ensure the user has provided valid arguments
    if (argc != 5) {
        cout << "Error: Wrong number of arguments!" << endl;
        cout << "Usage: ./run_simulation <inputFile> <numBaristas> <outputFile> <totalTime>" << endl;
        return 1;
    }

    // extract values from user input
    string inputFile = argv[1];
    int numBaristas = stoi(argv[2]);
    string outputFile = argv[3];
    int runTime = stoi(argv[4]);

    // welcome message
    cout << "Welcome to Gompei's Coffee Shop!\n";
    cout << "------ # of Baristas: " << numBaristas << " ------\n";

    // open input file
    ifstream inFile(inputFile);
    if (!inFile) {
        cerr << "Error: Could not open input file!\n";
        return 1;
    }

    ShopQueue orderQueue; // initialize a shopqueue for later use
    int orderID, arrivalTime, cookTime;

    while (inFile >> orderID >> arrivalTime >> cookTime) { // get orders from input file
        orderQueue.addNewOrder(orderID, arrivalTime, cookTime, -1, -1);
    }
    inFile.close();

    vector<Barista> baristas; // populate a vector with numBaristas Baristas
    for(int i = 0; i < numBaristas; i++) {
        baristas.push_back(Barista(i, 0, 0, 0, 0));
    }
    vector<Order> completedOrders; // create a vector to hold completed orders

    int currentTime = 0; // the program has not run yet

    // each iteration is one passing minute
    while (currentTime < runTime) {
        // Check if baristas have completed their orders
        for (auto& barista : baristas) {
            if (barista.getBusy() && (currentTime >= barista.getStart() + barista.getDuration())) {
                barista.setBusy(0);
                barista.setDuration(0);
                barista.setStart(0);
            }
        }
    
        // assign new orders to available baristas
        for (auto& barista : baristas) {
            if (!barista.getBusy() && !orderQueue.isEmpty()) {
                shared_ptr<Order> order = orderQueue.peekFrontOrder();
    
                if (order->getArrival() <= currentTime) { // make sure the order is not from a time beyond the current simulation time
                    order = orderQueue.removeFrontOrder(); // remove from queue when ready to process
    
                    // use currentTime for startTime because this barista is free, always chooses the greater value.
                    // if equal, returns common value, if barista(s) is busy, simulation will increment in time, making currentTime the greater value
                    int startTime = max(order->getArrival(), currentTime);
                    order->setStart(startTime);
    
                    // calculate the wait time for an order, time the order was started minus the time the order arrived
                    int waitTime = startTime - order->getArrival();
                    order->setWait(waitTime);
    
                    completedOrders.push_back(*order); // store the completed order
    
                    // assign order to barista, they are now unable to take another order for cook_time iterations
                    barista.setBusy(1);
                    barista.setStart(startTime);
                    barista.setDuration(order->getCook());
                }
            }
        }
    
        // increment idle time for baristas that are not busy
        for (auto& barista : baristas) {
            if (!barista.getBusy()) {
                barista.increaseFree();
            }
        }
    
        currentTime++; // increment simulation time
    }
    
    
    // try to open output file
    ofstream outFile(outputFile);
    if (!outFile) {
        cerr << "Error: Could not open output file!\n";
        return 1;
    }

    // print completed orders to output file
    outFile << setw(8) << "ID" << setw(7) << " Arrival" << setw(8) << "Cook" << setw(8) << "Start" << setw(8) << "Wait" << endl;
    for (auto& order : completedOrders) {
        outFile << setw(8) << order.getID()
                << setw(8) << order.getArrival()
                << setw(8) << order.getCook()
                << setw(8) <<  order.getStart()
                << setw(8) << order.getWait() << endl;
    }

    // compute statistics
    int remainingOrders = orderQueue.getLength();
    int completedOrdersCount = completedOrders.size();
    double totalWaitTime = 0;

    for (auto& order : completedOrders) {
        totalWaitTime += order.getWait();
    }
    double avgWaitTime = (completedOrdersCount > 0) ? totalWaitTime / completedOrdersCount : 0;

    // print statistics
    cout << remainingOrders << " customers are waiting for their order.\n";
    cout << completedOrdersCount << " customers have been served.\n";
    cout << fixed << setprecision(2);
    cout << "The average wait time was " << avgWaitTime << " minutes.\n";

    // print barista idle times
    for (auto& barista : baristas) {
        double idlePercent = barista.getFreeTime() / (double)runTime * 100;
        cout << "Barista " << barista.getID() << " was idle " << fixed << setprecision(2) 
             << idlePercent << "% of the time.\n";
    }
    

    outFile.close();
    return 0;
}
