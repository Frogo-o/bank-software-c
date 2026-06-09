#ifndef OPERATIONS_H
#define OPERATIONS_H

#include "bank.h"

int deposit(Account *account, double amount);
int withdraw(Account *account, double amount);
int queue_transfer(Bank *bank, Account *sender, const char *receiver_account, double amount);
int process_transactions(Bank *bank);
Account *find_account_by_number(Bank *bank, const char *account_number);
Account *find_account_by_owner(Bank *bank, int owner_id);

#endif
