#include "storage.h"
#include <stdio.h>

#define TRANSACTIONS_FILE "transactions.txt"

int loadTransactions(Transaction transactions[]) {
    int totalTransactions = 0;
    FILE *file = fopen(TRANSACTIONS_FILE, "r");

    if (file == NULL) {
        return 0;
    }

    while (
        totalTransactions < MAX_TRANSACTIONS &&
        fscanf(
            file,
            "%d;%d;%f;%99[^\n]\n",
            &transactions[totalTransactions].id,
            &transactions[totalTransactions].type,
            &transactions[totalTransactions].amount,
            transactions[totalTransactions].description
        ) == 4
    ) {
        totalTransactions++;
    }

    fclose(file);
    return totalTransactions;
}

int saveTransactions(Transaction transactions[], int totalTransactions) {
    FILE *file = fopen(TRANSACTIONS_FILE, "w");

    if (file == NULL) {
        return 0;
    }

    for (int i = 0; i < totalTransactions; i++) {
        fprintf(
            file,
            "%d;%d;%.2f;%s\n",
            transactions[i].id,
            transactions[i].type,
            transactions[i].amount,
            transactions[i].description
        );
    }

    fclose(file);
    return 1;
}