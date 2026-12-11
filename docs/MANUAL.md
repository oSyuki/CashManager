# CashManager 1.0
## Manual do Usuário

### 1. Sobre o projeto

O CashManager é um gerenciador financeiro pessoal desenvolvido em linguagem C. Seu objetivo é permitir o registro e acompanhamento de receitas e despesas por meio de uma interface de terminal.

O programa utiliza armazenamento em arquivos para preservar os registros entre execuções.

### 2. Funcionalidades

- Cadastro de receitas.
- Cadastro de despesas.
- Listagem de transações.
- Consulta de saldo atual.
- Geração de relatório financeiro.
- Edição de transações existentes.
- Remoção de transações.
- Salvamento e carregamento automático dos registros.

### 3. Como executar

O projeto foi desenvolvido em C utilizando CMake.

Para executar pelo CLion:

1. Abra o projeto no CLion.
2. Aguarde a configuração do CMake.
3. Execute a configuração `TaskManager`.

O programa será iniciado no terminal integrado.

### 4. Menu principal

Ao iniciar, o usuário encontrará as seguintes opções:

| Opção | Funcionalidade |
|---|---|
| 1 | Registrar receita |
| 2 | Registrar despesa |
| 3 | Listar transações |
| 4 | Consultar saldo |
| 5 | Relatório financeiro |
| 6 | Remover transação |
| 7 | Editar transação |
| 0 | Encerrar o programa |

### 5. Registrando uma receita

1. Selecione a opção 1.
2. Informe a descrição da receita.
3. Informe o valor recebido.

Exemplo:

- Descrição: Salário
- Valor: 2500.00

O sistema atribuirá automaticamente um ID à transação.

### 6. Registrando uma despesa

1. Selecione a opção 2.
2. Informe a descrição da despesa.
3. Informe o valor gasto.

Exemplo:

- Descrição: Compra do mês
- Valor: 569.45

### 7. Listando transações

Selecione a opção 3 para visualizar todas as transações cadastradas.

Cada registro apresenta:

- ID.
- Tipo da transação.
- Descrição.
- Valor.

### 8. Consultando o saldo

Selecione a opção 4.

O sistema calculará o saldo considerando todas as receitas e despesas registradas.

Receitas aumentam o saldo, enquanto despesas diminuem o saldo.

Também será possível escolher se deseja visualizar a lista de transações.

### 9. Relatório financeiro

Selecione a opção 5 para visualizar:

- Total de receitas.
- Total de despesas.
- Quantidade de receitas.
- Quantidade de despesas.
- Saldo final.

### 10. Editando uma transação

Selecione a opção 7 e informe o ID da transação desejada.

Será possível modificar:

1. Tipo da transação.
2. Valor.
3. Descrição.

A edição será salva automaticamente após a conclusão da operação.

### 11. Removendo uma transação

Selecione a opção 6 e informe o ID da transação que deseja remover.

O registro será removido e os dados restantes serão salvos.

### 12. Armazenamento dos dados

Os registros são armazenados localmente no arquivo `transactions.txt`.

O programa carrega os dados automaticamente ao iniciar e atualiza o arquivo após operações de cadastro, edição e remoção.

**Importante:** não exclua ou modifique manualmente esse arquivo enquanto estiver utilizando o programa.

### 13. Limitações da versão

- Capacidade máxima de 50 transações.
- Interface exclusivamente via terminal.
- Não possui autenticação de usuários.
- Não possui sincronização em nuvem.
- A validação de entradas ainda possui limitações.

### 14. Tecnologias utilizadas

- Linguagem C.
- CMake.
- CLion.
- Git e GitHub.