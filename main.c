#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Boletim {
    int semana;
    int imoveis;
    int positivos;
    int casos;
    int populacao;
    double liraa;
    double taxa;
    struct Boletim* prox;
} Boletim;

typedef struct Regiao {
    char nome[50];
    Boletim* historico;
    int total_boletins;
    struct Regiao* prox;
} Regiao;

const char* situacao(double liraa) {
    if (liraa >= 4.0) return "RISCO";
    if (liraa >= 1.0) return "ALERTA";
    return "OK";
}

Regiao* buscarOuCriarRegiao(Regiao** lista, const char* nome) {
    Regiao* p = *lista;
    while (p) {
        if (strcmp(p->nome, nome) == 0) return p;
        p = p->prox;
    }

    Regiao* novo = (Regiao*) malloc(sizeof(Regiao));
    strncpy(novo->nome, nome, 49);
    novo->nome[49] = '\0';
    novo->historico = NULL;
    novo->total_boletins = 0;
    novo->prox = *lista;
    *lista = novo;
    return novo;
}

void inserirBoletim(Regiao* reg, int semana, int imoveis, int positivos, int casos, int pop) {
    Boletim* novo = (Boletim*) malloc(sizeof(Boletim));
    novo->semana = semana;
    novo->imoveis = imoveis;
    novo->positivos = positivos;
    novo->casos = casos;
    novo->populacao = pop;
    novo->liraa = (double)positivos / imoveis * 100.0;
    novo->taxa = (double)casos / pop * 100000.0;
    novo->prox = NULL;

    if (!reg->historico) {
        reg->historico = novo;
    } else {
        Boletim* p = reg->historico;
        while (p->prox) p = p->prox;
        p->prox = novo;
    }

    reg->total_boletins++;
}

int carregarCSV(Regiao** lista, const char* arquivo) {
    FILE* f = fopen(arquivo, "r");
    if (!f) {
        fprintf(stderr, "Erro: nao foi possivel abrir '%s'\n", arquivo);
        return 0;
    }

    char linha[256];
    fgets(linha, sizeof(linha), f);
    while (fgets(linha, sizeof(linha), f)) {
        if (linha[0] == '\n' || linha[0] == '\0') continue;

        char nome[50];
        int semana, imoveis, positivos, casos, pop;

        int lidos = sscanf(linha, "%49[^,],%d,%d,%d,%d,%d", nome, &semana, &imoveis, &positivos, &casos, &pop);
        if (lidos < 6) continue;

        Regiao* reg = buscarOuCriarRegiao(lista, nome);
        inserirBoletim(reg, semana, imoveis, positivos, casos, pop);
    }

    fclose(f);
    return 1;
}

Boletim* ultimoBoletim(Regiao* reg) {
    if (!reg->historico) return NULL;
    Boletim* p = reg->historico;
    while (p->prox) p = p->prox;
    return p;
}

Boletim* penultimoBoletim(Regiao* reg) {
    if (!reg->historico || !reg->historico->prox) return NULL;
    Boletim* p = reg->historico;
    while (p->prox && p->prox->prox) p = p->prox;
    return p;
}

double taxaCrescimento(Regiao* reg) {
    Boletim* ult = ultimoBoletim(reg);
    Boletim* penu = penultimoBoletim(reg);
    if (!ult || !penu || penu->casos == 0) return 0.0;
    return ((double)(ult->casos - penu->casos) / penu->casos) * 100.0;
}

void ordenarPorLiraa(Regiao** vetor, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Boletim* a = ultimoBoletim(vetor[j]);
            Boletim* b = ultimoBoletim(vetor[j+1]);
            double la = a ? a->liraa : 0;
            double lb = b ? b->liraa : 0;
            if (la < lb) {
                Regiao* tmp = vetor[j];
                vetor[j] = vetor[j+1];
                vetor[j+1] = tmp;
            }
        }
    }
}

void mostrarTabela(Regiao** vetor, int n) {
    printf("\n");
    printf("+----+-----------+----------+---------------+-----------+----------+\n");
    printf("|  # | Regiao    | LIRAa(%%) |  Taxa/100k    | Situacao  | Cresc.%% |\n");
    printf("+----+-----------+----------+---------------+-----------+----------+\n");

    for (int i = 0; i < n; i++) {
        Boletim* ult = ultimoBoletim(vetor[i]);
        double cresc = taxaCrescimento(vetor[i]);
        if (ult) {
            printf("| %2d | %-9s | %6.2f%%  | %9.1f/100k | %-9s | %+7.1f%% |\n",
                   i + 1,
                   vetor[i]->nome,
                   ult->liraa,
                   ult->taxa,
                   situacao(ult->liraa),
                   cresc);
        }
    }
    printf("+----+-----------+----------+---------------+-----------+----------+\n");
}

void exibirAlertas(Regiao** vetor, int n) {
    printf("\n=== ALERTAS CRITICOS ===\n");
    int encontrou = 0;
    for (int i = 0; i < n; i++) {
        Boletim* ult = ultimoBoletim(vetor[i]);
        if (!ult) continue;
        if (ult->liraa >= 4.0) {
            printf("[EMERGENCIA] %-10s — LIRAa: %.2f%% | Taxa: %.1f/100k => Acao imediata!\n",
                   vetor[i]->nome, ult->liraa, ult->taxa);
            encontrou = 1;
        } else if (ult->liraa >= 1.0) {
            printf("[ATENCAO]    %-10s — LIRAa: %.2f%% | Taxa: %.1f/100k => Intensificar controle\n",
                   vetor[i]->nome, ult->liraa, ult->taxa);
            encontrou = 1;
        }
    }
    if (!encontrou) printf("Nenhum alerta no momento.\n");
}

void filtrarPorLocalidade(Regiao* lista, const char* nomeBuscado) {
    Regiao* p = lista;
    while (p) {
        if (strcmp(p->nome, nomeBuscado) == 0) {
            printf("\n=== HISTORICO: %s (%d boletim(ns)) ===\n",
                   p->nome, p->total_boletins);
            printf("%-8s %-10s %-10s %-10s %-10s\n",
                   "Semana", "Imoveis", "Positivos", "Casos", "LIRAa(%)");
            printf("-----------------------------------------------------------\n");

            Boletim* b = p->historico;
            while (b) {
                printf("  S%-6d %-10d %-10d %-10d %.2f%%\n",
                       b->semana, b->imoveis, b->positivos, b->casos, b->liraa);
                b = b->prox;
            }

            if (p->total_boletins >= 2) {
                double cresc = taxaCrescimento(p);
                printf("\n  Taxa de crescimento de casos (ultimo vs penultimo boletim): %+.1f%%\n",
                       cresc);
            } else {
                printf("\n  (Apenas 1 boletim disponivel — sem calculo de crescimento)\n");
            }
            return;
        }
        p = p->prox;
    }
    printf("Regiao '%s' nao encontrada.\n", nomeBuscado);
}

void menuInterativo(Regiao* lista, Regiao** vetor, int n) {
    int opcao;
    char nomeBusca[50];

    do {
        printf("\n============================================\n");
        printf("  SENTINELA LONDRINA — Menu Principal\n");
        printf("============================================\n");
        printf("  1. Ranking por LIRAa (ultimo boletim)\n");
        printf("  2. Alertas criticos\n");
        printf("  3. Buscar historico de uma regiao\n");
        printf("  0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                mostrarTabela(vetor, n);
                break;
            case 2:
                exibirAlertas(vetor, n);
                break;
            case 3:
                printf("Nome da regiao: ");
                scanf("%49s", nomeBusca);
                filtrarPorLocalidade(lista, nomeBusca);
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}

void liberarLista(Regiao** lista) {
    while (*lista) {
        Regiao* reg = *lista;
        *lista = reg->prox;
        Boletim* b = reg->historico;
        while (b) {
            Boletim* tmp = b;
            b = b->prox;
            free(tmp);
        }
        free(reg);
    }
}

int main(void) {
    Regiao* lista = NULL;

    if (!carregarCSV(&lista, "regioes.csv"))
        return 1;

    int n = 0;
    Regiao* p = lista;
    while (p) { n++; p = p->prox; }

    Regiao** vetor = (Regiao**) malloc(n * sizeof(Regiao*));
    p = lista;
    for (int i = 0; i < n; i++) { vetor[i] = p; p = p->prox; }

    ordenarPorLiraa(vetor, n);

    printf("SENTINELA LONDRINA — Monitoramento de Arboviroses 2026\n");
    printf("======================================================\n");

    menuInterativo(lista, vetor, n);

    free(vetor);
    liberarLista(&lista);
    return 0;
}