#include <stdio.h>
#include "sales_functions.h"

int main(){
    char name[100];
    float profit;
    float revenue;
    int userChoice; //intialize variables to store values
    int itemCode;

    printf("Which program would you like to run:\n");
    printf("(1) Calculate overall revenue\n(2) Calculate overall profit\n(3) Report on a single item\n");
    scanf("%d", &userChoice); //prompt and get user input
    
    if(userChoice != 1 && userChoice != 2 && userChoice != 3){
        printf("This option is not valid.\n"); //validate user input
        return 0;
    }

    printf("Please enter an input file:\n");
    scanf("%s", name); //prompt and record user input
    FILE *file = fopen(name, "r"); //open file to allow functions to work

    if(userChoice == 1){ //overall_revenue
        revenue = overall_revenue(file);
        printf("The overall revenue in %s is $%.2f.\n", name, revenue);
    }

    if(userChoice == 2){ //overall_profit
        profit = overall_profit(file);
        printf("The overall profit in %s is $%.2f.\n", name, profit);
    }
    
    if(userChoice == 3){ //report on one specific item
        printf("Which item to analyze?\n");
        scanf("%d", &itemCode);
        report_one(file, itemCode);
    }
    fclose(file); //end
}
