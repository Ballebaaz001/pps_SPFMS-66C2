#include <stdio.h> 
#include <string.h> 
#include <ctype.h> 
#include "finance.h"
char currentUsername[50] = "";
static void getTransactionFile(char filename[]) { char safeUsername[50]; int i;
for (i = 0; currentUsername[i] != '\0' && i < 49; i++)
{
    unsigned char ch = (unsigned char)currentUsername[i];

    if (isalnum(ch) || ch == '_' || ch == '-')
        safeUsername[i] = (char)ch;
    else
        safeUsername[i] = '_';
}

safeUsername[i] = '\0';

snprintf(filename, 100, "transactions_%s.txt", safeUsername);}
void saveTransaction(char type[], char category[], float amount) { char filename[100]; FILE *fp;
if (currentUsername[0] == '\0')
{
    printf("\nPlease login first!\n");
    return;
}

getTransactionFile(filename);

fp = fopen(filename, "a");

if (fp == NULL)
{
    printf("\nError saving transaction!\n");
    return;
}

fprintf(fp, "%s|%s|%.2f\n", type, category, amount);

fclose(fp);

printf("\nTransaction Saved Successfully!\n");}
void loadTransactions(void) { char filename[100]; char type[20]; char category[50]; float amount;
FILE *fp;

totalIncome = 0;
totalExpenses = 0;

if (currentUsername[0] == '\0')
    return;

getTransactionFile(filename);

fp = fopen(filename, "r");

if (fp == NULL)
    return;

while (fscanf(fp, "%19[^|]|%49[^|]|%f\n",
              type, category, &amount) == 3)
{
    if (strcmp(type, "Income") == 0)
        totalIncome += amount;

    else if (strcmp(type, "Expense") == 0)
        totalExpenses += amount;
}

fclose(fp);}
void viewTransactions(void) { char filename[100]; char line[200];
FILE *fp;

if (currentUsername[0] == '\0')
{
    printf("\nPlease login first!\n");
    return;
}

getTransactionFile(filename);

fp = fopen(filename, "r");

if (fp == NULL)
{
    printf("\nNo Transactions Found!\n");
    return;
}

printf("\n========== TRANSACTION HISTORY ==========\n");

while (fgets(line, sizeof(line), fp))
    printf("%s", line);

fclose(fp);

printf("\n=========================================\n");}