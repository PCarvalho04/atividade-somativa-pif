# Sistema de Manutenção de Contas Bancárias em C

Trabalho prático de Programação em C — arquivo binário com acesso direto via `fseek()`.

## Descrição

Este programa implementa um sistema de manutenção de contas bancárias que persiste os dados em um **arquivo binário** (`contas.dat`) composto por registros de **tamanho fixo** (`sizeof(Cliente)`).

### Funcionalidades

| Opção | Descrição |
|-------|-----------|
| 1 | Cadastrar um novo cliente em uma posição específica |
| 2 | Consultar um cliente pelo número da conta |
| 3 | Atualizar o saldo de um cliente |
| 4 | Encerrar conta (marca o registro como inativo) |
| 5 | Listar todos os clientes ativos |
| 6 | Repetir a listagem usando `rewind()` |
| 7 | Encerrar o programa |

## Estrutura do Registro

```c
typedef struct {
    int    numero;          // número da conta
    char   nome[50];        // nome do titular
    double saldo;           // saldo atual
    int    status;          // CONTA_ATIVA (1) ou CONTA_VAZIA (0)
} Cliente;
```

## Funções do Arquivo Binário

| Função | Uso no projeto |
|--------|----------------|
| `fopen("contas.dat", "r+b")` | Abre o arquivo para leitura e escrita em modo binário |
| `fseek(fp, pos * sizeof(Cliente), SEEK_SET)` | Posiciona o cursor no registro desejado |
| `fread(&c, sizeof(Cliente), 1, fp)` | Lê um registro do arquivo |
| `fwrite(&c, sizeof(Cliente), 1, fp)` | Grava um registro no arquivo |
| `rewind(fp)` | Retorna o cursor ao início do arquivo para releitura |

## Como Compilar e Executar

### Usando o Makefile

```bash
# Compilar
make

# Executar
./contas

# Limpar binário e arquivo de dados
make clean
```

### Manualmente com gcc

```bash
gcc -Wall -Wextra -std=c99 -o contas contas.c
./contas
```

## Detalhes de Implementação

- **Acesso posicional**: cada posição `n` no arquivo corresponde ao byte `n × sizeof(Cliente)`. O `fseek()` é usado para saltar diretamente para essa posição antes de ler ou gravar.
- **Encerramento de conta**: o registro não é excluído fisicamente; apenas o campo `status` é marcado como `CONTA_VAZIA`. Isso mantém o endereçamento dos demais registros estável.
- **`rewind()`**: a opção 6 avança até o final do arquivo e depois chama `rewind()` para demonstrar o retorno ao início, relendo todos os registros.
- **Criação automática**: se o arquivo `contas.dat` não existir, ele é criado automaticamente na primeira execução.

## Requisitos

- GCC (ou outro compilador C99)
- Sistema Linux/macOS/Windows (mingw)
