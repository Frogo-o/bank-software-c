#include <stdio.h>
#include <string.h>
#include "operations.h"

int deposit(Account *account, double amount) {
    if (amount <= 0.0) {
        return 0;
    }

    account->balance += amount;
    return 1;
}

int withdraw(Account *account, double amount) {
    if (amount <= 0.0 || amount > account->balance) {
        return 0;
    }

    account->balance -= amount;
    return 1;
}

Account *find_account_by_number(Bank *bank, const char *account_number) {
    int i;

    for (i = 0; i < bank->account_count; i++) {
        if (strcmp(bank->accounts[i].account_number, account_number) == 0) {
            return &bank->accounts[i];
        }
    }

    return NULL;
}

Account *find_account_by_owner(Bank *bank, int owner_id) {
    int i;

    for (i = 0; i < bank->account_count; i++) {
        if (bank->accounts[i].owner_id == owner_id) {
            return &bank->accounts[i];
        }
    }

    return NULL;
}

int queue_transfer(Bank *bank, Account *sender, const char *receiver_account, double amount) {
    Account *receiver = find_account_by_number(bank, receiver_account);
    Transaction *transaction;

    if (receiver == NULL || receiver == sender || amount <= 0.0 ||
        bank->transaction_count >= MAX_TRANSACTIONS) {
        return 0;
    }

    transaction = &bank->transactions[bank->transaction_count];
    strcpy(transaction->operation_code, "TRANSFER");
    strcpy(transaction->from_account, sender->account_number);
    strcpy(transaction->to_account, receiver_account);
    transaction->amount = amount;
    bank->transaction_count++;
    return 1;
}

int process_transactions(Bank *bank) {
    int i;
    int successful = 0;

    for (i = 0; i < bank->transaction_count; i++) {
        Transaction *transaction = &bank->transactions[i];
        Account *sender = find_account_by_number(bank, transaction->from_account);
        Account *receiver = find_account_by_number(bank, transaction->to_account);

        if (strcmp(transaction->operation_code, "TRANSFER") != 0) {
            printf("Transaction failed: unknown operation %s.\n",
                   transaction->operation_code);
        } else if (sender == NULL || receiver == NULL) {
            printf("Transaction failed: account does not exist.\n");
        } else if (!withdraw(sender, transaction->amount)) {
            printf("Transaction failed: insufficient balance in %s.\n",
                   transaction->from_account);
        } else {
            deposit(receiver, transaction->amount);
            successful++;
        }
    }

    bank->transaction_count = 0;
    return successful;
}
