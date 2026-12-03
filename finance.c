#include <stdio.h>
#include "finance.h"
float calculateBalance(float income, float expenses) { return income - expenses; }
float calculateSavings(float income, float expenses) { if (income <= 0) { return 0; }
return ((income - expenses) / income) * 100;}
void displayFinancialSummary(float income, float expenses) { float balance; float savings;
balance = calculateBalance(income, expenses);
savings = calculateSavings(income, expenses);

printf("\n====================================");
printf("\n       FINANCIAL SUMMARY");
printf("\n====================================");

printf("\nTotal Income     : Rs. %.2f", income);
printf("\nTotal Expenses   : Rs. %.2f", expenses);
printf("\nAvailable Balance: Rs. %.2f", balance);
printf("\nSavings Rate     : %.2f%%", savings);

printf("\n====================================\n");}