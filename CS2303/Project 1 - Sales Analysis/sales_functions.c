#include <stdio.h>
#include "sales_functions.h"

float overall_revenue(FILE *f1){
    float total_revenue = 0.0; //initialize variables to record values in file
    int item_code;
    int number_sold;
    float menu_price;
    float purchase_cost;

//traverses the whole file and stops if less or more than 4 values are found on a line
    while (fscanf(f1, "%d %d %f %f", &item_code, &number_sold, &menu_price, &purchase_cost) == 4) {
        total_revenue += (number_sold * menu_price); //increment total_revenue
    }

    return total_revenue;
}

float overall_profit(FILE *f1){
    float totalPurchaseCost = 0.0; //initialize variables to record values in file
    int item_code;
    int number_sold;
    float menu_price;
    float purchase_cost;
    float revenue_total;

//traverses the file while each line has 4 values
    while (fscanf(f1, "%d %d %f %f", &item_code, &number_sold, &menu_price, &purchase_cost) == 4) {
        totalPurchaseCost += (number_sold * purchase_cost); //calculate total spent on items
        revenue_total += (number_sold * menu_price); //calculate total gained from items
    }

    return (revenue_total - totalPurchaseCost); //profit is total gained - total spent
}

void report_one(FILE *f1, int item){
    int item_code; //initialize variables to record values in file
    int number_sold;
    float menu_price;
    float purchase_cost;
    float profit;
    float revenue;
    int found = 0;

//traverses the file while item code has not been found and while each line has 4 values
    while (fscanf(f1, "%d %d %f %f", &item_code, &number_sold, &menu_price, &purchase_cost) == 4 && found == 0) {
        if(item_code == item && found == 0){ //item item code matches item and item still has not been found
            found = 1;
            revenue = number_sold * menu_price; //calculate revenue
            profit = revenue - (number_sold * purchase_cost); //calculate profit
            printf("Item %d sold %d times with a revenue of $%.2f and a profit of $%.2f.\n", item, number_sold, revenue, profit); //output
        }
    }
}