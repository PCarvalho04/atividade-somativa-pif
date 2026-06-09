/*
 * Sistema de Manutenção de Contas Bancárias
 * Utiliza arquivo binário com registros de tamanho fixo.
 * Acesso posicional via fseek(), leitura/escrita via fread()/fwrite(),
 * e rewind() para reiniciar a leitura do arquivo.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO_DADOS "contas.dat"
#define MAX_NOME      50
#define CONTA_VAZIA   0
#define CONTA_ATIVA   1

/* ── Estrutura do registro ─────────────────────────────────────── */
typedef struct {
    int    numero;          /* número da conta                     */
    char   nome[MAX_NOME];  /* nome do titular                     */
    double saldo;           /* saldo atual                         */
    int    status;          /* CONTA_ATIVA (1) ou CONTA_VAZIA (0)  */
} Cliente;

/* ── Protótipos ─────────────────────────────────────────────────── */
FILE *abrirArquivo(const char *modo);
void  cadastrarCliente(void);
void  consultarCliente(void);
void  atualizarSaldo(void);
void  encerrarConta(void);
void  listarClientes(void);
void  repetirListagem(void);
void  exibirMenu(void);
void  limparBuffer(void);

/* ================================================================
 *  MAIN
 * ================================================================ */
int main(void) {
    int opcao;

    printf("======================================\n");
    printf("  Sistema de Manutenção de Contas\n");
    printf("======================================\n\n");

    do {
        exibirMenu();
        printf("Opção: ");
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            opcao = -1;
        }
        limparBuffer();

        switch (opcao) {
            case 1: cadastrarCliente(); break;
            case 2: consultarCliente(); break;
            case 3: atualizarSaldo();   break;
            case 4: encerrarConta();    break;
            case 5: listarClientes();   break;
            case 6: repetirListagem();  break;
            case 7:
                printf("\nSistema encerrado. Até logo!\n");
                break;
            default:
                printf("\nOpção inválida. Tente novamente.\n");
        }

        if (opcao != 7) {
            printf("\nPressione ENTER para continuar...");
            getchar();
        }

    } while (opcao != 7);

    return 0;
}

/* ================================================================
 *  Exibe o menu principal
 * ================================================================ */
void exibirMenu(void) {
    printf("\n------ MENU ------\n");
    printf("1. Cadastrar novo cliente\n");
    printf("2. Consultar cliente\n");
    printf("3. Atualizar saldo\n");
    printf("4. Encerrar conta\n");
    printf("5. Listar todos os clientes\n");
    printf("6. Repetir listagem (rewind)\n");
    printf("7. Sair\n");
    printf("------------------\n");
}

/* ================================================================
 *  Abre o arquivo de dados no modo indicado.
 *  Retorna NULL em caso de erro.
 * ================================================================ */
FILE *abrirArquivo(const char *modo) {
    FILE *fp = fopen(ARQUIVO_DADOS, modo);
    if (fp == NULL && modo[0] != 'w') {
        /* Arquivo ainda não existe → cria vazio */
        fp = fopen(ARQUIVO_DADOS, "wb");
        if (fp) fclose(fp);
        fp = fopen(ARQUIVO_DADOS, modo);
    }
    return fp;
}

/* ================================================================
 *  Limpa o buffer de entrada
 * ================================================================ */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ================================================================
 *  1. Cadastrar um novo cliente em uma posição específica
 * ================================================================ */
void cadastrarCliente(void) {
    Cliente c;
    FILE   *fp;
    long    posicao;
    int     num;

    printf("\n=== Cadastrar Cliente ===\n");
    printf("Informe a posição (0, 1, 2, ...): ");
    if (scanf("%d", &num) != 1 || num < 0) {
        printf("Posição inválida.\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    /* Verifica se a posição já está ocupada */
    fp = abrirArquivo("r+b");
    if (fp == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    posicao = (long)num * (long)sizeof(Cliente);
    fseek(fp, posicao, SEEK_SET);

    if (fread(&c, sizeof(Cliente), 1, fp) == 1 && c.status == CONTA_ATIVA) {
        printf("Posição já ocupada pela conta %d (%s).\n", c.numero, c.nome);
        fclose(fp);
        return;
    }

    /* Preenche o novo registro */
    printf("Número da conta: ");
    if (scanf("%d", &c.numero) != 1) {
        printf("Entrada inválida.\n");
        fclose(fp);
        limparBuffer();
        return;
    }
    limparBuffer();

    printf("Nome do titular: ");
    fgets(c.nome, MAX_NOME, stdin);
    c.nome[strcspn(c.nome, "\n")] = '\0';   /* remove '\n' */

    printf("Saldo inicial: R$ ");
    if (scanf("%lf", &c.saldo) != 1) {
        printf("Entrada inválida.\n");
        fclose(fp);
        limparBuffer();
        return;
    }
    limparBuffer();
    c.status = CONTA_ATIVA;

    /* Grava na posição escolhida */
    fseek(fp, posicao, SEEK_SET);
    if (fwrite(&c, sizeof(Cliente), 1, fp) != 1) {
        printf("Erro ao gravar o registro.\n");
    } else {
        printf("Cliente cadastrado com sucesso na posição %d.\n", num);
    }

    fclose(fp);
}

/* ================================================================
 *  2. Consultar um cliente pelo número da conta
 * ================================================================ */
void consultarCliente(void) {
    Cliente c;
    FILE   *fp;
    int     num, encontrado = 0;

    printf("\n=== Consultar Cliente ===\n");
    printf("Número da conta: ");
    if (scanf("%d", &num) != 1) {
        printf("Entrada inválida.\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    fp = abrirArquivo("rb");
    if (fp == NULL) {
        printf("Arquivo de dados não encontrado.\n");
        return;
    }

    /* Percorre todos os registros procurando o número */
    while (fread(&c, sizeof(Cliente), 1, fp) == 1) {
        if (c.status == CONTA_ATIVA && c.numero == num) {
            printf("\n--- Dados do Cliente ---\n");
            printf("Conta : %d\n", c.numero);
            printf("Nome  : %s\n", c.nome);
            printf("Saldo : R$ %.2f\n", c.saldo);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("Conta %d não encontrada ou inativa.\n", num);

    fclose(fp);
}

/* ================================================================
 *  3. Atualizar o saldo de um cliente
 * ================================================================ */
void atualizarSaldo(void) {
    Cliente c;
    FILE   *fp;
    int     num, encontrado = 0;
    double  novoSaldo;
    long    posicao;

    printf("\n=== Atualizar Saldo ===\n");
    printf("Número da conta: ");
    if (scanf("%d", &num) != 1) {
        printf("Entrada inválida.\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    fp = abrirArquivo("r+b");
    if (fp == NULL) {
        printf("Arquivo de dados não encontrado.\n");
        return;
    }

    posicao = 0;
    while (fread(&c, sizeof(Cliente), 1, fp) == 1) {
        if (c.status == CONTA_ATIVA && c.numero == num) {
            printf("Saldo atual: R$ %.2f\n", c.saldo);
            printf("Novo saldo : R$ ");
            if (scanf("%lf", &novoSaldo) != 1) {
                printf("Entrada inválida.\n");
                fclose(fp);
                limparBuffer();
                return;
            }
            limparBuffer();

            c.saldo = novoSaldo;

            /* Volta ao início deste registro e regrava */
            fseek(fp, posicao, SEEK_SET);
            if (fwrite(&c, sizeof(Cliente), 1, fp) != 1)
                printf("Erro ao gravar o registro.\n");
            else
                printf("Saldo atualizado com sucesso.\n");

            encontrado = 1;
            break;
        }
        posicao += (long)sizeof(Cliente);
    }

    if (!encontrado)
        printf("Conta %d não encontrada ou inativa.\n", num);

    fclose(fp);
}

/* ================================================================
 *  4. Encerrar conta (marcar como CONTA_VAZIA)
 * ================================================================ */
void encerrarConta(void) {
    Cliente c;
    FILE   *fp;
    int     num, encontrado = 0;
    long    posicao;

    printf("\n=== Encerrar Conta ===\n");
    printf("Número da conta: ");
    if (scanf("%d", &num) != 1) {
        printf("Entrada inválida.\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    fp = abrirArquivo("r+b");
    if (fp == NULL) {
        printf("Arquivo de dados não encontrado.\n");
        return;
    }

    posicao = 0;
    while (fread(&c, sizeof(Cliente), 1, fp) == 1) {
        if (c.status == CONTA_ATIVA && c.numero == num) {
            printf("Encerrar a conta de '%s'? (s/n): ", c.nome);
            char resp;
            resp = getchar();
            limparBuffer();

            if (resp == 's' || resp == 'S') {
                c.status = CONTA_VAZIA;
                fseek(fp, posicao, SEEK_SET);
                if (fwrite(&c, sizeof(Cliente), 1, fp) != 1)
                    printf("Erro ao atualizar o registro.\n");
                else
                    printf("Conta encerrada com sucesso.\n");
            } else {
                printf("Operação cancelada.\n");
            }
            encontrado = 1;
            break;
        }
        posicao += (long)sizeof(Cliente);
    }

    if (!encontrado)
        printf("Conta %d não encontrada ou já encerrada.\n", num);

    fclose(fp);
}

/* ================================================================
 *  5. Listar todos os clientes ativos
 * ================================================================ */
void listarClientes(void) {
    Cliente c;
    FILE   *fp;
    int     total = 0;
    int     posicao = 0;

    printf("\n=== Lista de Clientes ===\n");

    fp = abrirArquivo("rb");
    if (fp == NULL) {
        printf("Arquivo de dados não encontrado.\n");
        return;
    }

    printf("%-6s  %-4s  %-*s  %s\n", "Posição", "Conta", MAX_NOME, "Nome", "Saldo");
    printf("%-6s  %-4s  %-*s  %s\n",
           "-------", "-----",
           MAX_NOME, "--------------------------------------------------",
           "----------");

    while (fread(&c, sizeof(Cliente), 1, fp) == 1) {
        if (c.status == CONTA_ATIVA) {
            printf("%-7d  %-5d  %-*s  R$ %.2f\n",
                   posicao, c.numero, MAX_NOME, c.nome, c.saldo);
            total++;
        }
        posicao++;
    }

    if (total == 0)
        printf("Nenhum cliente cadastrado.\n");
    else
        printf("\nTotal de clientes ativos: %d\n", total);

    fclose(fp);
}

/* ================================================================
 *  6. Repetir a listagem usando rewind()
 * ================================================================ */
void repetirListagem(void) {
    Cliente c;
    FILE   *fp;
    int     total = 0;
    int     posicao = 0;

    printf("\n=== Repetir Listagem com rewind() ===\n");

    fp = abrirArquivo("rb");
    if (fp == NULL) {
        printf("Arquivo de dados não encontrado.\n");
        return;
    }

    /* Simula leitura avançada e depois rebobina */
    printf("Avançando até o final do arquivo...\n");
    while (fread(&c, sizeof(Cliente), 1, fp) == 1) { /* apenas avança */ }

    printf("Chamando rewind() para voltar ao início...\n\n");
    rewind(fp);  /* ← retorna ao byte 0 do arquivo */

    printf("%-6s  %-4s  %-*s  %s\n", "Posição", "Conta", MAX_NOME, "Nome", "Saldo");
    printf("%-6s  %-4s  %-*s  %s\n",
           "-------", "-----",
           MAX_NOME, "--------------------------------------------------",
           "----------");

    while (fread(&c, sizeof(Cliente), 1, fp) == 1) {
        if (c.status == CONTA_ATIVA) {
            printf("%-7d  %-5d  %-*s  R$ %.2f\n",
                   posicao, c.numero, MAX_NOME, c.nome, c.saldo);
            total++;
        }
        posicao++;
    }

    if (total == 0)
        printf("Nenhum cliente cadastrado.\n");
    else
        printf("\nTotal de clientes ativos: %d\n", total);

    fclose(fp);
}
