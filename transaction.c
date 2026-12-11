#include "transaction.h"
#include <stdio.h>
#include <string.h>

void clearInputBuffer(void) {
    int character;

    while ((character = getchar()) != '\n' && character != EOF);
}

void listTransactions(Transaction transactions[], int totalTransactions) {
    if (totalTransactions == 0) {
        printf("Nenhuma transacao cadastrada.\n");
        return;
    }

    for (int i = 0; i < totalTransactions; i++) {
        char* transactionType;
        if (transactions[i].type == 0) {
            transactionType = "Receita";
        }
        else if (transactions[i].type == 1) {
            transactionType = "Despesa";

        }
        else {
            transactionType = "Desconhecido";
        }

        printf("============================\n");
        printf("       Transacao ID: %d     \n", transactions[i].id);
        printf("============================\n");
        printf("\n");
        printf("Tipo de transacao: %s \n", transactionType);
        printf("ID: %d\n", transactions[i].id);
        printf("Descricao: %s\n", transactions[i].description);
        printf("Valor: R$ %.2f\n", transactions[i].amount);
    }
}

    int addIncome(Transaction transactions[], int totalTransactions, int id) {
        if (totalTransactions >= MAX_TRANSACTIONS) {
            printf("Limite de transações atingido!\n");
            return 0;
        }

        Transaction *income = &transactions[totalTransactions];

        income->id = id;
        income->type = 0;

        printf("Descricao da receita: ");
        scanf(" %99[^\n]", income->description);

        printf("Valor da receita: R$ ");
        scanf("%f", &income->amount);

        printf("Receita cadastrada com sucesso!\n");

        return 1;
    }

int addExpense(Transaction transactions[], int totalTransactions, int id) {
    if (totalTransactions >= MAX_TRANSACTIONS) {
        printf("Limite de transações atingido!\n");
        return 0;
    }

    Transaction *expense = &transactions[totalTransactions];

    expense->id = id;
    expense->type = 1;

    printf("Descricao da despesa: ");
    scanf(" %99[^\n]", expense->description);

    printf("Valor da despesa: R$ ");
    scanf("%f", &expense->amount);

    printf("Despesa cadastrada com sucesso!\n");

    return 1;
}

float calculateBalance(Transaction transactions[], int totalTransactions) {
    float balance = 0;

    for (int i = 0; i < totalTransactions; i++) {
        if (transactions[i].type == 0) {
            balance += transactions[i].amount;
        }

        else if (transactions[i].type == 1) {
            balance -= transactions[i].amount;
        }
    }
    return balance;
}

FinancialReport calculateFinancialReport (Transaction transactions[], int totalTransactions) {
    FinancialReport report;
    float totalIncome = 0;
    float totalExpense = 0;
    int incomeCount = 0;
    int expenseCount = 0;
    for (int i = 0; i < totalTransactions; i++) {
        if (transactions[i].type == 0) {
            incomeCount++;
            totalIncome += transactions[i].amount;
        }
        else if (transactions[i].type == 1) {
            expenseCount++;
            totalExpense += transactions[i].amount;
        }
    }
    report.totalIncome = totalIncome;
    report.totalExpense = totalExpense;
    report.finalBalance = totalIncome - totalExpense;
    report.incomeCount = incomeCount;
    report.expenseCount = expenseCount;
    return report;
}

int deleteTransactions(Transaction transactions[], int totalTransactions) {
    int id;

    printf("Digite o ID da transacao que deseja remover: ");
    scanf("%d", &id);

    for (int i = 0; i < totalTransactions; i++) {
        if (transactions[i].id == id) {
            int removedID = id;

                printf("Transacao vinculada ao ID %d foi deletada com sucesso! \n", removedID);

            for (int j = i; j < totalTransactions - 1; j++) {
                transactions[j] = transactions[j + 1];
            }
            return 1;
        }
    }
    printf("ID: ''%d'' nao encontrado, digite um ID valido. \n", id);
    return 0;
}


int updateTransaction(Transaction transactions[], int totalTransactions) {
    int id;

    printf("Digite o ID da transacao que deseja editar: ");
    scanf("%d", &id);

    for (int i = 0; i < totalTransactions; i++) {

        if (transactions[i].id == id) {

            int updateOption;

            do {
                printf("\nQuais dados deseja atualizar?\n");
                printf("[1] Tipo\n");
                printf("[2] Valor\n");
                printf("[3] Descricao\n");
                printf("[4] Cancelar\n");

                scanf("%d", &updateOption);

                switch (updateOption) {
                    case 1: {
                        do {
                            printf("Informe o novo tipo da transacao: \n");
                            scanf("%d", &transactions[i].type);

                            if (transactions[i].type != 0 && transactions[i].type != 1) {
                                printf("Tipo invalido! O tipo deve ser: \n[0]Receita\n[1]Despesa \n");
                            }
                        } while (transactions[i].type != 0 && transactions[i].type != 1);
                    }
                    break;

                    case 2: {
                        do {
                            printf("Informe o novo valor da transacao: \n");
                            scanf("%f", &transactions[i].amount);

                            if (transactions[i].amount <= 0) {
                                printf("Valor invalido! O valor deve ser maior que 0. \n");
                            }
                        } while (transactions[i].amount <= 0);
                    }
                        break;

                    case 3: {
                        printf("Informe a nova descricao da transacao: \n");
                        clearInputBuffer();

                        fgets(transactions[i].description,
                              sizeof(transactions[i].description),
                              stdin);

                        transactions[i].description[
                            strcspn(transactions[i].description, "\n")
                        ] = '\0';

                        break;
                    }
                    case 4:
                        printf("Voltando ao menu...\n");
                        break;

                    default:
                        printf("Opcao invalida!\n");
                        break;
                }

            } while (updateOption != 4);

            return 1;
        }
    }

    printf("Transacao nao encontrada!\n");
    return 0;
}

int getNextId(Transaction transactions[], int totalTransactions) {
    int highestId = 0;

    for (int i = 0; i < totalTransactions; i++) {
        if (transactions[i].id > highestId) {
            highestId = transactions[i].id;
        }
    }

    return highestId + 1;
}