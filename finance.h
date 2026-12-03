#ifndef FINANCE_H
#define FINANCE_H

#include <stdio.h>
#include <string.h>

extern float totalIncome;
extern float totalExpenses;
extern float monthlyBudget;
extern char currentUsername[50];

void addIncome(void);
void viewIncome(void);

void addExpense(void);
void viewExpenses(void);

void setBudget(void);
void checkBudget(float totalExpenses);

float calculateBalance(float income, float expenses);
float calculateSavings(float income, float expenses);
void displayFinancialSummary(float income, float expenses);

void generateReport(float income, float expenses);

void saveTransaction(char type[], char category[], float amount);
void viewTransactions(void);
void loadTransactions(void);
void registerUser(void);
int loginUser(void);
#endif