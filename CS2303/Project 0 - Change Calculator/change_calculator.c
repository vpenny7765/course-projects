#include <stdio.h>
#include <math.h>

/***
 * int check_amount(float total, float paid)
 * Checks if paid is more or less than total.
 * Parameters:
 * total : the total cost of something
 * paid : the amount paid by a consumer
 * Returns:
 * 0 if paid is less than total, 1 if paid is greater than or equal to total.
 */
int check_amount(float total, float paid);

/***
 * void print_formatted(float change)
 * Prints change amount, and what type of change will be given.
 * Converts dollar amount to cents to avoid lossy conversion
 * Parameters:
 * change : the amount of change to give
 */
void print_formatted(float change);


int main(){
    float total; //initialize variables
    float paid;

    printf("Input purchase total:\n"); //prompt user for values and record them
    scanf("%f", &total);
    printf("Input amount paid:\n");
    scanf("%f", &paid);

    float change = paid - total; //change value to pass through check_amount

    if(check_amount(total, paid) == 1){ //validate purchase total < amount paid and output to terminal
        print_formatted(change);
        return 0;
    }
}


int check_amount(float total, float paid) {
    if(total > paid) { //error message if not enough has been paid
        printf("Insufficient payment.\n");
        return 0;
    }
    else{ //enough has been paid
        return 1;
    }
}


void print_formatted(float change) {
    int fiveDollar; //initialize variables that will eventually represent how many of each there are
    int oneDollar;
    int quarter;
    int dime;
    int nickel;
    int penny;
    float initialChange = change; //initialize change variable to divide
    int changeCents = round(change * 100);

    fiveDollar = changeCents / 500.0; //series of divisions that calculates change
    changeCents = changeCents % 500; //start with large -> small divisions for efficient change giving
    oneDollar = changeCents / 100;
    changeCents = changeCents % 100;
    quarter = changeCents / 25;
    changeCents = changeCents % 25;
    dime = changeCents / 10;
    changeCents = changeCents % 10;
    nickel = changeCents / 5;
    changeCents = changeCents % 5;
    penny = changeCents;
    
    printf("Your change is $%.2f\n", initialChange); //ouput only if a certain value of change is to be given
    if(fiveDollar > 0){
        printf("  %d - 5D\n", fiveDollar);
    }
    if(oneDollar > 0){
        printf("  %d - 1D\n", oneDollar);
    }
    if(quarter > 0){
        printf("  %d - Q\n", quarter);
    }
    if(dime > 0){
        printf("  %d - D\n", dime);
    }
    if(nickel > 0){
        printf("  %d - N\n", nickel);
    }
    if(penny > 0){
        printf("  %d - P\n", penny);
    }
}

