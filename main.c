
#include <ctype.h>
#include <stdio.h>

#include "transaction.h"
#include "storage.h"

static int showMenu(void) {

    int option;

    printf("============================\n");
    printf("         CASH MANAGER       \n");
    printf("============================\n");
    printf("\n");
    printf("[1] Registrar receita\n");
    printf("[2] Registrar despesa\n");
    printf("[3] Listar transacoes\n");
    printf("[4] Consultar saldo\n");
    printf("[5] Relatorio financeiro\n");
    printf("[6] Remover transacao\n");
    printf("[7] Editar transacao\n");
    printf("[0] Sair\n");
    printf("\n");
    printf("Escolha uma opcao:  ");

    if (scanf("%d", &option) != 1) {
        clearInputBuffer();
        return -1;
    }

    clearInputBuffer();

    return option;
}

static void showFinancialReport(const FinancialReport report) {

    printf("\n============================\n");
    printf("         RELATORIO FINAL        ");
    printf("\n============================\n");
    printf("\n");
    printf("Total de receitas: R$ %.2f\n", report.totalIncome);
    printf("Total de despesas: R$ %.2f\n", report.totalExpense);
    printf("Quantidade de receitas: %d\n", report.incomeCount);
    printf("Quantidade de despesas: %d\n", report.expenseCount);
    printf("Saldo final: R$ %.2f\n", report.finalBalance);
    printf("\n============================\n");
}

    int main(void) {
        Transaction transactions[MAX_TRANSACTIONS];

        int totalTransactions = loadTransactions(transactions);
        int nextId = getNextId(transactions, totalTransactions);

        int option;

        do {
            option = showMenu();

            switch (option) {
                case 1:
                    if (addIncome(transactions, totalTransactions, nextId)) {
                        totalTransactions++;
                        nextId++;
                        saveTransactions(transactions, totalTransactions);
                    }
                    break;

                case 2:
                    if (addExpense(transactions, totalTransactions, nextId)) {
                        totalTransactions++;
                        nextId++;
                        saveTransactions(transactions, totalTransactions);
                    }
                    break;

                case 3:
                    listTransactions(transactions, totalTransactions);
                    break;

                case 4: {
                    float balance = calculateBalance(transactions, totalTransactions);

                    printf("\n============================\n");
                    printf("Saldo atual: %.2f\n", balance);

                    char showTransactions;
                    int bf;

                    do {
                        printf("Deseja consultar as transacoes? [S/N]\n");

                        showTransactions = getchar();

                        while ((bf = getchar()) != '\n' && bf != EOF) {}

                        showTransactions = (char) tolower((unsigned char) showTransactions);

                        if (showTransactions != 's' && showTransactions != 'n') {
                            printf("Opcao invalida! Digite apenas S ou N.\n");
                        }

                    } while (showTransactions != 's' && showTransactions != 'n');

                    if (showTransactions == 's') {
                        listTransactions(transactions, totalTransactions);
                    } else {
                        printf("Voce escolheu NAO.\n");
                    }
                    break;
                }

                case 5: {
                    const FinancialReport report = calculateFinancialReport(transactions, totalTransactions);
                    showFinancialReport(report);

                    break;
                }
                case 6:
                    if (deleteTransactions(transactions, totalTransactions) == 1) {
                        totalTransactions--;
                        saveTransactions(transactions, totalTransactions);
                    }
                     break;

                case 7:
                    if (updateTransaction(transactions, totalTransactions)) {
                        saveTransactions(transactions, totalTransactions);
                    }
                     break;


                case 0:
                    printf("Até a próxima! Encerrando Money Manager...\n");
                     break;

                default:
                    printf("Opcao invalida!\n");
                    break;
                }

        } while (option != 0);

    return 0;
}