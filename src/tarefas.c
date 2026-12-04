#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tarefas.h"

void tarefas_iniciar(ListaTarefas *l) {
    l->quantidade = 0;
    l->proximo_id = 1;
}

/* Formato do arquivo:
 *   #proximo=N                         (primeira linha: próximo id a usar)
 *   id|prioridade|concluida|texto      (uma tarefa por linha)
 * Guardar o próximo id evita reaproveitar o número de uma tarefa removida. */
int tarefas_carregar(ListaTarefas *l, const char *arquivo) {
    tarefas_iniciar(l);
    FILE *f = fopen(arquivo, "r");
    if (!f) return 0; /* ainda não existe: lista vazia */

    char linha[MAX_TEXTO + 32];
    while (fgets(linha, sizeof linha, f) && l->quantidade < MAX_TAREFAS) {
        int proximo;
        if (sscanf(linha, "#proximo=%d", &proximo) == 1) {
            if (proximo > l->proximo_id) l->proximo_id = proximo;
            continue;
        }
        Tarefa t;
        int prio;
        char texto[MAX_TEXTO];
        if (sscanf(linha, "%d|%d|%d|%119[^\n]", &t.id, &prio, &t.concluida, texto) != 4)
            continue; /* ignora linhas inválidas */
        t.prioridade = (Prioridade)prio;
        strcpy(t.texto, texto);
        l->itens[l->quantidade++] = t;
        if (t.id >= l->proximo_id) l->proximo_id = t.id + 1;
    }
    fclose(f);
    return l->quantidade;
}

int tarefas_salvar(const ListaTarefas *l, const char *arquivo) {
    FILE *f = fopen(arquivo, "w");
    if (!f) return -1;
    fprintf(f, "#proximo=%d\n", l->proximo_id);
    for (int i = 0; i < l->quantidade; i++) {
        const Tarefa *t = &l->itens[i];
        fprintf(f, "%d|%d|%d|%s\n", t->id, t->prioridade, t->concluida, t->texto);
    }
    fclose(f);
    return 0;
}

int tarefas_adicionar(ListaTarefas *l, const char *texto, Prioridade p) {
    if (l->quantidade >= MAX_TAREFAS || !texto || !*texto) return -1;
    Tarefa *t = &l->itens[l->quantidade++];
    t->id = l->proximo_id++;
    t->prioridade = p;
    t->concluida = 0;
    strncpy(t->texto, texto, MAX_TEXTO - 1);
    t->texto[MAX_TEXTO - 1] = '\0';
    /* '|' e quebra de linha quebrariam o formato do arquivo */
    for (char *c = t->texto; *c; c++)
        if (*c == '|' || *c == '\n') *c = ' ';
    return t->id;
}

static int indice_por_id(const ListaTarefas *l, int id) {
    for (int i = 0; i < l->quantidade; i++)
        if (l->itens[i].id == id) return i;
    return -1;
}

int tarefas_concluir(ListaTarefas *l, int id) {
    int i = indice_por_id(l, id);
    if (i < 0) return -1;
    l->itens[i].concluida = 1;
    return 0;
}

int tarefas_remover(ListaTarefas *l, int id) {
    int i = indice_por_id(l, id);
    if (i < 0) return -1;
    memmove(&l->itens[i], &l->itens[i + 1], (l->quantidade - i - 1) * sizeof(Tarefa));
    l->quantidade--;
    return 0;
}

/* Pendentes primeiro, depois maior prioridade, depois id. */
static int comparar(const void *a, const void *b) {
    const Tarefa *x = a, *y = b;
    if (x->concluida != y->concluida) return x->concluida - y->concluida;
    if (x->prioridade != y->prioridade) return y->prioridade - x->prioridade;
    return x->id - y->id;
}

void tarefas_ordenar(ListaTarefas *l) {
    qsort(l->itens, l->quantidade, sizeof(Tarefa), comparar);
}

static const char *nome_prioridade(Prioridade p) {
    switch (p) {
        case ALTA: return "ALTA ";
        case MEDIA: return "MEDIA";
        default: return "BAIXA";
    }
}

void tarefas_imprimir(const ListaTarefas *l, int mostrar_concluidas) {
    int pendentes = 0;
    for (int i = 0; i < l->quantidade; i++) {
        const Tarefa *t = &l->itens[i];
        if (!t->concluida) pendentes++;
        if (t->concluida && !mostrar_concluidas) continue;
        printf(" [%c] #%-3d %s  %s\n", t->concluida ? 'x' : ' ', t->id,
               nome_prioridade(t->prioridade), t->texto);
    }
    if (l->quantidade == 0) printf(" Nenhuma tarefa. Use: tarefas add \"texto\"\n");
    printf("\n %d pendente(s) de %d tarefa(s)\n", pendentes, l->quantidade);
}
