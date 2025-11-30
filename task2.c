#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100

typedef struct {
    char type[20];
    float balance;
    float minBalance;
    float interestRate;
    char createdOn[20];
    char lastTransaction[20];
    char history[200][100];
    int historyCount;
} Account;

void getDate(char d[]) {
    time_t t;
    time(&t);
    strftime(d, 20, "%d-%m-%Y", localtime(&t));
}

void setAccountType(Account *a, int c) {
    if (c == 1) {
        strcpy(a->type, "Savings");
        a->minBalance = 1000;
        a->interestRate = 4;
    } else if (c == 2) {
        strcpy(a->type, "Current");
        a->minBalance = 5000;
        a->interestRate = 0;
    } else {
        strcpy(a->type, "Fixed Deposit");
        a->minBalance = 10000;
        a->interestRate = 7;
    }
}

int main() {
    Account a;
    int choice;
    a.historyCount = 0;

    printf("Select Account Type:\n1. Savings\n2. Current\n3. Fixed Deposit\n");
    scanf("%d", &choice);

    setAccountType(&a, choice);

    printf("Enter initial deposit: ");
    scanf("%f", &a.balance);

    while (a.balance < a.minBalance) {
        printf("Minimum balance for %s is %.2f. Enter again: ", a.type, a.minBalance);
        scanf("%f", &a.balance);
    }

    getDate(a.createdOn);
    strcpy(a.lastTransaction, a.createdOn);

    sprintf(a.history[a.historyCount++], "%s | Deposit | %.2f", a.createdOn, a.balance);

    int run = 1;
    while (run) {
        printf("\n1. Deposit\n2. Withdraw\n3. Show Details\n4. Transaction History\n5. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            float amt;
            printf("Enter deposit amount: ");
            scanf("%f", &amt);
            a.balance += amt;
            getDate(a.lastTransaction);
            sprintf(a.history[a.historyCount++], "%s | Deposit | %.2f", a.lastTransaction, amt);
        }

        else if (choice == 2) {
            float amt;
            printf("Enter withdrawal amount: ");
            scanf("%f", &amt);

            if (a.balance - amt < a.minBalance) {
                printf("Cannot withdraw. Minimum balance requirement: %.2f\n", a.minBalance);
            } else {
                a.balance -= amt;
                getDate(a.lastTransaction);
                sprintf(a.history[a.historyCount++], "%s | Withdrawal | %.2f", a.lastTransaction, amt);
            }
        }

        else if (choice == 3) {
            printf("\nAccount Type: %s\n", a.type);
            printf("Balance: %.2f\n", a.balance);
            printf("Minimum Balance: %.2f\n", a.minBalance);
            printf("Interest Rate: %.2f%%\n", a.interestRate);
            printf("Created On: %s\n", a.createdOn);
            printf("Last Transaction: %s\n", a.lastTransaction);
        }

        else if (choice == 4) {
            printf("\n--- Transaction History ---\n");
            for (int i = 0; i < a.historyCount; i++)
                printf("%s\n", a.history[i]);
        }

        else if (choice == 5) {
            run = 0;
        }
    }

    return 0;
}