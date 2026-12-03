#include <stdio.h> 
#include "finance.h"
float totalIncome = 0;
void addIncome() { char source[50]; float amount;
printf("\nEnter Income Source: ");
scanf(" %[^\n]", source);

printf("Enter Income Amount: Rs. ");
scanf("%f", &amount);

if (amount <= 0)
{
    printf("\nInvalid Amount!\n");
    return;
}

totalIncome += amount;

saveTransaction("Income", source, amount);

printf("\nIncome Added Successfully!");
printf("\nSource: %s", source);
printf("\nAmount: Rs. %.2f\n", amount);}
void viewIncome() { printf("\nTotal Income: Rs. %.2f\n", totalIncome); }