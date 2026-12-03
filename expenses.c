#include <stdio.h> 
#include "finance.h"
float totalExpenses = 0;
void addExpense() { char category[50]; char description[100]; float amount;
printf("\nEnter Expense Category: ");
scanf(" %[^\n]", category);

printf("Enter Expense Description: ");
scanf(" %[^\n]", description);

printf("Enter Expense Amount: Rs. ");
scanf("%f", &amount);

if (amount <= 0)
{
    printf("\nInvalid Amount!\n");
    return;
}

totalExpenses += amount;

saveTransaction("Expense", category, amount);

printf("\nExpense Added Successfully!");
printf("\nCategory: %s", category);
printf("\nDescription: %s", description);
printf("\nAmount: Rs. %.2f\n", amount);}
void viewExpenses() { printf("\nTotal Expenses: Rs. %.2f\n", totalExpenses); }