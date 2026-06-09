#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "auth.h"
#include "operations.h"
#include "persistence.h"

static void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int read_int(const char *message) {
    int value;
    printf("%s", message);
    if (scanf("%d", &value) != 1) {
        clear_input();
        return -1;
    }
    clear_input();
    return value;
}

static double read_amount(void) {
    char input[100];
    char *current;
    char *end;
    int digits_after_point = 0;

    printf("Amount: ");

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return -1.0;
    }

    current = input;
    while (isspace((unsigned char)*current)) {
        current++;
    }

    if (*current == '+') {
        current++;
    }

    if (!isdigit((unsigned char)*current)) {
        return -1.0;
    }

    while (isdigit((unsigned char)*current)) {
        current++;
    }

    if (*current == '.') {
        current++;
        while (isdigit((unsigned char)*current)) {
            digits_after_point++;
            current++;
        }
    }

    while (isspace((unsigned char)*current)) {
        current++;
    }

    if (*current != '\0' || digits_after_point > 2) {
        return -1.0;
    }

    return strtod(input, &end);
}

static void user_menu(Bank *bank, User *user) {
    int choice = 0;
    Account *user_account = find_account_by_owner(bank, user->id);

    if (user_account == NULL) {
        printf("Account not found.\n");
        return;
    }

    while (choice != 6) {
        printf("\nUser: %s | Account: %s | Balance: %.2f\n",
               user->username, user_account->account_number,
               user_account->balance);
        printf("1. Deposit\n2. Withdraw\n3. Transfer\n4. Process transactions\n");
        printf("5. Show balance\n6. Logout\n");
        choice = read_int("Choice: ");

        if (choice == 1) {
            if (deposit(user_account, read_amount())) {
                save_bank(bank);
                printf("Deposit successful.\n");
            } else {
                printf("Invalid amount.\n");
            }
        } else if (choice == 2) {
            if (withdraw(user_account, read_amount())) {
                save_bank(bank);
                printf("Withdrawal successful.\n");
            } else {
                printf("Invalid amount or insufficient balance.\n");
            }
        } else if (choice == 3) {
            char receiver_account[MAX_ACCOUNT_NUMBER];
            double amount;
            printf("Receiver account: ");
            scanf("%15s", receiver_account);
            clear_input();
            amount = read_amount();
            if (queue_transfer(bank, user_account, receiver_account, amount)) {
                save_bank(bank);
                printf("Transfer added to queue.\n");
            } else {
                printf("Transfer failed.\n");
            }
        } else if (choice == 4) {
            int successful = process_transactions(bank);
            save_bank(bank);
            printf("Processed successfully: %d\n", successful);
        } else if (choice == 5) {
            printf("Balance: %.2f\n", user_account->balance);
        }
    }
}

int main(void) {
    Bank bank = {0};
    int choice = 0;

    load_bank(&bank);

    while (choice != 3) {
        char username[MAX_NAME];
        char password[MAX_PASSWORD];

        printf("\n1. Register\n2. Login\n3. Exit\n");
        choice = read_int("Choice: ");

        if (choice == 1 || choice == 2) {
            printf("Username: ");
            scanf("%29s", username);
            printf("Password: ");
            scanf("%49s", password);
            clear_input();
        }

        if (choice == 1) {
            if (register_user(&bank, username, password)) {
                save_bank(&bank);
                printf("Registration successful.\n");
            } else {
                printf("Registration failed. Username may already exist.\n");
            }
        } else if (choice == 2) {
            User *user = login_user(&bank, username, password);
            if (user != NULL) {
                user_menu(&bank, user);
            } else {
                printf("Wrong username or password.\n");
            }
        }
    }

    save_bank(&bank);
    return 0;
}
