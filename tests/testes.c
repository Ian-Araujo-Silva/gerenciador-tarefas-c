#include <stdio.h>
#include <string.h>
#include "../src/tarefas.h"

#define ARQ_TESTE "tarefas_teste.txt"

static int falhas = 0, total = 0;
#define CHECAR(cond) do { total++; if (!(cond)) { falhas++; \
    printf("FALHOU: %s (linha %d)\n", #cond, __LINE__); } } while (0)

static void testar_adicionar(void) {
    static ListaTarefas l;
    tarefas_iniciar(&l);
    CHECAR(tarefas_adicionar(&l, "Estudar", ALTA) == 1);
    CHECAR(tarefas_adicionar(&l, "Ler", BAIXA) == 2);
    CHECAR(tarefas_adicionar(&l, "", MEDIA) == -1); /* texto vazio */
    CHECAR(l.quantidade == 2);
    /* '|' quebraria o formato do arquivo, então vira espaço */
    int id = tarefas_adicionar(&l, "a|b", MEDIA);
    CHECAR(strcmp(l.itens[id - 1].texto, "a b") == 0);
}

static void testar_concluir_e_remover(void) {
    static ListaTarefas l;
    tarefas_iniciar(&l);
    tarefas_adicionar(&l, "A", MEDIA);
    tarefas_adicionar(&l, "B", MEDIA);
    CHECAR(tarefas_concluir(&l, 2) == 0 && l.itens[1].concluida);
    CHECAR(tarefas_concluir(&l, 99) == -1);
    CHECAR(tarefas_remover(&l, 1) == 0);
    CHECAR(l.quantidade == 1 && l.itens[0].id == 2);
    CHECAR(tarefas_remover(&l, 1) == -1);
}

static void testar_ordenacao(void) {
    static ListaTarefas l;
    tarefas_iniciar(&l);
    tarefas_adicionar(&l, "baixa", BAIXA);
    tarefas_adicionar(&l, "alta concluida", ALTA);
    tarefas_adicionar(&l, "alta", ALTA);
    tarefas_concluir(&l, 2);
    tarefas_ordenar(&l);
    /* pendentes primeiro, por prioridade; concluídas no fim */
    CHECAR(l.itens[0].id == 3);
    CHECAR(l.itens[1].id == 1);
    CHECAR(l.itens[2].id == 2);
}

static void testar_salvar_e_carregar(void) {
    static ListaTarefas a, b;
    tarefas_iniciar(&a);
    tarefas_adicionar(&a, "Comprar café", BAIXA);
    tarefas_adicionar(&a, "Entregar trabalho", ALTA);
    tarefas_concluir(&a, 1);
    CHECAR(tarefas_salvar(&a, ARQ_TESTE) == 0);

    CHECAR(tarefas_carregar(&b, ARQ_TESTE) == 2);
    CHECAR(strcmp(b.itens[1].texto, "Entregar trabalho") == 0);
    CHECAR(b.itens[1].prioridade == ALTA);
    CHECAR(b.itens[0].concluida == 1);
    remove(ARQ_TESTE);
}

static void testar_id_nao_e_reaproveitado(void) {
    static ListaTarefas l;
    tarefas_iniciar(&l);
    tarefas_adicionar(&l, "A", MEDIA);
    tarefas_adicionar(&l, "B", MEDIA);
    tarefas_remover(&l, 2);
    tarefas_salvar(&l, ARQ_TESTE);

    tarefas_carregar(&l, ARQ_TESTE);
    CHECAR(tarefas_adicionar(&l, "C", MEDIA) == 3);
    remove(ARQ_TESTE);
}

static void testar_arquivo_inexistente(void) {
    static ListaTarefas l;
    remove(ARQ_TESTE);
    CHECAR(tarefas_carregar(&l, ARQ_TESTE) == 0);
    CHECAR(l.proximo_id == 1);
}

int main(void) {
    testar_adicionar();
    testar_concluir_e_remover();
    testar_ordenacao();
    testar_salvar_e_carregar();
    testar_id_nao_e_reaproveitado();
    testar_arquivo_inexistente();
    printf("%d/%d verificacoes passaram\n", total - falhas, total);
    return falhas ? 1 : 0;
}
