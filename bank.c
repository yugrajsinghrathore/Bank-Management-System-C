/*
------------------------------------
Bank Management System
Language : C
Concepts Used:
- Structures
- Functions
- Arrays
- Loops
- Conditional Statements
- File Handling
------------------------------------
*/
#include <stdio.h>
#include <stdlib.h>

struct Account
{
    int accountNumber;
    char name[50];
    float balance;
};

struct Account accounts[100];
int totalAccounts = 0;

void viewAllAccounts()
{
    if(totalAccounts == 0)
    {
        printf("\nNo accounts available.\n");
        return;
    }

    printf("\n========== ALL ACCOUNTS ==========\n");

    for(int i = 0; i < totalAccounts; i++)
    {
        printf("\nAccount Number : %d\n", accounts[i].accountNumber);
        printf("Account Holder : %s\n", accounts[i].name);
        printf("Balance        : %.2f\n", accounts[i].balance);
        printf("-------------------------------\n");
    }
}
void saveAccounts();
// Creates a new bank account
void createAccount()
{
    if(totalAccounts >= 100)
{
    printf("Bank account limit reached!\n");
    return;
}
    printf("\nEnter Account Number: ");
    scanf("%d", &accounts[totalAccounts].accountNumber);
    for(int i = 0; i < totalAccounts; i++)
{
    if(accounts[i].accountNumber == accounts[totalAccounts].accountNumber)
    {
        printf("Account Number already exists!\n");
        return;
    }
}

    printf("Enter Account Holder Name: ");
    scanf(" %49[^\n]", accounts[totalAccounts].name);

    printf("Enter Initial Deposit: ");
    scanf("%f", &accounts[totalAccounts].balance);

    totalAccounts++;
    saveAccounts();

    printf("\nAccount Created Successfully!\n");
}
// Deposits money into an account
void depositMoney()
{
    int accountNumber;
    float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accountNumber);

    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);

    for(int i = 0; i < totalAccounts; i++)
    {
        if(accounts[i].accountNumber == accountNumber)
        {
            accounts[i].balance += amount;
            saveAccounts();

            printf("\nMoney Deposited Successfully!\n");
            printf("New Balance: %.2f\n", accounts[i].balance);

            return;
        }
    }

    printf("\nAccount not found!\n");
}
// Withdraws money from an account
void withdrawMoney()
{
    int accountNumber;
    float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accountNumber);

    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);

    for(int i = 0; i < totalAccounts; i++)
    {
        if(accounts[i].accountNumber == accountNumber)
        {
            if(accounts[i].balance >= amount)
            {
                accounts[i].balance -= amount;
                saveAccounts();

                printf("\nMoney Withdrawn Successfully!\n");
                printf("Remaining Balance: %.2f\n", accounts[i].balance);
            }
            else
            {
                printf("\nInsufficient Balance!\n");
            }

            return;
        }
    }

    printf("\nAccount not found!\n");
}

void checkBalance()
{
    int accountNumber;

    printf("\nEnter Account Number: ");
    scanf("%d", &accountNumber);

    for(int i = 0; i < totalAccounts; i++)
    {
        if(accounts[i].accountNumber == accountNumber)
        {
            printf("\nCurrent Balance: %.2f\n", accounts[i].balance);
            return;
        }
    }

    printf("\nAccount not found!\n");
}

void viewAccountDetails()
{
    int accountNumber;

    printf("\nEnter Account Number: ");
    scanf("%d", &accountNumber);

    for(int i = 0; i < totalAccounts; i++)
    {
        if(accounts[i].accountNumber == accountNumber)
        {
            printf("\n===== ACCOUNT DETAILS =====\n");
            printf("Account Number : %d\n", accounts[i].accountNumber);
            printf("Account Holder : %s\n", accounts[i].name);
            printf("Balance        : %.2f\n", accounts[i].balance);

            return;
        }
    }

    printf("\nAccount not found!\n");
}
// Saves all accounts to file
void saveAccounts()
{
FILE *fp;

fp = fopen("accounts.txt", "w");
if(fp == NULL)
{
    printf("Error opening file!\n");
    return;
}
fprintf(fp, "%d\n", totalAccounts);
for(int i = 0; i < totalAccounts; i++)
{
    fprintf(fp, "%d %s %.2f\n",
            accounts[i].accountNumber,
            accounts[i].name,
            accounts[i].balance);
}
fclose(fp);
}
void loadAccounts()
{
FILE *fp;

fp = fopen("accounts.txt", "r");
if(fp == NULL)
{
    return;
}
fscanf(fp,"%d",&totalAccounts);
for(int i = 0; i < totalAccounts; i++)
{
    fscanf(fp, "%d %s %f",
           &accounts[i].accountNumber,
           accounts[i].name,
           &accounts[i].balance);
}
fclose(fp);
}
int main()
{
    loadAccounts();
    int choice = 0;

    while(choice != 8)
    {
        printf("\n========================================\n");
printf("      BANK MANAGEMENT SYSTEM\n");
printf("========================================\n");
printf("1. Create Account\n");
printf("2. Deposit Money\n");
printf("3. Withdraw Money\n");
printf("4. Check Balance\n");
printf("5. View Account Details\n");
printf("6. Show Total Accounts\n");
printf("7. View All Accounts\n");
printf("8. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                viewAccountDetails();
                break;

            case 6:
                printf("\nTotal Accounts: %d\n", totalAccounts);
                break;

            case 7:
    viewAllAccounts();
    break;

case 8:
    printf("Thank you for using our Bank Management System!\n");
    break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}