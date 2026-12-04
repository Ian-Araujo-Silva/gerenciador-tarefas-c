#ifndef TAREFAS_H
#define TAREFAS_H

#define MAX_TAREFAS 256
#define MAX_TEXTO 120

typedef enum { BAIXA = 1, MEDIA = 2, ALTA = 3 } Prioridade;

typedef struct {
    int id;
    char texto[MAX_TEXTO];
    Prioridade prioridade;
    int concluida;
} Tarefa;

typedef struct {
    Tarefa itens[MAX_TAREFAS];
    int quantidade;
    int proximo_id;
} ListaTarefas;

void tarefas_iniciar(ListaTarefas *l);
int tarefas_carregar(ListaTarefas *l, const char *arquivo);
int tarefas_salvar(const ListaTarefas *l, const char *arquivo);

int tarefas_adicionar(ListaTarefas *l, const char *texto, Prioridade p);
int tarefas_concluir(ListaTarefas *l, int id);
int tarefas_remover(ListaTarefas *l, int id);
void tarefas_ordenar(ListaTarefas *l);
void tarefas_imprimir(const ListaTarefas *l, int mostrar_concluidas);

#endif
