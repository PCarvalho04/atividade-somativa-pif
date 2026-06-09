# Sistema de Manutenção de Contas Bancárias em C

> Trabalho Complementar — Programação em C
> Persistência de dados com **arquivo binário** e acesso direto via `fseek()` / `rewind()`

---

## Descrição

Sistema de cadastro e gerenciamento de contas bancárias desenvolvido em linguagem C. Os dados são armazenados em um **arquivo binário** (`contas.dat`) composto por registros de **tamanho fixo** (`sizeof(Cliente)`), permitindo acesso posicional direto a qualquer registro sem percorrer o arquivo inteiro.

---

## Funcionalidades

| Opção | Descrição                                         |
| :-----: | --------------------------------------------------- |
|    1    | Cadastrar novo cliente em uma posição específica |
|    2    | Consultar cliente pelo número da conta             |
|    3    | Atualizar o saldo de um cliente                     |
|    4    | Encerrar conta (marca o registro como inativo)      |
|    5    | Listar todos os clientes ativos                     |
|    6    | Repetir listagem usando `rewind()`                |
|    7    | Encerrar o programa                                 |

---

## Estrutura do Registro

```c
typedef struct {
    int    numero;       // número da conta
    char   nome[50];     // nome do titular
    double saldo;        // saldo atual
    int    status;       // CONTA_ATIVA (1) ou CONTA_VAZIA (0)
} Cliente;
```

---

## Funções de Arquivo Utilizadas

| Função     | Finalidade                                          |
| ------------ | --------------------------------------------------- |
| `fopen()`  | Abre o arquivo em modo binário de leitura/escrita  |
| `fseek()`  | Posiciona o cursor diretamente no registro desejado |
| `fread()`  | Lê um registro do arquivo                          |
| `fwrite()` | Grava um registro no arquivo                        |
| `rewind()` | Retorna o cursor ao início do arquivo              |

---

## Como Compilar e Executar

### Usando o Makefile

```bash
make        # compila
./contas    # executa
make clean  # remove o binário e o arquivo de dados
```

### Manualmente com gcc

```bash
gcc -Wall -Wextra -std=c99 -o contas contas.c
./contas
```

---

## Detalhes de Implementação

- **Como o acesso por posição funciona**: o arquivo guarda um cliente atrás do outro, sempre com o mesmo tamanho. Quando o programa precisa de um registro específico, ele usa `fseek()` para pular direto até aquela posição, sem ler os outros antes.
- **Encerrar conta não apaga os dados**: quando uma conta é encerrada, o programa só muda o campo `status` para inativo. O registro ainda fica no arquivo, mas é ignorado em todas as listagens.
- **Por que a opção 6 existe**: ela serve para mostrar o uso do `rewind()`. O programa primeiro lê o arquivo até o fim e depois chama `rewind()` para voltar ao começo, listando tudo de novo.
- **O arquivo é criado automaticamente**: se o arquivo `contas.dat` ainda não existir, o programa cria ele sozinho na primeira execução.

---

## Requisitos

- GCC (compilador C99 ou superior)
- Linux, macOS ou Windows (com MinGW)
