#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tarefas.h"

#define ARQUIVO "tarefas.txt"

static void ajuda(void) {
    printf("Uso:\n"
           "  tarefas add \"texto\" [baixa|media|alta]   adiciona uma tarefa\n"
           "  tarefas listar [--todas]                  lista as pendentes (ou todas)\n"
           "  tarefas feito <id>                        marca como concluida\n"
           "  tarefas remover <id>                      apaga a tarefa\n"
           "  tarefas limpar                            remove as concluidas\n");
}

static Prioridade ler_prioridade(const char *s) {
    if (!s) return MEDIA;
    if (strcmp(s, "alta") == 0) return ALTA;
    if (strcmp(s, "baixa") == 0) return BAIXA;
    return MEDIA;
}

int main(int argc, char *argv[]) {
    if (argc < 2) { ajuda(); return 0; }

    static ListaTarefas lista;
    tarefas_carregar(&lista, ARQUIVO);
    const char *cmd = argv[1];
    int alterou = 0;

    if (strcmp(cmd, "add") == 0 && argc >= 3) {
        int id = tarefas_adicionar(&lista, argv[2], ler_prioridade(argc >= 4 ? argv[3] : NULL));
        if (id < 0) { fprintf(stderr, "Nao foi possivel adicionar.\n"); return 1; }
        printf("Tarefa #%d adicionada.\n", id);
        alterou = 1;
    } else if (strcmp(cmd, "listar") == 0) {
        tarefas_ordenar(&lista);
        tarefas_imprimir(&lista, argc >= 3 && strcmp(argv[2], "--todas") == 0);
    } else if ((strcmp(cmd, "feito") == 0 || strcmp(cmd, "remover") == 0) && argc >= 3) {
        int id = atoi(argv[2]);
        int r = cmd[0] == 'f' ? tarefas_concluir(&lista, id) : tarefas_remover(&lista, id);
        if (r < 0) { fprintf(stderr, "Tarefa #%d nao encontrada.\n", id); return 1; }
        printf("Tarefa #%d %s.\n", id, cmd[0] == 'f' ? "concluida" : "removida");
        alterou = 1;
    } else if (strcmp(cmd, "limpar") == 0) {
        int antes = lista.quantidade, j = 0;
        for (int i = 0; i < lista.quantidade; i++)
            if (!lista.itens[i].concluida) lista.itens[j++] = lista.itens[i];
        lista.quantidade = j;
        printf("%d tarefa(s) concluida(s) removida(s).\n", antes - j);
        alterou = 1;
    } else {
        ajuda();
        return 1;
    }

    if (alterou && tarefas_salvar(&lista, ARQUIVO) != 0) {
        fprintf(stderr, "Erro ao salvar %s\n", ARQUIVO);
        return 1;
    }
    return 0;
}
