
#include <stdio.h>
#include <string.h>

#define MAX 1000

struct Transaction
{
    int type;
    float amount;
    char category[30];
    char date[15];
};

struct Transaction records[MAX];

int count = 0;

float monthlyBudget = 0;
float savingsGoal = 0;

// Function declarations
void loadData();
void saveSettings();
void loadSettings();
void addTransaction(int type);
void setBudget();
void setSavingsGoal();
void viewSummary();
void viewHistory();

int main()
{
    int choice;

    loadData();
    loadSettings();

    do
    {
        printf("\n===== PERSONAL FINANCE MANAGER =====\n");
        printf("1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. Add Savings Contribution\n");
        printf("4. Set Monthly Budget\n");
        printf("5. Set Savings Goal\n");
        printf("6. View Financial Summary\n");
        printf("7. View Transaction History\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addTransaction(1);
                break;

            case 2:
                addTransaction(2);
                break;

            case 3:
                addTransaction(3);
                break;

            case 4:
                setBudget();
                break;

            case 5:
                setSavingsGoal();
                break;

            case 6:
                viewSummary();
                break;

            case 7:
                viewHistory();
                break;

            case 8:
                printf("\nThank you for using the application!\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }

    } while(choice != 8);

    return 0;
}

void loadData()
{
    FILE *fp = fopen("transactions.txt", "r");

    if(fp == NULL)
        return;

    while(count < MAX &&
          fscanf(fp, "%d %f %29s %14s",
          &records[count].type,
          &records[count].amount,
          records[count].category,
          records[count].date) == 4)
    {
        count++;
    }

    fclose(fp);
}

void addTransaction(int type)
{
    if(count >= MAX)
    {
        printf("\nTransaction storage is full!\n");
        return;
    }

    printf("\nEnter amount: ");
    scanf("%f", &records[count].amount);

    if(records[count].amount <= 0)
    {
        printf("Enter a valid positive amount.\n");
        return;
    }

    printf("Enter category (one word): ");
    scanf("%29s", records[count].category);

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%14s", records[count].date);

    records[count].type = type;

    FILE *fp = fopen("transactions.txt", "a");

    if(fp == NULL)
    {
        printf("Unable to save transaction.\n");
        return;
    }

    fprintf(fp, "%d %.2f %s %s\n",
            records[count].type,
            records[count].amount,
            records[count].category,
            records[count].date);

    fclose(fp);

    count++;

    printf("\nTransaction added successfully!\n");

    if(type == 1)
        printf("Income recorded.\n");
    else if(type == 2)
        printf("Expense recorded.\n");
    else
        printf("Savings contribution recorded.\n");
}

void setBudget()
{
    printf("\nEnter monthly spending limit: ");
    scanf("%f", &monthlyBudget);

    if(monthlyBudget <= 0)
    {
        monthlyBudget = 0;
        printf("Enter a valid positive budget.\n");
        return;
    }

    saveSettings();

    printf("Monthly budget updated successfully!\n");
}

void setSavingsGoal()
{
    printf("\nEnter your savings target: ");
    scanf("%f", &savingsGoal);

    if(savingsGoal <= 0)
    {
        savingsGoal = 0;
        printf("Enter a valid positive target.\n");
        return;
    }

    saveSettings();

    printf("Savings goal updated successfully!\n");
}

void saveSettings()
{
    FILE *fp = fopen("settings.txt", "w");

    if(fp == NULL)
        return;

    fprintf(fp, "%.2f %.2f",
            monthlyBudget, savingsGoal);

    fclose(fp);
}

void loadSettings()
{
    FILE *fp = fopen("settings.txt", "r");

    if(fp == NULL)
        return;

    fscanf(fp, "%f %f",
           &monthlyBudget, &savingsGoal);

    fclose(fp);
}

void viewSummary()
{
    char month[8];

    float income = 0;
    float expense = 0;
    float savings = 0;

    printf("\nEnter month (YYYY-MM): ");
    scanf("%7s", month);

    for(int i = 0; i < count; i++)
    {
        if(strncmp(records[i].date, month, 7) == 0)
        {
            if(records[i].type == 1)
                income += records[i].amount;

            else if(records[i].type == 2)
                expense += records[i].amount;

            else if(records[i].type == 3)
                savings += records[i].amount;
        }
    }

    printf("\n===== FINANCIAL SUMMARY =====\n");

    printf("Month: %s\n", month);
    printf("Total Income: Rs. %.2f\n", income);
    printf("Total Expenses: Rs. %.2f\n", expense);

    printf("Savings Contributed This Month: Rs. %.2f\n",
           savings);

    printf("Remaining Monthly Budget: Rs. %.2f\n",
           monthlyBudget - expense);

    printf("Available Amount After Expenses and Savings: Rs. %.2f\n",
           income - expense - savings);

    if(monthlyBudget > 0)
    {
        if(expense > monthlyBudget)
        {
            printf("\nWARNING: You have exceeded your budget!\n");
        }
        else if(expense >= monthlyBudget * 0.8)
        {
            printf("\nREMINDER: You have used at least 80%% of your budget.\n");
        }
        else
        {
            printf("\nGood! You are within your budget.\n");
        }
    }
    else
    {
        printf("\nSet a monthly budget to receive spending alerts.\n");
    }

    if(savingsGoal > 0)
    {
        float remaining = savingsGoal - savings;

        if(remaining > 0)
        {
            printf("\nSavings Reminder: Rs. %.2f more needed ",
                   remaining);

            printf("to reach your monthly savings goal.\n");
        }
        else
        {
            printf("\nCongratulations! You reached your savings goal!\n");
        }
    }
    else
    {
        printf("\nSet a savings goal to receive savings reminders.\n");
    }
}

void viewHistory()
{
    printf("\n===== TRANSACTION HISTORY =====\n");

    if(count == 0)
    {
        printf("No transactions found.\n");
        return;
    }

    for(int i = 0; i < count; i++)
    {
        printf("\nDate: %s\n", records[i].date);
        printf("Category: %s\n", records[i].category);
        printf("Amount: Rs. %.2f\n", records[i].amount);

        if(records[i].type == 1)
            printf("Type: Income\n");

        else if(records[i].type == 2)
            printf("Type: Expense\n");

        else
            printf("Type: Savings\n");
    }
}
