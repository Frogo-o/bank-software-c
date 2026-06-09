#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "persistence.h"

static int user_id_exists(const Bank *bank, int id) {
    int i;

    for (i = 0; i < bank->count; i++) {
        if (bank->users[i].id == id) {
            return 1;
        }
    }
    return 0;
}

void load_bank(Bank *bank) {
    FILE *users_file = fopen("users.txt", "r");
    FILE *accounts_file = fopen("accounts.txt", "r");
    FILE *transactions_file = fopen("transactions.txt", "r");
    char line[200];

    bank->count = 0;
    bank->account_count = 0;
    bank->transaction_count = 0;

    if (users_file != NULL) {
        while (bank->count < MAX_USERS && fgets(line, sizeof(line), users_file)) {
            User *user = &bank->users[bank->count];
            int read = sscanf(line, "%d %29s %32s %64s", &user->id,
                              user->username, user->password_salt,
                              user->password_hash);

            if (read != 4 ||
                strlen(user->password_salt) != PASSWORD_SALT_HEX_SIZE - 1 ||
                strlen(user->password_hash) != PASSWORD_HASH_HEX_SIZE - 1 ||
                user_id_exists(bank, user->id)) {
                continue;
            }
            bank->count++;
        }
        fclose(users_file);
    }

    if (accounts_file != NULL) {
        bank->account_count = 0;
        while (bank->account_count < MAX_USERS) {
            Account *account = &bank->accounts[bank->account_count];
            int read = fscanf(accounts_file, "%15s %lf %d",
                              account->account_number, &account->balance,
                              &account->owner_id);
            if (read != 3) {
                break;
            }
            bank->account_count++;
        }
        fclose(accounts_file);
    }

    if (transactions_file != NULL) {
        while (bank->transaction_count < MAX_TRANSACTIONS &&
               fgets(line, sizeof(line), transactions_file)) {
            Transaction *transaction =
                &bank->transactions[bank->transaction_count];
            int read = sscanf(line, "%15s %15s %15s %lf",
                              transaction->operation_code,
                              transaction->from_account,
                              transaction->to_account, &transaction->amount);

            if (read == 3) {
                transaction->amount = strtod(transaction->to_account, NULL);
                snprintf(transaction->to_account, MAX_ACCOUNT_NUMBER, "%s",
                         transaction->from_account);
                snprintf(transaction->from_account, MAX_ACCOUNT_NUMBER, "%s",
                         transaction->operation_code);
                snprintf(transaction->operation_code, MAX_OPERATION_CODE,
                         "TRANSFER");
            } else if (read != 4) {
                continue;
            }
            bank->transaction_count++;
        }
        fclose(transactions_file);
    }
}

int save_bank(const Bank *bank) {
    int i;
    FILE *users_file = fopen("users.txt", "w");
    FILE *accounts_file = fopen("accounts.txt", "w");
    FILE *transactions_file = fopen("transactions.txt", "w");

    if (users_file == NULL || accounts_file == NULL || transactions_file == NULL) {
        if (users_file != NULL) {
            fclose(users_file);
        }
        if (accounts_file != NULL) {
            fclose(accounts_file);
        }
        if (transactions_file != NULL) {
            fclose(transactions_file);
        }
        return 0;
    }

    for (i = 0; i < bank->count; i++) {
        const User *user = &bank->users[i];
        fprintf(users_file, "%d %s %s %s\n", user->id, user->username,
                user->password_salt, user->password_hash);
    }

    for (i = 0; i < bank->account_count; i++) {
        const Account *account = &bank->accounts[i];
        fprintf(accounts_file, "%s %.2f %d\n", account->account_number,
                account->balance, account->owner_id);
    }

    for (i = 0; i < bank->transaction_count; i++) {
        const Transaction *transaction = &bank->transactions[i];
        fprintf(transactions_file, "%s %s %s %.2f\n",
                transaction->operation_code, transaction->from_account,
                transaction->to_account, transaction->amount);
    }

    fclose(users_file);
    fclose(accounts_file);
    fclose(transactions_file);
    return 1;
}
