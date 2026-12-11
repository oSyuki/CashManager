
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_TRANSACTIONS 50
#define TRANSACTIONS_FILE "transactions.txt"

typedef struct {
    int id;
    char description[100];
    float amount;
    int type;
} Transaction;

void clearInputBuffer(void) {
    int character;

    while ((character = getchar()) != '\n' && character != EOF);
}


int showMenu(void) {

    int option;

    printf("============================\n");
    printf("        MONEY MANAGER      \n");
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

typedef struct {
    float totalIncome;
    float totalExpense;
    float finalBalance;
    int incomeCount;
    int expenseCount;
} FinancialReport;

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

static int deleteTransactions(Transaction transactions[], int totalTransactions) {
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
        &transactions[totalTransactions].id, &transactions[totalTransactions].type, &transactions[totalTransactions].amount, transactions[totalTransactions].description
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