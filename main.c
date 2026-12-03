#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include "finance.h"
int main(void) { int choice; int loggedIn = 0; int ch;
while (1)
{
    if (!loggedIn)
    {
        printf("\n========================================\n");
        printf(" SMART PERSONAL FINANCE MANAGEMENT\n");
        printf("========================================\n");

        printf("\n1. Register");
        printf("\n2. Login");
        printf("\n3. Exit");

        printf("\n\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid Input!\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                registerUser();
                break;

            case 2:
                loggedIn = loginUser();
                break;

            case 3:
                printf("\nThank You For Using SPFMS!\n");
                return 0;

            default:
                printf("\nInvalid Choice!\n");
        }
    }
    else
    {
        printf("\n========================================\n");
        printf(" WELCOME, %s\n", currentUsername);
        printf("========================================\n");

        printf("\n1. Add Income");
        printf("\n2. Add Expense");
        printf("\n3. View Transactions");
        printf("\n4. Manage Budget");
        printf("\n5. Financial Summary");
        printf("\n6. Generate Financial Report");
        printf("\n7. Logout");
        printf("\n8. Exit");

        printf("\n\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid Input!\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                addIncome();
                break;

            case 2:
                addExpense();
                break;

            case 3:
                viewTransactions();
                break;

            case 4:
                setBudget();
                checkBudget(totalExpenses);
                break;

            case 5:
                displayFinancialSummary(totalIncome, totalExpenses);
                break;

            case 6:
                generateReport(totalIncome, totalExpenses);
                break;

            case 7:
                loggedIn = 0;

                currentUsername[0] = '\0';
                totalIncome = 0;
                totalExpenses = 0;
                monthlyBudget = 0;

                printf("\nLogged Out Successfully!\n");
                break;

            case 8:
                printf("\nThank You For Using SPFMS!\n");
                return 0;

            default:
                printf("\nInvalid Choice!\n");
        }
    }
}

return 0;}