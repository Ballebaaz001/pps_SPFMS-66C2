#include <stdio.h> 
#include "finance.h"
void generateReport(float income, float expenses) { float balance; float savingsRate;
balance = income - expenses;

if (income > 0)
{
    savingsRate = (balance / income) * 100;
}
else
{
    savingsRate = 0;
}

printf("\n========================================");
printf("\n       SMART FINANCIAL REPORT");
printf("\n========================================");

printf("\nTotal Income     : Rs. %.2f", income);
printf("\nTotal Expenses   : Rs. %.2f", expenses);
printf("\nRemaining Balance: Rs. %.2f", balance);
printf("\nSavings Rate     : %.2f%%", savingsRate);

printf("\n----------------------------------------");

if (balance > 0)
    printf("\nFinancial Status: Positive");
else if (balance < 0)
    printf("\nFinancial Status: Overspending");
else
    printf("\nFinancial Status: Break Even");

printf("\n========================================\n");}