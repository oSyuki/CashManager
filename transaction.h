#ifndef TRANSACTION_H
#define TRANSACTION_H

#define MAX_TRANSACTIONS 50

typedef struct {
    int id;
    char description[100];
    float amount;
    int type;
} Transaction;

typedef struct {
    float totalIncome;
    float totalExpense;
    float finalBalance;
    int incomeCount;
    int expenseCount;
} FinancialReport;

void clearInputBuffer(void);

void listTransactions(Transaction transactions[], int totalTransactions);

int addIncome(Transaction transactions[], int totalTransactions, int id);
int addExpense(Transaction transactions[], int totalTransactions, int id);

float calculateBalance(Transaction transactions[], int totalTransactions);
FinancialReport calculateFinancialReport(Transaction transactions[], int totalTransactions);

int deleteTransactions(Transaction transactions[], int totalTransactions);
int updateTransaction(Transaction transactions[], int totalTransactions);

int getNextId(Transaction transactions[], int totalTransactions);

#endif
