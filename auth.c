#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "password.h"

static int next_user_id(const Bank *bank) {
    int i;
    int max_id = 0;

    for (i = 0; i < bank->count; i++) {
        if (bank->users[i].id > max_id) {
            max_id = bank->users[i].id;
        }
    }

    for (i = 0; i < bank->account_count; i++) {
        if (bank->accounts[i].owner_id > max_id) {
            max_id = bank->accounts[i].owner_id;
        }
    }
    return max_id + 1;
}

int register_user(Bank *bank, const char *username, const char *password) {
    int i;
    User *new_user;

    if (bank->count >= MAX_USERS || bank->account_count >= MAX_USERS ||
        username[0] == '\0' || password[0] == '\0') {
        return 0;
    }

    for (i = 0; i < bank->count; i++) {
        if (strcmp(bank->users[i].username, username) == 0) {
            return 0;
        }
    }

    new_user = &bank->users[bank->count];
    new_user->id = next_user_id(bank);
    snprintf(new_user->username, MAX_NAME, "%s", username);

    if (!protect_password(password, new_user->password_salt,
                          new_user->password_hash)) {
        return 0;
    }
    bank->count++;

    bank->accounts[bank->account_count].owner_id = new_user->id;
    snprintf(bank->accounts[bank->account_count].account_number,
             MAX_ACCOUNT_NUMBER, "BG%06d", new_user->id);
    bank->accounts[bank->account_count].balance = 0.0;
    bank->account_count++;

    return 1;
}

User *login_user(Bank *bank, const char *username, const char *password) {
    int i;

    for (i = 0; i < bank->count; i++) {
        if (strcmp(bank->users[i].username, username) == 0 &&
            verify_password(password, bank->users[i].password_salt,
                            bank->users[i].password_hash)) {
            return &bank->users[i];
        }
    }

    return NULL;
}
