#ifndef AUTH_H
#define AUTH_H

#include "bank.h"

int register_user(Bank *bank, const char *username, const char *password);
User *login_user(Bank *bank, const char *username, const char *password);

#endif
