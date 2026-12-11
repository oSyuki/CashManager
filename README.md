# CashManager

Um gerenciador financeiro pessoal desenvolvido em **C**, com foco em organização, modularização e persistência de dados.

O CashManager permite registrar receitas e despesas, acompanhar o saldo e consultar relatórios financeiros diretamente pelo terminal.

## Funcionalidades

- **Registro de receitas:** cadastra entradas financeiras.
- **Registro de despesas:** cadastra saídas financeiras.
- **Listagem:** exibe todas as transações registradas.
- **Consulta de saldo:** calcula o saldo atual.
- **Relatório financeiro:** apresenta totais e quantidades de receitas e despesas.
- **Edição de transações:** permite atualizar tipo, valor e descrição.
- **Remoção de transações:** exclui registros pelo ID.
- **Persistência de dados:** mantém os registros salvos em arquivo, mesmo após o encerramento do programa.

## Tecnologias utilizadas

- Linguagem C (C11)
- CMake
- CLion
- Git e GitHub

## Estrutura do projeto

```text
CashManager/
├── docs/
│   ├── MANUAL.md
│   └── TECHNICAL.md
├── main.c
├── transaction.c
├── transaction.h
├── storage.c
├── storage.h
├── CMakeLists.txt
└── .gitignore
```

## Como executar

### Pelo executável (Windows)

1. Acesse a seção [Releases](../../releases) do repositório.
2. Baixe o pacote da versão mais recente.
3. Extraia os arquivos para uma pasta de sua preferência.
4. Execute `CashManager.exe`.

### Pré-requisitos para compilação

- Compilador C compatível com C11.
- CMake 4.4 ou superior.
- Uma IDE ou ambiente de desenvolvimento configurado.

### Pelo CLion

1. Clone o repositório.
2. Abra o projeto no CLion.
3. Aguarde a configuração do CMake.
4. Execute o projeto pela IDE.

### Pelo terminal

Na pasta raiz do projeto, execute:

```bash
cmake -S . -B build
cmake --build build
```

## Armazenamento

As transações são armazenadas localmente no arquivo `transactions.txt`.

Esse arquivo é ignorado pelo Git para evitar o envio de informações financeiras pessoais ao repositório.

Caso o arquivo ainda não exista, o programa poderá criá-lo automaticamente durante a utilização.

## Documentação

- [Manual do usuário](docs/MANUAL.md)
- [Documentação técnica](docs/TECHNICAL.md)

## Limitações atuais

- Limite de 50 transações.
- Interface exclusivamente via terminal.
- Não possui autenticação ou múltiplos usuários.
- Os valores financeiros utilizam o tipo `float`.

## Objetivo do projeto

O CashManager foi desenvolvido como projeto prático de aprendizado da linguagem C, explorando conceitos como estruturas, arrays, ponteiros, modularização, manipulação de arquivos e controle de versão.

O projeto também serve como base para futuras melhorias, incluindo uma interface gráfica e novos recursos de gerenciamento financeiro.