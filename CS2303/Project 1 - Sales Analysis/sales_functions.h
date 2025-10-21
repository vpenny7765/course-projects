#ifndef SALES_FUNCTIONS_H
#define SALES_FUNCTIONS_H

#include <stdio.h>

/***
 * float overall_revenue(FILE *f1)
 * Calculates the total revenue between all sold items
 * Parameters:
 * *f1 : the input .txt file for the function to read and calculate data from
 * Returns:
 * A float value that represents the total revenue for the day
 */
float overall_revenue(FILE *f1);

/***
 * float overall_profit(FILE *f1)
 * Calculates the total profit between all sold items, subtract purchase cost total from revenue.
 * Parameters:
 * *f1 : the input.txt file for the function to read and calculate data from
 * Returns:
 * A float value that represents the total profit for the day
 */
float overall_profit(FILE *f1);

/***
 * void report_one(FILE *f1, int item)
 * Prints the times sold, revenue, and profit an item respective to the provided item code
 * Parameters:
 * *f1 : the input.txt file for the function to read and calculate data from
 * int item : the item code
 */
void report_one(FILE *f1, int item);

#endif //SALES_FUNCTIONS_H