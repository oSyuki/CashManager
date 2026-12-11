# CashManager 1.0
## Documentação Técnica

## 1. Visão geral

O CashManager é uma aplicação de gerenciamento financeiro pessoal desenvolvida em linguagem C, utilizando o padrão C11.

O projeto possui arquitetura modular, dividida em três componentes principais:

- **Main:** controla o fluxo de execução e a interação com o usuário.
- **Transaction:** concentra as operações e regras relacionadas às transações financeiras.
- **Storage:** gerencia a leitura e gravação dos dados em arquivos.

A comunicação entre os módulos é realizada por meio de arquivos de cabeçalho (`.h`), que disponibilizam as declarações necessárias para cada componente.

## 2. Estrutura do projeto

```text
TaskManager/
│
├── main.c
├── transaction.c
├── transaction.h
├── storage.c
├── storage.h
├── CMakeLists.txt
├── .gitignore
├── transactions.txt
│
└── docs/
    ├── MANUAL.md
    └── TECHNICAL.md
```

### Descrição dos arquivos

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | Fluxo principal e interface do programa |
| `transaction.c` | Operações e lógica das transações |
| `transaction.h` | Estruturas, constantes e protótipos |
| `storage.c` | Persistência dos dados |
| `storage.h` | Interface do módulo de armazenamento |
| `CMakeLists.txt` | Configuração da compilação |
| `transactions.txt` | Armazenamento local dos registros |

## 3. Estruturas de dados

### 3.1 Transaction

Representa uma transação financeira.

```c
typedef struct {
    int id;
    char description[100];
    float amount;
    int type;
} Transaction;
```

**Atributos:**

- `id`: identificador único da transação.
- `description`: descrição da operação.
- `amount`: valor financeiro.
- `type`: tipo da transação, sendo 0 para receita e 1 para despesa.

### 3.2 FinancialReport

Armazena os resultados do relatório financeiro.

```c
typedef struct {
    float totalIncome;
    float totalExpense;
    float finalBalance;
    int incomeCount;
    int expenseCount;
} FinancialReport;
```

**Atributos:**

- `totalIncome`: soma das receitas.
- `totalExpense`: soma das despesas.
- `finalBalance`: saldo final calculado.
- `incomeCount`: quantidade de receitas.
- `expenseCount`: quantidade de despesas.

## 4. Constantes

Definida em `transaction.h`:

```c
#define MAX_TRANSACTIONS 50
```

Determina a capacidade máxima de transações armazenadas na estrutura em memória.

## 5. Módulo Transaction

Arquivos: `transaction.c` e `transaction.h`.

Responsável pelo gerenciamento das transações e pelos cálculos financeiros.

### Funções disponíveis

| Função | Responsabilidade |
|---|---|
| `clearInputBuffer()` | Limpa o buffer de entrada |
| `listTransactions()` | Exibe as transações cadastradas |
| `addIncome()` | Registra uma receita |
| `addExpense()` | Registra uma despesa |
| `calculateBalance()` | Calcula o saldo atual |
| `calculateFinancialReport()` | Gera os dados do relatório |
| `deleteTransactions()` | Remove uma transação |
| `updateTransaction()` | Edita uma transação |
| `getNextId()` | Gera o próximo identificador |

### 5.1 Cadastro

As funções `addIncome()` e `addExpense()` recebem o array de transações, a quantidade atual de registros e o próximo ID disponível.

Uma posição livre do array é utilizada para armazenar a nova transação.

O campo `type` diferencia receitas e despesas.

### 5.2 Cálculo de saldo

A função `calculateBalance()` percorre todas as transações.

- Receita: adiciona o valor ao saldo.
- Despesa: subtrai o valor do saldo.

### 5.3 Relatório financeiro

A função `calculateFinancialReport()` percorre os registros e acumula:

- Total de receitas.
- Total de despesas.
- Quantidade de cada tipo de transação.
- Saldo final.

Os resultados são retornados por meio de uma estrutura `FinancialReport`.

### 5.4 Remoção

A função `deleteTransactions()` localiza uma transação pelo ID.

Após encontrar o registro, os elementos posteriores são deslocados uma posição para a esquerda, mantendo a continuidade do array.

### 5.5 Edição

A função `updateTransaction()` localiza uma transação pelo ID e disponibiliza alterações em seu tipo, valor ou descrição.

### 5.6 Identificadores

A função `getNextId()` percorre as transações existentes e identifica o maior ID registrado.

O próximo identificador será calculado adicionando 1 ao maior valor encontrado.

Isso evita reutilizar IDs de transações removidas.

## 6. Módulo Storage

Arquivos: `storage.c` e `storage.h`.

Responsável pela persistência dos registros financeiros.

### Funções disponíveis

| Função | Responsabilidade |
|---|---|
| `loadTransactions()` | Carrega os registros do arquivo |
| `saveTransactions()` | Salva os registros no arquivo |

### 6.1 Carregamento

A função `loadTransactions()` utiliza `fopen()` no modo de leitura (`"r"`).

Os dados são recuperados com `fscanf()` e armazenados no array de transações.

Caso o arquivo não possa ser aberto, a função retorna zero.

### 6.2 Salvamento

A função `saveTransactions()` utiliza `fopen()` no modo de escrita (`"w"`).

Cada transação é gravada em uma linha, utilizando o formato:

```text
ID;TIPO;VALOR;DESCRICAO
```

Exemplo:

```text
1;0;2500.00;Salario
2;1;569.45;Compra do mes
```

O arquivo utilizado é definido pela constante interna `TRANSACTIONS_FILE`.

## 7. Módulo Main

Arquivo: `main.c`.

Responsável por coordenar a execução do programa.

### Principais responsabilidades

- Apresentar o menu principal.
- Capturar as opções do usuário.
- Chamar as funções dos módulos Transaction e Storage.
- Controlar a quantidade de transações.
- Atualizar os identificadores.
- Solicitar o salvamento dos dados após alterações.

A função `main()` inicia carregando os registros existentes e calculando o próximo ID disponível.

Em seguida, mantém o menu em execução até que o usuário escolha a opção de encerramento.

## 8. Fluxo de execução

1. Inicialização do programa.
2. Carregamento dos registros armazenados.
3. Cálculo do próximo ID.
4. Exibição do menu.
5. Processamento da opção selecionada.
6. Execução da operação correspondente.
7. Salvamento dos dados quando necessário.
8. Retorno ao menu principal.
9. Encerramento do programa.

## 9. Compilação

O projeto utiliza CMake para gerenciar a compilação.

Configuração atual:

```cmake
cmake_minimum_required(VERSION 4.4)
project(TaskManager C)

set(CMAKE_C_STANDARD 11)

add_executable(TaskManager
    main.c
    transaction.c
    storage.c
)
```

Os arquivos `.c` são compilados e vinculados para gerar o executável `TaskManager`.

Os arquivos `.h` fornecem as declarações compartilhadas entre os módulos.

## 10. Conceitos de C aplicados

O desenvolvimento do CashManager utiliza os seguintes conceitos:

- Tipos estruturados (`struct`).
- Arrays de estruturas.
- Ponteiros.
- Funções e passagem de parâmetros.
- Separação entre declaração e implementação.
- Pré-processador e include guards.
- Manipulação de arquivos.
- Leitura e escrita com `stdio.h`.
- Manipulação de strings.
- Modularização.
- Compilação e linkedição.

## 11. Limitações técnicas conhecidas

A versão atual possui algumas limitações:

- Capacidade fixa de 50 transações.
- Validação incompleta de entradas numéricas.
- Persistência baseada em arquivo de texto.
- Formato de armazenamento não suporta descrições contendo ponto e vírgula.
- Não há tratamento completo de arquivos corrompidos.
- Os valores financeiros utilizam `float`, podendo apresentar imprecisões de representação.
- A lógica de transações ainda possui interação direta com o terminal.
- O retorno das operações de salvamento ainda não é verificado pelo módulo principal.

## 12. Possíveis evoluções

Funcionalidades planejadas para versões futuras:

- Interface gráfica.
- Separação entre lógica de negócio e interface.
- Validação robusta de entradas.
- Melhor tratamento de erros de armazenamento.
- Maior capacidade de transações.
- Representação monetária utilizando centavos inteiros.
- Relatórios mais detalhados.
- Visualização gráfica de receitas e despesas.
- Previsões financeiras.

---

**Projeto:** CashManager

**Versão:** 1.0

**Linguagem:** C11

**Build system:** CMake