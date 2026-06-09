#ifndef BANK_H
#define BANK_H

#define MAX_USERS 20
#define MAX_NAME 30
#define MAX_PASSWORD 50
#define PASSWORD_SALT_HEX_SIZE 33
#define PASSWORD_HASH_HEX_SIZE 65
#define MAX_ACCOUNT_NUMBER 16
#define MAX_OPERATION_CODE 16
#define MAX_TRANSACTIONS 50

typedef struct {
    int id;
    char username[MAX_NAME];
    char password_salt[PASSWORD_SALT_HEX_SIZE];
    char password_hash[PASSWORD_HASH_HEX_SIZE];
} User;

typedef struct {
    char account_number[MAX_ACCOUNT_NUMBER];
    double balance;
    int owner_id;
} Account;

typedef struct {
    char operation_code[MAX_OPERATION_CODE];
    char from_account[MAX_ACCOUNT_NUMBER];
    char to_account[MAX_ACCOUNT_NUMBER];
    double amount;
} Transaction;

typedef struct {
    User users[MAX_USERS];
    int count;
    Account accounts[MAX_USERS];
    int account_count;
    Transaction transactions[MAX_TRANSACTIONS];
    int transaction_count;
} Bank;

#endif
