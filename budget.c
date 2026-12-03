#include <stdio.h>
#include "finance.h"
float monthlyBudget = 0;
void setBudget() { printf("\nEnter Your Monthly Budget: Rs. "); scanf("%f", &monthlyBudget);
if (monthlyBudget <= 0)
{
    printf("\nInvalid Budget Amount!\n");
    monthlyBudget = 0;
    return;
}

printf("\nMonthly Budget Set Successfully!");
printf("\nBudget: Rs. %.2f\n", monthlyBudget);}
void checkBudget(float totalExpenses) { if (monthlyBudget <= 0) { printf("\nPlease Set Your Monthly Budget First!\n"); return; }
printf("\n========== BUDGET REPORT ==========");

printf("\nMonthly Budget : Rs. %.2f", monthlyBudget);
printf("\nTotal Expenses : Rs. %.2f", totalExpenses);
printf("\nRemaining      : Rs. %.2f",
       monthlyBudget - totalExpenses);

if (totalExpenses > monthlyBudget)
{
    printf("\nWarning! You Exceeded Your Budget!");
}
else
{
    printf("\nYou Are Within Your Budget!");
}

printf("\n===================================\n");}