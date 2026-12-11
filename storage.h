#ifndef STORAGE_H
#define STORAGE_H

#include "transaction.h"

int loadTransactions(Transaction transactions[]);
int saveTransactions(Transaction transactions[], int totalTransactions);

#endif