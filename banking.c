
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Account
{
    int accountNumber;
    int pin;
    float balance;
};

void createAccount();
void login();
void checkBalance(struct Account acc);
void deposit(struct Account *acc);
void withdraw(struct Account *acc);
void changePin(struct Account *acc);
void miniStatement(int accNo);
void saveAccount(struct Account acc);
int findAccount(int accNo, struct Account *acc);

int main()
{
    int choice;

    while (1)
    {
        printf("\n====================================");
        printf("\n BANKING AND ATM MANAGEMENT SYSTEM");
        printf("\n====================================");
        printf("\n1. Create New Account");
        printf("\n2. Login to ATM");
        printf("\n3. Exit");
        printf("\n====================================");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                login();
                break;

            case 3:
                printf("\nThank you for using our banking system!\n");
                exit(0);

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}

// CREATE ACCOUNT
void createAccount()
{
    struct Account acc, temp;
    FILE *fp;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accountNumber);

    if (findAccount(acc.accountNumber, &temp))
    {
        printf("\nAccount already exists!\n");
        return;
    }

    printf("Set your ATM PIN: ");
    scanf("%d", &acc.pin);

    printf("Enter Initial Deposit: ");
    scanf("%f", &acc.balance);

    if (acc.balance < 0)
    {
        printf("\nInvalid deposit amount!\n");
        return;
    }

    fp = fopen("accounts.dat", "ab");

    if (fp == NULL)
    {
        printf("\nFile opening error!\n");
        return;
    }

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("\nAccount Created Successfully!");
    printf("\nYour Account Number: %d\n", acc.accountNumber);
}

// FIND ACCOUNT
int findAccount(int accNo, struct Account *acc)
{
    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL)
        return 0;

    while (fread(acc, sizeof(*acc), 1, fp) == 1)
    {
        if (acc->accountNumber == accNo)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// SAVE UPDATED ACCOUNT
void saveAccount(struct Account acc)
{
    struct Account temp;
    FILE *fp = fopen("accounts.dat", "rb+");

    if (fp == NULL)
        return;

    while (fread(&temp, sizeof(temp), 1, fp) == 1)
    {
        if (temp.accountNumber == acc.accountNumber)
        {
            fseek(fp, -(long)sizeof(temp), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);
            break;
        }
    }

    fclose(fp);
}

// LOGIN
void login()
{
    struct Account acc;
    int accNo, pin, choice;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter ATM PIN: ");
    scanf("%d", &pin);

    if (!findAccount(accNo, &acc))
    {
        printf("\nAccount Not Found!\n");
        return;
    }

    if (acc.pin != pin)
    {
        printf("\nIncorrect PIN!\n");
        return;
    }

    printf("\nLogin Successful!");

    while (1)
    {
        printf("\n\n========== ATM MENU ==========");
        printf("\n1. Check Balance");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Change PIN");
        printf("\n5. Mini Statement");
        printf("\n6. Logout");
        printf("\n==============================");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                checkBalance(acc);
                break;

            case 2:
                deposit(&acc);
                break;

            case 3:
                withdraw(&acc);
                break;

            case 4:
                changePin(&acc);
                break;

            case 5:
                miniStatement(acc.accountNumber);
                break;

            case 6:
                printf("\nLogged Out Successfully!\n");
                return;

            default:
                printf("\nInvalid Choice!\n");
        }
    }
}

// CHECK BALANCE
void checkBalance(struct Account acc)
{
    printf("\nCurrent Balance: Rs. %.2f\n", acc.balance);
}

// RECORD TRANSACTION
void recordTransaction(int accNo, const char *type, float amount)
{
    FILE *fp = fopen("transactions.txt", "a");
    time_t now = time(NULL);

    if (fp == NULL)
    {
        printf("\nUnable to save transaction history.\n");
        return;
    }

    fprintf(fp, "%d | %s | Rs. %.2f | %s",
            accNo, type, amount, ctime(&now));

    fclose(fp);
}

// DEPOSIT
void deposit(struct Account *acc)
{
    float amount;

    printf("\nEnter Deposit Amount: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("\nInvalid Amount!\n");
        return;
    }

    acc->balance += amount;

    saveAccount(*acc);

    recordTransaction(acc->accountNumber, "DEPOSIT", amount);

    printf("\nMoney Deposited Successfully!");
    printf("\nUpdated Balance: Rs. %.2f\n", acc->balance);
}

// WITHDRAW
void withdraw(struct Account *acc)
{
    float amount;

    printf("\nEnter Withdrawal Amount: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("\nInvalid Amount!\n");
        return;
    }

    if (amount > acc->balance)
    {
        printf("\nInsufficient Balance!\n");
        return;
    }

    acc->balance -= amount;

    saveAccount(*acc);

    recordTransaction(acc->accountNumber, "WITHDRAW", amount);

    printf("\nPlease Collect Your Money!");
    printf("\nRemaining Balance: Rs. %.2f\n", acc->balance);
}

// CHANGE PIN
void changePin(struct Account *acc)
{
    int oldPin, newPin;

    printf("\nEnter Old PIN: ");
    scanf("%d", &oldPin);

    if (oldPin != acc->pin)
    {
        printf("\nIncorrect Old PIN!\n");
        return;
    }

    printf("Enter New PIN: ");
    scanf("%d", &newPin);

    if (newPin < 1000 || newPin > 9999)
    {
        printf("\nPIN must contain 4 digits!\n");
        return;
    }

    acc->pin = newPin;

    saveAccount(*acc);

    printf("\nPIN Changed Successfully!\n");
}

// MINI STATEMENT
void miniStatement(int accNo)
{
    FILE *fp = fopen("transactions.txt", "r");
    char line[200];
    char account[20];

    if (fp == NULL)
    {
        printf("\nNo Transaction History Found!\n");
        return;
    }

    sprintf(account, "%d |", accNo);

    printf("\n========== MINI STATEMENT ==========\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (strncmp(line, account, strlen(account)) == 0)
        {
            printf("%s", line);
        }
    }

    printf("\n====================================\n");

    fclose(fp);
}

