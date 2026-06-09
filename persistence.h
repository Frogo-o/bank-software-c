#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "bank.h"

void load_bank(Bank *bank);
int save_bank(const Bank *bank);

#endif
